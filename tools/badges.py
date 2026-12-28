#!/usr/bin/env python3
"""badges.py: the numbers of the README's two badges, as shields.io endpoint files.

    python3 tools/badges.py              # writes build/badges/badges/code.json and functions.json
    python3 tools/badges.py --out _site  # what .github/workflows/pages.yml publishes

The numbers come from committed files only. They cover the functions of config/us/functions.csv in the groups of
COUNTED, the main game and the engine: the Revelations demo and the third-party libraries count neither as matched
nor in the totals. A function is a row of kind "func"; the rows of kind "data" and "pad" are no functions. Code is the
table's "code" column, a function without its literal pool, as in tools/progress.py. The matched functions are those of
config/us/matched.csv: a build fails unless each of them has the original's size and bytes.
"""

import argparse
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
for folder in (HERE, HERE / "checks"):
    sys.path.insert(0, str(folder))
from matched_kept import read_list  # noqa: E402
from project import VERSION, BuildError, Project  # noqa: E402

COUNTED = ("main", "uncertain", "startup")  # the groups of docs/executable.md that the project covers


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


def badges(project):
    """path -> contents of each badge's file."""
    functions = project.functions()
    matched = read_list((project.root / "config" / VERSION / "matched.csv").read_text())
    unknown = [address for address in matched if address not in functions]
    if unknown:
        raise BuildError("config/%s/matched.csv lists %08x, which is no function" % (VERSION, unknown[0]))
    counted = {address: f for address, f in functions.items() if f["group"] in COUNTED}
    matched = [address for address in matched if address in counted]
    code = sum(counted[address]["code"] for address in matched)
    total = sum(f["code"] for f in counted.values())
    files = {
        "badges/code.json": badge("Code", pct(100.0 * code / total if total else 0)),
        "badges/functions.json": badge("Functions", "{:,} / {:,}".format(len(matched), len(counted))),
    }
    return {path: json.dumps(value, indent=1) + "\n" for path, value in files.items()}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", type=Path, help="folder to write to (default build/badges)")
    ap.add_argument("--root", default=HERE.parent, type=Path)
    args = ap.parse_args(argv)
    out = args.out or args.root / "build" / "badges"
    for path, text in badges(Project(args.root)).items():
        target = out / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text)
        print("%(label)s %(message)s" % json.loads(text))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
