#!/usr/bin/env python3
"""symbol_names.py: the mangled names in symbols/ are names, and for something compiled the ones the compiler gives.

A row with a wrong mangled name is ignored without a word: its function is just not placed. This reports a row whose
mangled name no compiled file defines or refers to, although a compiled file defines that function (under another
signature or spelling) or other members of its class. Run it after compile.py.

A row for something not yet written has nothing to be compared with, so every C++ name in symbols/functions.csv and
symbols/data.csv must also demangle (arm-none-eabi-c++filt), and in functions.csv demangle to the row's name. Other
names (C and runtime functions, static initialisers, a file's <Func1> helpers) are not looked at.

    python3 tools/checks/symbol_names.py

Exit codes: 0 pass, 1 a row is wrong.
"""

import argparse
import csv
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent), str(HERE)]
import compiler  # noqa: E402
import repo_files  # noqa: E402
from elf import SHN_UNDEF, Elf  # noqa: E402
from project import Project  # noqa: E402

import symbols  # noqa: E402

NAMESPACE = re.compile(r"\bnamespace\s+(\w+)\s*\{")
NUMBER = re.compile(r"\d+")
UNSIGNED = re.compile(r"(?<=[<, ])(\d+)u(?=[,>])")  # c++filt writes an unsigned template argument as 0u
CXXFILT = "arm-none-eabi-c++filt"


def qualified(sym):
    """A C++ symbol's name with its scopes, as the table writes it (Foo::bar, Foo::Foo, Foo::~Foo); else None."""
    m = re.match(r"_Z(N[KVL]*)?L?", sym)
    if not m:
        return None
    i, names = m.end(), []
    while digits := NUMBER.match(sym, i):
        i = digits.end() + int(digits.group())
        names.append(sym[digits.end() : i])
        if not m.group(1):
            break
    if not names:
        return None
    if m.group(1) and re.match(r"C[123]", sym[i:]):
        names.append(names[-1])
    elif m.group(1) and re.match(r"D[012]", sym[i:]):
        names.append("~" + names[-1])
    elif m.group(1) and sym[i : i + 1] != "E":
        return None  # an operator or a template: not compared
    return "::".join(names)


def demangle(names):
    """{name: what c++filt makes of it}, in one call; a name it cannot read stays as it is."""
    names = sorted(set(names))
    out = subprocess.run([CXXFILT], input="".join(n + "\n" for n in names), capture_output=True, text=True, check=True)
    lines = out.stdout.splitlines()
    assert len(lines) == len(names)
    return dict(zip(names, lines))


def misspelled(rows, data, demangled):
    """A line for each C++ name that does not demangle, or in a row of rows to another name than the row's.
    rows are (address, name, mangled); data are (address, mangled)."""
    found = []
    for address, name, mangled in rows + [(address, None, mangled) for address, mangled in data]:
        if not mangled.startswith("_Z"):
            continue
        full = UNSIGNED.sub(r"\1", demangled[mangled])
        if full == mangled:
            found.append("%s: %s does not demangle" % (address, mangled))
        elif name is not None:
            # Only a function template is written with its return type in front.
            before = r"(?:.* )?" if name.endswith(">") else ""
            if not re.match(before + re.escape(name) + r"(\(|$)", full):
                found.append("%s: %s: %s is %s" % (address, name, mangled, full))
    return found


def problems(rows, defined, referred, namespaces):
    """A line for each wrong row. rows are (address, name, mangled); defined and referred are symbol names."""
    known = defined | referred
    known |= {a for a in map(symbols.alias, known) if a}
    spelled, classes = {}, set()
    for sym in sorted(defined):
        name = qualified(sym)
        if name is None:
            continue
        spelled.setdefault(name, sym)
        scope = name.rpartition("::")[0]
        if scope and scope.rpartition("::")[2] not in namespaces:
            classes.add(scope)
    found = []
    for address, name, mangled in rows:
        if not mangled or mangled in known:
            continue
        scope = name.rpartition("::")[0]
        if name in spelled:
            found.append("%s: %s is compiled as %s, not %s" % (address, name, spelled[name], mangled))
        elif scope in classes:
            found.append("%s: %s: no compiled file defines or refers to %s" % (address, name, mangled))
    return found


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--root", default=HERE.parents[1], type=Path)
    args = ap.parse_args(argv)
    project = Project(args.root)
    defined, referred = set(), set()
    for unit in compiler.units(project):
        if not unit.obj.exists():
            print("symbol_names: no %s; run python3 compile.py first" % unit.obj)
            return 1
        for y in Elf.load(unit.obj).symbols():
            if y["name"]:
                (referred if y["shndx"] == SHN_UNDEF else defined).add(y["name"])
    namespaces = set()
    for rel in repo_files.files("src", "include"):
        namespaces.update(NAMESPACE.findall((project.root / rel).read_text(encoding="utf-8")))
    with open(project.root / "symbols" / "functions.csv", newline="") as f:
        rows = [(r["vaddr"], r["name"], r["mangled"] or "") for r in csv.DictReader(f)]
    with open(project.root / "symbols" / "data.csv", newline="") as f:
        data = [(r["vaddr"], r["name"]) for r in csv.DictReader(f)]
    demangled = demangle([row[-1] for row in rows + data if row[-1].startswith("_Z")])
    found = misspelled(rows, data, demangled) + problems(rows, defined, referred, namespaces)
    if found:
        print("\n".join(found))
        return 1
    print("symbol_names: %d function and %d data rows agree with the names" % (len(rows), len(data)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
