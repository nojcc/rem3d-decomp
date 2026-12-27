"""symbols.py: resolve a compiled object's symbol names to addresses.

symbols/functions.csv (vaddr,name,mangled) names functions; a C++ function also has the symbol armcc gives it.
symbols/data.csv (vaddr,name,unit) names data; a row with a unit (a source path without its suffix) applies to
that file only, for statics and for a section without a named object. armcc names a helper it generates <Func1>,
<Func2> and so on, anew in every file: such a row's mangled name is <Func1>@src/dir/file, which applies to that
file only (a row's unit, without a column for it). A name FUN_<8 hex digits> or
DAT_<8 hex digits> needs no row, also as a C++ function or member (the last part of its mangled name).
"""

import csv
import re

from project import BuildError

AUTO = re.compile(r"^(FUN|DAT)_([0-9a-fA-F]{8})$")
# The base object and complete object names of a constructor or destructor share one body.
ALIASES = {"C1": "C2", "C2": "C1", "D1": "D2", "D2": "D1"}


def innermost(sym):
    """The last source name of a C++ function or variable (_ZN3Foo3barEv and _Z3bari give bar); else sym."""
    if not sym.startswith("_Z"):
        return sym
    nested = sym.startswith("_ZN")
    i = 3 if nested else 2
    while i < len(sym) and sym[i] in "KVL":
        i += 1
    name = None
    while True:
        m = re.compile(r"\d+").match(sym, i)
        if not m:
            break
        i = m.end() + int(m.group())
        name = sym[m.end() : i]
        if not nested:
            break
    if name is None or (nested and sym[i : i + 1] != "E"):
        return sym
    return name


def scopes(sym):
    """The classes and namespaces that a C++ member symbol names, outermost first; [] for anything else. A
    template's name is the last one read."""
    m = re.match(r"_ZN[KVL]*", sym)
    if not m:
        return []
    i, names = m.end(), []
    while digits := re.compile(r"\d+").match(sym, i):
        i = digits.end() + int(digits.group())
        names.append(sym[digits.end() : i])
    # Before E the last name is the function or variable itself; before a constructor or template it is not.
    return names[:-1] if sym[i : i + 1] == "E" else names


def alias(sym):
    """The other name of a constructor or destructor symbol (C1 and C2, D1 and D2), or None."""
    m = re.match(r"^(_ZN.*\d.*)([CD][12])(E.*)$", sym)
    return m.group(1) + ALIASES[m.group(2)] + m.group(3) if m else None


class Names:
    def __init__(self, root):
        self.functions = {}
        self.data = {}
        self.unit_data = {}
        self.helpers = {}  # (unit, <FuncN>) -> address
        for r in self._rows(root / "symbols" / "functions.csv"):
            addr = int(r["vaddr"], 16)
            helper, _, unit = (r.get("mangled") or "").partition("@")
            if helper.startswith("<"):
                if not unit:
                    raise BuildError("symbols/functions.csv: %s needs its file: %s@src/..." % (helper, helper))
                self.helpers[unit, helper] = addr
                continue
            self.functions[r["name"]] = addr
            if r.get("mangled"):
                self.functions[r["mangled"]] = addr
        for r in self._rows(root / "symbols" / "data.csv"):
            if r.get("unit"):
                self.unit_data[r["unit"], r["name"]] = int(r["vaddr"], 16)
            else:
                self.data[r["name"]] = int(r["vaddr"], 16)

    @staticmethod
    def _rows(path):
        if not path.exists():
            return []
        with open(path) as f:
            return list(csv.DictReader(f))

    def lookup(self, sym, unit=None):
        """The address of a symbol, or None."""
        if (unit, sym) in self.helpers:
            return self.helpers[unit, sym]
        for name in (sym, alias(sym)):
            if name is None:
                continue
            if (unit, name) in self.unit_data:
                return self.unit_data[unit, name]
            if name in self.functions:
                return self.functions[name]
            if name in self.data:
                return self.data[name]
        m = AUTO.match(innermost(sym))
        return int(m.group(2), 16) if m else None
