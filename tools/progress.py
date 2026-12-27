#!/usr/bin/env python3
"""progress.py: matched code bytes, from the last build's own result (build/us/report.json).

    python3 tools/progress.py [--table FILE]

Code bytes are the function table's "code" column: a function without its literal pool. A library has its own
total only once config/us/libraries.json gives it "ranges" ([["0x100000", "0x200000"], ...]).
"""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from project import BuildError, Project, owner  # noqa: E402


def summarize(report, functions, libraries):
    """(matched, total, [(library, matched, total or None, functions)])."""
    rows = []
    # A function counts for the library that owns its address; where no range covers it, for its unit's.
    owned = [(owner(libraries, int(f["address"], 16)) or f["library"], f) for f in report["functions"]]
    for name, lib in libraries.items():
        placed = [f for library, f in owned if library == name]
        total = None
        if lib.get("ranges"):
            ranges = [(int(a, 16), int(b, 16)) for a, b in lib["ranges"]]
            total = sum(f["code"] for a, f in functions.items() if any(lo <= a < hi for lo, hi in ranges))
        rows.append((name, sum(f["code"] for f in placed), total, len(placed)))
    return sum(r[1] for r in rows), sum(f["code"] for f in functions.values()), rows


def part(matched, total):
    if total is None:
        return "%d bytes" % matched
    return "%d / %d bytes (%.3f%%)" % (matched, total, 100.0 * matched / total if total else 0)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--table", help="function table (default config/us/functions.csv)")
    ap.add_argument("--root", default=Path(__file__).resolve().parent.parent)
    args = ap.parse_args(argv)
    project = Project(args.root, args.table)
    path = project.build / "report.json"
    if not path.exists():
        raise BuildError("no build/us/report.json: run python3 compile.py first")
    matched, total, rows = summarize(json.loads(path.read_text()), project.functions(), project.config["libraries"])
    print("matched code: %s" % part(matched, total))
    for name, m, t, count in rows:
        print("  %-10s %s, %d functions" % (name, part(m, t), count))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
