#!/usr/bin/env python3
"""absent_functions.py: the sources define no function that the original does not have.

The build compares every function it places. This reads what it could not hold against the original
(build/us/unplaced.json, see tools/unplaced.py) and fails on each case that config/us/exceptions.json does not list
under "absent-functions".

kinds:
    pure-slot            the original's slot holds __cxa_pure_virtual: declare the function "= 0"
    shared-slot          the original has one function in this slot of several classes, which we name differently: the
                         class declares an override that the original does not have
    unplaced-slot        the original has a function in this slot, and the body here is not placed there
    removed-slot         the original's slot holds zero, so there is nothing to hold a body against: declare the function
                         without one (inline, if it would otherwise be the key function, which moves the vtable)
    unchecked-slot       a slot of a vtable that cannot be located in the original, or whose end is not known
    unchecked-slot-body  such a slot, filled by a body that nothing else places
    no-slot              a compiled function without an address, in no vtable and called by no compared code
    nonmatching-address  a NON_MATCHING function without a function of the original to its name: give it its row in
                         symbols/functions.csv, or a comment with its address
    wrong-address        an address that is no function of the original, or a compared function's

What it cannot see: a function that the compiler inlined everywhere leaves nothing to look at; a body in a slot or
table that is listed is accepted whatever it does; a declaration without a body is looked at only for the first two
kinds; a NON_MATCHING function's address is only known to be some function's start.

    python3 tools/checks/absent_functions.py          check (after python3 compile.py)
    python3 tools/checks/absent_functions.py --all    print every finding, listed or not

Exit codes: 0 pass, 1 a finding is not listed, or an entry allows more than there is.
"""

import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent), str(HERE)]
import cxx  # noqa: E402
from project import Project  # noqa: E402

CHECK = "absent-functions"
Finding = collections.namedtuple("Finding", "file line symbol kind text")
BY_CLASS = ("removed-slot", "unchecked-slot", "unchecked-slot-body")  # one entry lists a class's, with their number
FOLDERS = {"mercs": "include/game", "app": "include/demo"}


def demangle(names):
    """name -> the C++ name without parameters."""
    if not names:
        return {}
    r = subprocess.run(["arm-none-eabi-c++filt"], input="\n".join(names), capture_output=True, text=True, check=True)
    return {name: _without_parameters(full) for name, full in zip(names, r.stdout.splitlines())}


OPERATOR = re.compile(r"(?<=operator)(<<=|>>=|<=>|<<|>>|<=|>=|->\*|->|<|>|\(\))")


def _mask(name):
    """The name without the brackets that are no brackets, at the same length."""
    name = name.replace("(anonymous namespace)", "{anonymous namespace}")
    return OPERATOR.sub(lambda m: "_" * len(m.group()), name)


def _without_parameters(full):
    """The qualified name: c++filt's line without the parameters and without a template function's return type."""
    masked = _mask(full)
    depth, start, end = 0, 0, len(full)
    for i, c in enumerate(masked):
        depth += {"<": 1, "{": 1, ">": -1, "}": -1}.get(c, 0)
        if c == "(" and not depth:
            end = i
            break
        if c == " " and not depth and "operator" not in masked[:i]:
            start = i + 1
    return full[start:end]


def split(name):
    """(class or namespace, name) of a qualified name; the :: inside template arguments stay."""
    masked = _mask(name)
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        depth += {">": 1, "}": 1, "<": -1, "{": -1}.get(masked[i], 0)
        if not depth and masked[i - 1 : i + 1] == "::":
            return name[: i - 1], name[i + 1 :]
    return "", name


class Sources:
    def __init__(self, root):
        self.root = Path(root)
        self.headers = {}
        for folder in ("include", "src"):
            for path in sorted((self.root / folder).rglob("*.h")):
                self.headers[path.relative_to(self.root).as_posix()] = path.read_text(errors="replace")

    def declaration(self, cls):
        """(header, line) of the class, or None: no name, a namespace, or a class that no header declares."""
        plain = re.sub(r"<.*>", "", cls).split("::")
        first = FOLDERS.get(plain[0], "include/engine")
        if plain[0] in FOLDERS:
            plain = plain[1:]
        if not plain or not all(plain):
            return None
        word = r"^[ \t]*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+%s\b[^;{]*\{"
        for path, text in sorted(self.headers.items(), key=lambda h: (not h[0].startswith(first), h[0])):
            at = 0
            for part in plain:
                m = re.compile(word % re.escape(part), re.M).search(text, at)
                if not m:
                    break
                at = m.end()
            else:
                return path, text.count("\n", 0, m.start()) + 1
        return None

    def definition(self, unit, qualified):
        """(file, line) of the function: its definition in its unit, else its line in the class, else the class."""
        cls, member = split(qualified)
        call = r"(?<![\w~])%s\s*\(" % re.escape(re.sub(r"<.*>$", "", member) if member[:8] != "operator" else member)
        source = self.root / (unit + ".cpp")
        lines = source.read_text(errors="replace").splitlines() if source.exists() else []
        found = self.declaration(cls)
        if cls:
            short = re.sub(r"<.*>", "", cls).split("::")[-1]
            pattern = re.compile(r"\b%s(?:<[^>]*>)?::%s" % (re.escape(short), call))
            for i, line in enumerate(lines):
                if pattern.search(line):
                    return unit + ".cpp", i + 1
        if found:
            path, start = found
            for i, line in enumerate(self.headers[path].splitlines()[start - 1 :]):
                if re.search(call, line):
                    return path, start + i
            return found
        # A function of no class, in a namespace or not: the first line that names it and does not end a statement.
        for i, line in enumerate(lines):
            if re.search(call, line) and not line.split("//")[0].rstrip().endswith(";"):
                return unit + ".cpp", i + 1
        return unit + ".cpp", 1

    def comment_address(self, file, line):
        """The addresses that the comment above this line names."""
        lines = (self.root / file).read_text(errors="replace").splitlines()
        found, i = [], line - 2
        while i >= 0 and lines[i].lstrip().startswith(("//", "#if", "template")):
            found += [int(a, 16) for a in re.findall(r"\b(?:0x)?([0-9a-f]{8})\b", lines[i])]
            i -= 1
        return found


def find(root):
    project = Project(root)
    listing = project.build / "unplaced.json"
    if not listing.exists():
        raise SystemExit("%s: no %s; run python3 compile.py first" % (CHECK, listing.relative_to(project.root)))
    rows = json.loads(listing.read_text())
    names = sorted({r["name"] for r in rows} | {r["table"] for r in rows if r["table"]})
    plain = demangle(names)
    sources, functions = Sources(root), project.functions()
    out = []
    for r in rows:
        kind, qualified = r["kind"], plain[r["name"]]
        table = plain.get(r["table"], "").removeprefix("vtable for ")
        if r["unit"] == "symbols/functions":
            file, line = "symbols/functions.csv", 1
        else:
            file, line = sources.definition(r["unit"], qualified)
        if kind == "nonmatching-address" and any(a in functions for a in sources.comment_address(file, line)):
            continue
        symbol = qualified
        if kind in BY_CLASS:
            symbol = table if kind.startswith("unchecked") else split(qualified)[0]
            declared = sources.declaration(symbol)
            file = declared[0] if declared else r["unit"] + ".cpp"
        text = qualified
        if r["offset"] is not None:
            text += " at %s +0x%x" % (table, r["offset"])
        if r["original"] is not None:
            text += ", the original has %08x" % r["original"]
        out.append(Finding(file, line, symbol, kind, text))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--root", default=HERE.parent.parent, type=Path)
    ap.add_argument("--all", action="store_true", help="print every finding, listed or not")
    args = ap.parse_args(argv)
    exceptions = cxx.load_exceptions(args.root, CHECK)
    findings = find(args.root)
    new, stale = cxx.compare(findings, exceptions)
    for f in findings if args.all else new:
        print("%s:%d: %s [%s] %s" % (f.file, f.line, f.symbol or "(file)", f.kind, f.text))
    for (path, symbol, kind), n in stale:
        print(
            "%s: %s [%s] of %s allows %d more than there are: lower or remove it"
            % (path, symbol, kind, cxx.EXCEPTIONS, n)
        )
    if new:
        print(
            "The original has no such function, or nothing shows that it has: give it its address, declare it without"
        )
        print('a body or "= 0", or remove it. tools/checks/absent_functions.py says what each kind means.')
    print("%s: %d findings, %d not listed, %d listed in vain" % (CHECK, len(findings), len(new), len(stale)))
    return 1 if new or stale else 0


if __name__ == "__main__":
    sys.exit(main())
