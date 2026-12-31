#!/usr/bin/env python3
"""check.py: every check the project has, independent ones in parallel.

    python3 tools/check.py                 everything
    python3 tools/check.py --fix           apply the formatters first
    python3 tools/check.py --only tests,types

build, classes, link-order and call-graph need your orig/us/code.bin; without it build only compiles and the others
are skipped. Everything else that cannot run is a failure. Without wibo on PATH the script runs itself in the build image.
"""

import argparse
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import repo_files  # noqa: E402


class Fail(Exception):
    pass


def run(*cmd):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip()
    if r.returncode != 0:
        raise Fail(out or "%s exited %d" % (cmd[0], r.returncode))
    return out.splitlines()[-1] if out else "ok"


def tool(name):
    """A tool of docker/requirements.txt, at its pinned version."""
    pins = dict(line.split("==") for line in (ROOT / "docker" / "requirements.txt").read_text().split() if "==" in line)
    if not shutil.which(name):
        raise Fail("%s is not installed" % name)
    got = subprocess.run([name, "--version"], capture_output=True, text=True).stdout
    if pins[name] not in got.split():
        raise Fail("%s is %s; docker/requirements.txt pins %s" % (name, got.strip(), pins[name]))
    return name


def c_files():
    return [p for p in repo_files.files("src", "include") if p.endswith((".c", ".cpp", ".h", ".hpp"))]


def format_c(args):
    files = c_files()
    if args.fix and files:
        run(tool("clang-format"), "-i", *files)
    if files:
        run(tool("clang-format"), "--dry-run", "--Werror", *files)
    return "%d files" % len(files)


def format_py(args):
    if args.fix:
        run(tool("ruff"), "format", ".")
    return run(tool("ruff"), "format", "--check", ".")


def lint_py(args):
    if args.fix:
        subprocess.run([tool("ruff"), "check", "--fix", "."], cwd=ROOT, capture_output=True)
    return run(tool("ruff"), "check", ".")


def types(args):
    return run(sys.executable, "tools/checks/duplicate_types.py")


def source_check(script):
    def check(args):
        return run(sys.executable, "tools/checks/%s.py" % script)

    return check


def tables(args):
    return run(sys.executable, "tools/checks/symbol_tables.py", *(["--fix"] if args.fix else []))


def game_data(args):
    return run(sys.executable, "tools/checks/game_data.py")


def classes(args):
    if not have_game():
        return "skipped (no orig/us/code.bin)"
    return run(sys.executable, "tools/checks/registrations.py")


def link_order(args):
    if not have_game():
        return "skipped (no orig/us/code.bin)"
    return run(sys.executable, "tools/checks/link_order.py")


def call_graph(args):
    if not have_game():
        return "skipped (no orig/us/code.bin)"
    return run(sys.executable, "tools/call_graph.py", "--check")


def tests(args):
    return run(sys.executable, "-m", "pytest", "-q", "-p", "no:cacheprovider", "tests")


def have_game():
    return (ROOT / "orig" / "us" / "code.bin").exists()


def compile_cmd(args, *extra):
    return [sys.executable, "compile.py", *extra, *(["--table", args.table] if args.table else [])]


def build(args):
    """compile.py, then the table's names against the objects, what the build could not compare against the
    exceptions, and the matched list against the build and against the one committed at HEAD."""
    names = [sys.executable, "tools/checks/symbol_names.py"]
    if not have_game():
        result = run(*compile_cmd(args, "--objects"))
        run(*names)
        return "objects only (no orig/us/code.bin): " + result
    result = run(*compile_cmd(args))
    run(*names)
    run(sys.executable, "tools/checks/absent_functions.py")
    kept = [sys.executable, "tools/checks/matched_kept.py"]
    head = subprocess.run(["git", "show", "HEAD:config/us/matched.csv"], cwd=ROOT, capture_output=True, text=True)
    if head.returncode == 0:
        base = ROOT / "build" / "us" / "matched_head.csv"
        base.write_text(head.stdout)
        kept += ["--base", str(base)]
    return "%s; %s" % (result, run(*kept))


# Formatters run first when fixing, so that the other checks read their result.
CHECKS = {
    "format-c": format_c,
    "format-py": format_py,
    "lint-py": lint_py,
    "types": types,
    "offsets": source_check("raw_offsets"),
    "void-pointers": source_check("void_pointers"),
    "layouts": source_check("duplicate_layouts"),
    "helpers": source_check("duplicate_helpers"),
    "tables": tables,
    "game-data": game_data,
    "tests": tests,
    "build": build,
    "classes": classes,
    "link-order": link_order,
    "call-graph": call_graph,
}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--fix", action="store_true", help="apply the formatters and lint fixes first")
    ap.add_argument("--only", help="comma-separated names among: %s" % ", ".join(CHECKS))
    ap.add_argument("--table", help="function table (default config/us/functions.csv)")
    args = ap.parse_args()
    if not shutil.which("wibo"):
        return subprocess.call([str(ROOT / "tools" / "docker-build.sh"), "python3", "tools/check.py", *sys.argv[1:]])
    if args.table:
        args.table = os.path.abspath(args.table)
    names = args.only.split(",") if args.only else list(CHECKS)
    if set(names) - set(CHECKS):
        ap.error("unknown check; checks: %s" % ", ".join(CHECKS))

    def one(name):
        try:
            return name, True, CHECKS[name](args)
        except Fail as e:
            return name, False, str(e)

    with ThreadPoolExecutor(1 if args.fix else 3) as ex:
        results = list(ex.map(one, names))
    for name, ok, message in results:
        print("%s  %-10s %s" % ("PASS" if ok else "FAIL", name, message if ok else ""))
        if not ok:
            print("\n".join("      " + line for line in message.splitlines()[-40:]))
    failed = [name for name, ok, _ in results if not ok]
    print("\n%s" % ("failed: %s" % ", ".join(failed) if failed else "all checks passed"))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
