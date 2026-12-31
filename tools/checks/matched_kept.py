#!/usr/bin/env python3
"""matched_kept.py: no function that was matched is lost.

config/us/matched.csv lists every matched function by address, and config/us/unmatched.csv every function whose C
does not match yet. This compares them with the last build (build/us/report.json) and fails when a matched function
is no longer placed, or when a list is not the build's.

    python3 tools/checks/matched_kept.py               check
    python3 tools/checks/matched_kept.py --base FILE   also keep everything FILE lists (the committed list)
    python3 tools/checks/matched_kept.py --write       rewrite both lists, only if nothing matched is lost
    python3 tools/checks/matched_kept.py --allow-lost 0x123456,...   accept a removal made on purpose

Exit codes: 0 pass, 1 a function is lost or a list is out of date.
"""

import argparse
import csv
import io
import json
import sys
from pathlib import Path

FIELDS = ["address", "name", "unit"]


def read_list(text):
    return {int(r["address"], 16): (r["name"], r["unit"]) for r in csv.DictReader(io.StringIO(text))}


def write_list(path, rows):
    with open(path, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(FIELDS)
        for address in sorted(rows):
            w.writerow(["%08x" % address, *rows[address]])


def rows_of(functions):
    """The rows of a list for functions of the report."""
    return {int(f["address"], 16): (f["name"], f["unit"]) for f in functions}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--base", help="another list whose functions must still be placed")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--allow-lost", default="")
    ap.add_argument("--root", default=Path(__file__).resolve().parents[2], type=Path)
    args = ap.parse_args(argv)
    report = args.root / "build" / "us" / "report.json"
    listing = args.root / "config" / "us" / "matched.csv"
    unmatched_listing = listing.with_name("unmatched.csv")
    if not report.exists():
        print("matched_kept: no build/us/report.json; run python3 compile.py first")
        return 1
    built = json.loads(report.read_text())
    now, unmatched = rows_of(built["functions"]), rows_of(built["unmatched"])
    listed, unmatched_listed = (read_list(p.read_text()) if p.exists() else {} for p in (listing, unmatched_listing))
    wanted = dict(listed)
    if args.base:
        wanted.update(read_list(Path(args.base).read_text()))
    allowed = {int(a, 16) for a in args.allow_lost.split(",") if a}
    lost = sorted(set(wanted) - set(now) - allowed)
    if lost:
        print("matched_kept: %d function(s) matched before are no longer placed:" % len(lost))
        for address in lost:
            print("  %08x  %s  (%s)" % (address, *wanted[address]))
        return 1
    if args.write:
        write_list(listing, now)
        write_list(unmatched_listing, unmatched)
    for path, was, rows in ((listing, listed, now), (unmatched_listing, unmatched_listed, unmatched)):
        if was != rows and not args.write:
            print("matched_kept: config/us/%s is out of date: python3 tools/checks/matched_kept.py --write" % path.name)
            return 1
    print("matched_kept: %d functions, none lost; %d with C that does not match" % (len(now), len(unmatched)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
