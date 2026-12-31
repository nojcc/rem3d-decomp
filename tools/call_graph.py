#!/usr/bin/env python3
"""call_graph.py: write config/us/call_graph.csv, the calls between the functions of .text.

One row for each function that calls another: its address, and the addresses of the functions its code branches to,
once each, in address order. Calls and tail calls count, and so does running on into the next function where the
linker removed a tail call. A call through a pointer, as every virtual call is, names no function and is not listed.
The calls are those tools/groups.py follows in orig/us/code.bin; the table holds addresses only.

Usage:
  python3 tools/call_graph.py           write the table
  python3 tools/call_graph.py --check   exit 1 if the table on disk differs
"""

import argparse
import csv
import io
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import groups  # noqa: E402
from project import VERSION, BuildError, Project  # noqa: E402

FIELDS = ("address", "calls")


def path_of(root):
    return Path(root) / "config" / VERSION / "call_graph.csv"


def table(edges, functions):
    """The table's text, for the edges between nodes that groups.Graph finds."""
    out = io.StringIO()
    writer = csv.writer(out, lineterminator="\n")
    writer.writerow(FIELDS)
    for caller, targets in sorted((f, t) for f, t in groups.direct(edges).items() if f in functions):
        called = sorted({t for t in targets if t in functions and t != caller})
        if called:
            writer.writerow(["%08x" % caller, " ".join("%08x" % t for t in called)])
    return out.getvalue()


def load(root):
    """address -> the addresses of the functions it calls."""
    with open(path_of(root), newline="") as f:
        return {int(r["address"], 16): [int(t, 16) for t in r["calls"].split()] for r in csv.DictReader(f)}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="compare with the table on disk instead of writing it")
    args = ap.parse_args(argv)
    project = Project(groups.ROOT)
    analysis = groups.analyze(project)
    text = table(analysis.graph.edges, analysis.image.functions)
    path = path_of(project.root)
    if args.check:
        if not path.exists() or path.read_text() != text:
            print("call_graph: %s is out of date: python3 tools/call_graph.py" % path.relative_to(project.root))
            return 1
    else:
        path.write_text(text)
    print("call_graph: %d functions that call others" % (text.count("\n") - 1))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
