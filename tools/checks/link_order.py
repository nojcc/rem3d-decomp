#!/usr/bin/env python3
"""link_order.py: the names of symbols/functions.csv fit the order in which the linker put the functions, and those
of the static initialisers in symbols/data.csv the order of theirs.

armlink sorted its sections by name, in ASCII (docs/executable.md, "Link order"): "i.<symbol>" for a function and
"t.<symbol>" for an instance of a template. So of two real names, the one at the lower address sorts first. This
reports names that cannot both be right. Every two names are compared, of any class, as far as both are known:

- A helper armcc generated, <Func1>@file in the table, is in the section i.<Func1>: before every C++ name.
- Of a function named FUN_<address> or vf<offset> only the start of its C++ name is known: whether it is free,
  a member or a const member, and whether it is a template's. That much is compared: free functions come before all
  members, and members that are not const before all const ones. A C name of that kind says nothing.
- Nothing of a class Unk<address> is compared: where such a class is nested is a guess too.
- A function that ends in "mov r0, r0" made a tail call: the linker moved it next to its callee and dropped the branch.
  Where it lies says nothing about its name.
- Of the outermost names of the two programs only the length is known (mercs and app stand in for them), and the
  namespaces below them are not written. Two of their names are compared whole only under one outermost class.
- The prefix unk_ is ours: two names that have it are compared with each other after it, and with no others.
- Only code that a library owns is compared, the runtime apart: among unassigned code and in the prebuilt C library
  no order is known. Nor are C names that begin with __ (the compiler's helpers) or lie before the first C++ name
  (assembly).

Constructors, destructors, inline copies that another file kept and the functions that "elsewhere" lists need no
exception: their section has their own name, wherever it came from.

The static initialisers, __sti___<n>_<file>_cpp, lie by n, the length of <file>_cpp, and then by the file's name, so
each address limits the name of our file (docs/executable.md, "Link order"). Both programs' files are compared.

    python3 tools/checks/link_order.py

Exit codes: 0 pass, 1 names are out of order.
"""

import argparse
import csv
import re
import struct
import sys
from collections import namedtuple
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from armlink import MOV_R0_R0  # noqa: E402
from project import BuildError, Project, owner  # noqa: E402

PROGRAMS = ("mercs", "app")  # our names for the two programs' outermost names, of the right length
# The start of a placeholder's section, up to what nothing is known of: "#" stands for some digit.
START = re.compile(r"_Z(N[rVK]*|L)?")
PLACEHOLDER = re.compile(r"(FUN_[0-9a-fA-F]{8}|vf[0-9A-F]+)$")
OUR_CLASS = re.compile(r"Unk[0-9a-fA-F]{2,}$")
LENGTH = re.compile(r"\d+")

INITIALISER = re.compile(r"__sti___(\d+)_(\w+)_cpp$")

# section: the section's name, or for a placeholder its start (partial); unknown: (where, what) for each part from
# which section is our own guess.
Row = namedtuple("Row", "address name section unknown partial", defaults=(False,))


def parts(symbol):
    """The source names of a C++ symbol's name as (index of the length, index of the name, name), and whether it is
    an instance of a template."""
    m = re.match(r"_Z(N[rVK]*)?(L|St)?", symbol)
    i, found, template = m.end(), [], False
    while digits := LENGTH.match(symbol, i):
        end = digits.end() + int(digits.group())
        found.append((i, digits.end(), symbol[digits.end() : end]))
        i = end
        if symbol[i : i + 1] == "I":
            template = True
            depth = 0
            while i < len(symbol):  # skip the arguments, names included
                if inner := LENGTH.match(symbol, i):
                    i = inner.end() + int(inner.group())
                    continue
                depth += {"I": 1, "N": 1, "E": -1}.get(symbol[i], 0)
                i += 1
                if not depth:
                    break
        if not m.group(1):
            break
    return found, template


def read_name(address, name, symbol):
    """The Row of a name, or None if it says nothing about where the function lies."""
    if not symbol.startswith("_Z"):
        if PLACEHOLDER.match(symbol):
            return None
        unknown = ((2, "unk_"),) if symbol.startswith("unk_") else ()
        return Row(address, name, "i." + symbol, unknown)
    found, template = parts(symbol)
    if any(OUR_CLASS.match(part) for _, _, part in found):
        return None
    if found and PLACEHOLDER.match(found[-1][2]):
        start = START.match(symbol).group()
        if not start.startswith("_ZN") or start == "_ZN":  # a length follows, unless "const" already ends the start
            start += "#"
        return Row(address, name, ("t." if template else "i.") + start, (), True)
    unknown = []
    if len(found) > 1 and found[0][2] in PROGRAMS:
        unknown.append((2 + found[0][1], found[0][2] + "::" + found[1][2]))
    return Row(address, name, ("t." if template else "i.") + symbol, tuple(unknown))


def cut(section, length):
    """The start of a section's name, every digit counting as the same where it ends."""
    start = section[:length]
    return start[:-1] + "0" if start[-1] == "#" or start[-1].isdigit() else start


def wrong(low, high):
    """Whether the names of two rows, low at the lower address, cannot both be right."""
    a, b = low.section, high.section
    if low.partial or high.partial:
        length = min(len(row.section) for row in (low, high) if row.partial)
        a, b = (cut(section, length) for section in (a, b))
    if a <= b:
        return False
    at = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    before = [{u for u in row.unknown if u[0] <= at} for row in (low, high)]
    return before[0] == before[1]


def compared_rows(rows, functions, libraries, original, base):
    """The rows of the table that the order says something about, by address. rows are (address, name, mangled)."""
    first_cpp = min((a for a, _, m in rows if m.startswith("_Z")), default=0)
    found = []
    for address, name, mangled in rows:
        symbol = mangled or name
        helper = symbol.startswith("<")
        if helper:
            symbol = symbol.partition("@")[0]  # the file is not part of the section's name
        function = functions.get(address)
        if function is None or "::" in symbol or owner(libraries, address) in (None, "runtime"):
            continue
        if not (helper or symbol.startswith("_Z")) and (symbol.startswith("__") or address < first_cpp):
            continue
        last = address + function["size"] - 4
        if not function["thumb"] and struct.unpack_from("<I", original, last - base)[0] == MOV_R0_R0:
            continue
        row = read_name(address, name, symbol)
        if row:
            found.append(row)
    return sorted(found)


def initialiser_rows(rows):
    """The Rows of the static initialisers among (address, name, unit), by address. Their section stands for the
    order they have, which is by the number as a number."""
    found = []
    for address, name, unit in rows:
        if match := INITIALISER.match(name):
            found.append(Row(address, unit, "%03d_%s" % (int(match[1]), match[2]), ()))
    return sorted(found)


def problems(rows):
    """A line for each name that has to go, rows being by address: the one that disagrees with the most others
    first."""
    against = {}
    for i, low in enumerate(rows):
        for high in rows[i + 1 :]:
            if wrong(low, high):
                against.setdefault(low, set()).add(high)
                against.setdefault(high, set()).add(low)
    lines = []
    while against:
        row = max(against, key=lambda r: (len(against[r]), -r.address))
        others = sorted(against.pop(row))
        other = others[0]
        low, high = sorted((row, other))
        more = " (and %d more)" % (len(others) - 1) if len(others) > 1 else ""
        lines.append(
            "%08x %s (%s) cannot lie before %08x %s (%s)%s"
            % (low.address, low.name, low.section, high.address, high.name, high.section, more)
        )
        for o in others:
            against[o].discard(row)
            if not against[o]:
                del against[o]
    return lines


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--root", default=HERE.parents[1], type=Path)
    args = ap.parse_args(argv)
    try:
        project = Project(args.root)
        original, functions = project.original(), project.functions()
    except BuildError as e:
        print("link_order: %s" % e)
        return 1
    with open(project.root / "symbols" / "functions.csv", newline="") as f:
        table = [(int(r["vaddr"], 16), r["name"], r["mangled"]) for r in csv.DictReader(f)]
    rows = compared_rows(table, functions, project.config["libraries"], original, project.base)
    with open(project.root / "symbols" / "data.csv", newline="") as f:
        data = [(int(r["vaddr"], 16), r["name"], r["unit"]) for r in csv.DictReader(f)]
    initialisers = initialiser_rows(data)
    lines = problems(rows) + problems(initialisers)
    if lines:
        print("\n".join(lines))
        print("link_order: %d name(s) do not fit the link order (docs/executable.md)" % len(lines))
        return 1
    print("link_order: %d names and %d static initialisers fit the link order" % (len(rows), len(initialisers)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
