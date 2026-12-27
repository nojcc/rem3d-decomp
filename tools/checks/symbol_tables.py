#!/usr/bin/env python3
"""symbol_tables.py: symbols/*.csv and the matched list are sorted by address and hold nothing twice.

These files are merged line by line (.gitattributes), so two branches that add rows never conflict; what such a merge
can leave behind is caught here. An address may have one row, and a symbol one row: the mangled name, or the name where
there is none (in data.csv, one row for each unit).

    python3 tools/checks/symbol_tables.py          check
    python3 tools/checks/symbol_tables.py --fix    sort the rows and drop identical ones
"""

import argparse
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TABLES = ("symbols/functions.csv", "symbols/data.csv", "config/us/matched.csv")


def address_of(line):
    return int(line.split(",", 1)[0], 16)


def fix(path):
    header, *rows = path.read_text().splitlines()
    ordered = sorted(dict.fromkeys(r for r in rows if r), key=address_of)
    path.write_text("\n".join([header, *ordered]) + "\n")


def problems(path, rel):
    """What is wrong with one table, a line for each."""
    found = []
    addresses, names = {}, {}
    previous = -1
    with open(path, newline="") as f:
        reader = csv.reader(f)
        header = next(reader, [])
        for row in reader:
            where = "%s:%d" % (rel, reader.line_num)
            if len(row) != len(header):
                found.append("%s: expected %d fields" % (where, len(header)))
                continue
            record = dict(zip(header, row))
            address = address_of(row[0])
            if address < previous:
                found.append("%s: %08x is out of order" % (where, address))
            previous = max(previous, address)
            if address in addresses:
                found.append("%s: %08x is also on line %d" % (where, address, addresses[address]))
            addresses[address] = reader.line_num
            if rel == "config/us/matched.csv":
                continue  # its names are the compiler's, and a unit's static functions may share one
            symbol = record.get("mangled") or record.get("name")  # overloads share a name
            key = (symbol, record.get("unit") if rel.endswith("data.csv") else None)
            if key in names:
                found.append("%s: %s is also on line %d" % (where, symbol, names[key]))
            names[key] = reader.line_num
    return found


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--root", default=ROOT, type=Path)
    args = ap.parse_args(argv)
    found = []
    for rel in TABLES:
        path = args.root / rel
        if not path.exists():
            continue
        if args.fix:
            fix(path)
        found += problems(path, rel)
    if found:
        print("\n".join(found))
        return 1
    print("symbol_tables: sorted, nothing twice")
    return 0


if __name__ == "__main__":
    sys.exit(main())
