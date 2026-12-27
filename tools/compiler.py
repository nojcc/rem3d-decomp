"""compiler.py: compile the sources with their library's armcc, incrementally and in parallel.

Each object has a stamp (<object>.stamp): the command, the compiler's sha256 and the sha256 of every file the
compile read. It is rebuilt when any of them differs. Sources that mention NON_MATCHING are compiled twice: with it
defined (the object the build uses) and without (to tell which functions exist only as context).
"""

import hashlib
import json
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from project import BuildError

INCLUDE_DIRS = ("include", "src")


def digest(path):
    try:
        return hashlib.sha256(Path(path).read_bytes()).hexdigest()
    except OSError:
        return ""


class Unit:
    """A source file, its library and its objects."""

    def __init__(self, project, src):
        self.rel = src.relative_to(project.root)
        self.name = self.rel.with_suffix("").as_posix()
        self.library, self.settings = project.library_of(self.rel)
        self.obj = project.build / "obj" / self.rel.with_suffix(".o")
        context = b"NON_MATCHING" in src.read_bytes()
        self.plain = project.build / "obj_plain" / self.rel.with_suffix(".o") if context else None


def units(project):
    return [
        Unit(project, p)
        for p in sorted((project.root / "src").rglob("*"))
        if p.suffix in (".c", ".cpp") and p.is_file()
    ]


def compiler_hashes(project, all_units):
    """compiler name -> sha256, each executable verified against config/us/libraries.json."""
    out = {}
    for name in sorted({u.settings["compiler"] for u in all_units}):
        want = project.config["compilers"].get(name)
        exe = project.root / "tools_cache" / "armcc" / name / "bin" / "armcc.exe"
        if not want:
            raise BuildError("compiler %s has no sha256 in config/us/libraries.json" % name)
        if not exe.exists():
            raise BuildError("no compiler %s" % exe.relative_to(project.root))
        got = digest(exe)
        if got != want:
            raise BuildError("compiler %s: sha256 %s, expected %s" % (name, got, want))
        out[name] = got
    return out


def command(unit, obj, context):
    # Paths relative to the root, so that nothing machine-specific reaches an object or a stamp.
    compiler = "tools_cache/armcc/%s" % unit.settings["compiler"]
    cmd = ["wibo", compiler + "/bin/armcc.exe", "-J" + compiler + "/include", "-c", *unit.settings["flags"]]
    cmd += ["-DNON_MATCHING"] if context else []
    cmd += ["-I%s" % d for d in INCLUDE_DIRS]
    return cmd + [unit.rel.as_posix(), "-o", obj.as_posix()]


def compile_one(job):
    project, unit, obj, context, compiler_hash = job
    rel_obj = obj.relative_to(project.root)
    cmd = command(unit, rel_obj, context)
    stamp = obj.with_name(obj.name + ".stamp")
    try:
        old = json.loads(stamp.read_text())
    except (OSError, ValueError):
        old = {}
    if (
        obj.exists()
        and old.get("cmd") == cmd
        and old.get("compiler") == compiler_hash
        and old.get("deps")
        and all(digest(project.root / p) == h for p, h in old["deps"].items())
    ):
        return False
    obj.parent.mkdir(parents=True, exist_ok=True)
    stamp.unlink(missing_ok=True)
    src_hash = digest(project.root / unit.rel)  # before the compile: an edit made during it rebuilds next time
    depend = rel_obj.as_posix() + ".d"
    r = subprocess.run(
        [*cmd, "--depend=%s" % depend, "--depend_format=unix_escaped"],
        cwd=project.root,
        capture_output=True,
        text=True,
    )
    if r.returncode != 0:
        raise BuildError("%s\n%s%s" % (" ".join(cmd), r.stdout, r.stderr))
    deps = {}
    for line in (project.root / depend).read_text().splitlines():
        _, sep, path = line.partition(": ")
        if sep:  # wibo shows the compiler's own headers on its drive, Z:
            path = path.strip().replace("\\ ", " ").removeprefix("Z:")
            deps[path] = digest(project.root / path)
    deps[unit.rel.as_posix()] = src_hash
    (project.root / depend).unlink()
    stamp.write_text(json.dumps({"cmd": cmd, "compiler": compiler_hash, "deps": deps}, indent=0))
    return True


def compile_all(project, all_units, jobs=None):
    """Compile what is out of date; returns (objects compiled, objects)."""
    hashes = compiler_hashes(project, all_units)
    work = []
    for u in all_units:
        h = hashes[u.settings["compiler"]]
        work.append((project, u, u.obj, True, h))
        if u.plain:
            work.append((project, u, u.plain, False, h))
    with ThreadPoolExecutor(jobs or os.cpu_count() or 1) as ex:
        return sum(ex.map(compile_one, work)), len(work)
