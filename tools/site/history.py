"""history.py: the code matched, now and at every commit that changed config/us/matched.csv.

Each version of the list is counted with today's function table and scope, so that every point can be compared with the
headline. The versions are read from git, so a checkout needs its whole history.
"""

import csv
import io
import subprocess

from project import COUNTED, VERSION, BuildError

LIST = "config/%s/matched.csv" % VERSION

# What the code outside the headline is called, by its groups in config/us/functions.csv.
APART = {
    "Revelations demo": ("demo", "demo_init"),
    "NEX": ("nex",),
    "Nintendo's SDK": ("sdk",),
    "Mobiclip": ("mobiclip",),
    "zlib": ("zlib",),
    "Compiler runtime": ("runtime",),
}


def counted(functions):
    """The functions the project covers: the main game and the engine."""
    return {a: f["code"] for a, f in functions.items() if f["group"] in COUNTED}


def progress(matched, scope):
    """The matched functions and code of a list of addresses, as far as the project covers them."""
    inside = [a for a in matched if a in scope]
    return {"matched_code": sum(scope[a] for a in inside), "matched_functions": len(inside)}


def headline(code):
    """The figures of the landing page and the badges, from the function table (function_table.FunctionTable)."""
    scope = counted(code.functions)
    now = progress([a for a in code.addresses if code.status[a] == 0], scope)
    total = sum(scope.values())
    apart = {
        name: sum(f["code"] for f in code.functions.values() if f["group"] in groups) for name, groups in APART.items()
    }
    if total + sum(apart.values()) != sum(code.size.values()):
        raise BuildError("config/%s/functions.csv has a group that tools/site/history.py does not name" % VERSION)
    return dict(
        now,
        total_code=total,
        matched_code_percent=100.0 * now["matched_code"] / total if total else 0.0,
        total_functions=len(scope),
        source_files=len({code.unit[a] for a in scope if a in code.unit}),
        apart=[dict(name=name, total_code=size) for name, size in apart.items() if size],
    )


def git(root, *args, data=None):
    return subprocess.run(["git", *args], cwd=root, input=data, capture_output=True, check=True).stdout


def head_commit(root):
    try:
        return git(root, "rev-parse", "HEAD").decode().strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def versions(root):
    """(commit, date, subject, the list's text) for each commit that changed the list, oldest first."""
    log = git(root, "log", "--reverse", "--format=%H %cI %s", "--", LIST).decode()
    commits = [line.split(" ", 2) for line in log.splitlines()]
    blobs = git(root, "cat-file", "--batch", data="".join("%s:%s\n" % (c[0], LIST) for c in commits).encode())
    at = 0
    for sha, date, subject in commits:
        end = blobs.index(b"\n", at)
        header = blobs[at:end].split()
        at = end + 1
        if header[-1] == b"missing":  # the commit removed the list
            continue
        size = int(header[2])
        yield sha, date, subject, blobs[at : at + size].decode()
        at += size + 1


def history(root, functions):
    """The code matched at each commit that changed the list, oldest first."""
    scope = counted(functions)
    try:
        found = list(versions(root))
    except (OSError, subprocess.CalledProcessError):
        return []
    return [
        dict(
            progress([int(r["address"], 16) for r in csv.DictReader(io.StringIO(text))], scope),
            commit=sha,
            date=date,
            subject=subject,
        )
        for sha, date, subject, text in found
    ]
