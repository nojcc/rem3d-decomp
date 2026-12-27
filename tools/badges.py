#!/usr/bin/env python3
"""badges.py: the numbers of the README's two badges, as shields.io endpoint files.

    python3 tools/badges.py           write progress/code.json and progress/functions.json
    python3 tools/badges.py --check   whether the committed files (those of HEAD) hold the current numbers

The totals cover all the code of the executable that config/us/functions.csv lists: both programs, the engine and the
libraries. A function is a row of kind "func"; the rows of kind "data" and "pad" are no functions. Code is the
table's "code" column, a function without its literal pool, as in tools/progress.py.

The matched functions are those of the last build's report (build/us/report.json), which a build writes only when
each function it placed has the original's size and bytes. A report that does not list the same functions as
config/us/matched.csv is refused.

Exit codes: 0 written, unchanged or current; 1 --check found the committed files out of date; 2 no numbers, because
there is no current report.
"""

import argparse
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
for folder in (HERE, HERE / "checks"):
    sys.path.insert(0, str(folder))
from matched_kept import read_list  # noqa: E402
from project import VERSION, BuildError, Project  # noqa: E402

from progress import summarize  # noqa: E402


def pct(value):
    """A percentage as the badge prints it: 0.07%, 1.3%, 12.5%."""
    if value == 0:
        return "0%"
    if value < 1:
        return "%.2f%%" % value
    if value < 100:
        return "%d%%" % value if value == int(value) else "%.1f%%" % value
    return "100%"


def badge(label, message):
    """A file for shields.io's endpoint badge."""
    return {
        "schemaVersion": 1,
        "label": label,
        "message": message,
        "color": "blue",
        "cacheSeconds": 300,  # shields.io's minimum
    }


def current_report(project, functions):
    """The last build's report, refused unless it is of the listed functions and of this function table."""
    path = project.build / "report.json"
    if not path.exists():
        raise BuildError("no build/%s/report.json: run python3 compile.py first" % VERSION)
    report = json.loads(path.read_text())
    built = {int(f["address"], 16): (f["name"], f["unit"]) for f in report["functions"]}
    listing = project.root / "config" / VERSION / "matched.csv"
    listed = read_list(listing.read_text()) if listing.exists() else {}
    stale = built != listed or any(
        functions.get(int(f["address"], 16), {}).get("code") != f["code"] for f in report["functions"]
    )
    if stale:
        raise BuildError(
            "build/%s/report.json is not of the current config/%s/matched.csv and function table: "
            "run python3 compile.py" % (VERSION, VERSION)
        )
    return report


def badges(project):
    """path -> contents of each badge's file."""
    functions = project.functions()
    report = current_report(project, functions)
    matched, total, _ = summarize(report, functions, project.config["libraries"])
    files = {
        "progress/code.json": badge("Code", pct(100.0 * matched / total if total else 0)),
        "progress/functions.json": badge("Functions", "{:,} / {:,}".format(len(report["functions"]), len(functions))),
    }
    return {path: json.dumps(value, indent=2) + "\n" for path, value in files.items()}


def committed(root, path):
    """The file as HEAD has it, or None."""
    r = subprocess.run(["git", "show", "HEAD:" + path], cwd=root, capture_output=True)
    return r.stdout.decode() if r.returncode == 0 else None


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--root", default=HERE.parent, type=Path)
    args = ap.parse_args(argv)
    try:
        project = Project(args.root)
        files = badges(project)
    except BuildError as e:
        print("badges: %s" % e)
        return 2
    messages = ", ".join("%(label)s %(message)s" % json.loads(text) for text in files.values())
    if args.check:
        old = [path for path, text in files.items() if committed(project.root, path) != text]
        if old:
            print("badges: out of date: %s (now %s)" % (", ".join(old), messages))
            return 1
        print("badges: current (%s)" % messages)
        return 0
    written = 0
    for path, text in files.items():
        target = project.root / path
        if not target.exists() or target.read_text() != text:
            target.parent.mkdir(exist_ok=True)
            target.write_text(text)
            written += 1
    print("badges: %d file(s) written (%s)" % (written, messages))
    return 0


if __name__ == "__main__":
    sys.exit(main())
