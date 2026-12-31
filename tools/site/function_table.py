"""function_table.py: what the project's tables say about every function in .text, for the site.

Reads only committed files: functions.csv, matched.csv, unmatched.csv, call_graph.csv and libraries.json in config/us/,
symbols/functions.csv, and the classes that the headers and sources declare. Names, addresses, sizes and calls only: no
game data.

A function's status is matched (the build places it), written (it has C that does not match yet) or unwritten (no C
yet). Its class is the one its own symbol names; a function without one is never given its neighbors'.
"""

import csv
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
for folder in (HERE.parent, HERE.parent / "checks"):
    sys.path.insert(0, str(folder))
import call_graph  # noqa: E402
import cxx  # noqa: E402
import type_layout  # noqa: E402
from matched_kept import read_list  # noqa: E402
from project import COUNTED, VERSION, BuildError, owner  # noqa: E402

import symbols  # noqa: E402

# The orders the site's columns index. site/app/data/domain.ts holds the same lists; the build fails if they differ.
STATUSES = ["matched", "written", "unwritten"]
GROUPS = [
    "engine-units",
    "engine-systems",
    "engine-other",
    "engine-none",
    "game-units",
    "game-other",
    "game-none",
    "unplaced",
    "demo",
    "libraries",
]
MATCHED, WRITTEN, NONE = range(3)
PROGRAMS = ("engine", "game")
NAMESPACES = ("mercs", "app")  # the two programs' own: not part of a class's name here
DEMO = ("demo", "demo_init")  # the groups of config/us/functions.csv that are the Revelations demo's
REGION = 0x80000  # code of no known file or class is kept together by 512 KB of addresses


def heights(nodes, calls):
    """{function: the longest chain of calls below it}, 0 for a leaf. Functions that call each other in a circle share
    one height (Tarjan's strongly connected components, without recursion)."""
    index, low, component, height = {}, {}, {}, []
    stack, on_stack = [], set()
    for root in nodes:
        if root in index:
            continue
        index[root] = low[root] = len(index)
        stack.append(root)
        on_stack.add(root)
        work = [(root, iter(calls.get(root, ())))]
        while work:
            v, targets = work[-1]
            for w in targets:
                if w not in index:
                    index[w] = low[w] = len(index)
                    stack.append(w)
                    on_stack.add(w)
                    work.append((w, iter(calls.get(w, ()))))
                    break
                if w in on_stack:
                    low[v] = min(low[v], index[w])
            else:
                work.pop()
                if work:
                    low[work[-1][0]] = min(low[work[-1][0]], low[v])
                if low[v] == index[v]:
                    # Components come out callees first, so the heights below this one are known.
                    members = stack[stack.index(v) :] if stack[-1] != v else [v]
                    del stack[-len(members) :]
                    on_stack.difference_update(members)
                    for m in members:
                        component[m] = len(height)
                    below = [
                        height[component[w]] for m in members for w in calls.get(m, ()) if component[w] != component[v]
                    ]
                    height.append(max(below, default=-1) + 1)
    return {v: height[component[v]] for v in nodes}


class Classes:
    """The classes that the headers and sources declare, and what each derives from."""

    def __init__(self, root):
        self.types = type_layout.index(cxx.read(root)).types

    def derives(self, name, bases):
        """Which of the bases the class is or derives from, or None. The first base is followed."""
        seen = set()
        while name and name not in seen:
            if name in bases:
                return name
            seen.add(name)
            name = self.base(name)
        return None

    def base(self, name):
        known = self.types.get(name)
        if known is None or not known.bases:
            return None
        words = known.bases[0]
        base = "".join(words[: words.index("<")] if "<" in words else words)
        scope = name.split("::")[:-1]
        for depth in range(len(scope), -1, -1):
            full = "::".join([*scope[:depth], base])
            if full in self.types:
                return full
        return base


def readable(symbol):
    """A compiled symbol as the code writes it, without its parameters: cArea::FUN_0012ec54."""
    return "::".join([*symbols.scopes(symbol), symbols.innermost(symbol)])


class FunctionTable:
    def __init__(self, project):
        config = project.root / "config" / VERSION
        self.functions = project.functions()
        self.addresses = sorted(self.functions)
        self.size = {a: f["code"] for a, f in self.functions.items()}
        self.libraries = project.config["libraries"]

        matched, unmatched = (read_list((config / name).read_text()) for name in ("matched.csv", "unmatched.csv"))
        written = {**unmatched, **matched}
        unknown = [a for a in written if a not in self.functions]
        if unknown:
            raise BuildError("%08x has C but is no function of config/%s/functions.csv" % (unknown[0], VERSION))
        self.status = {a: MATCHED if a in matched else WRITTEN if a in unmatched else NONE for a in self.addresses}
        self.unit = {a: unit for a, (_, unit) in written.items()}
        self.source = {
            path.with_suffix("").relative_to(project.root).as_posix(): path.relative_to(project.root).as_posix()
            for path in (project.root / "src").rglob("*")
            if path.suffix in (".c", ".cpp")
        }

        with open(project.root / "symbols" / "functions.csv", newline="") as f:
            rows = {int(r["vaddr"], 16): r for r in csv.DictReader(f)}
        self.names = {a: readable(symbol) for a, (symbol, _) in written.items()}
        self.names.update((a, r["name"]) for a, r in rows.items())
        symbol_of = {a: symbol for a, (symbol, _) in written.items()}
        symbol_of.update((a, r["mangled"]) for a, r in rows.items())
        self.scopes = {a: symbols.scopes(symbol) for a, symbol in symbol_of.items()}
        self.classes = Classes(project.root)

        # A function the table no longer has (its row was split or merged) is left out.
        graph = call_graph.load(project.root)
        self.calls = {a: [t for t in graph.get(a, ()) if t in self.functions] for a in self.addresses}
        self.height = heights(self.addresses, self.calls)

    def counted(self, a):
        """Whether the project covers the function: the main game and the engine."""
        return self.functions[a]["group"] in COUNTED

    def class_of(self, a):
        """(the outermost class that the function's symbol names, its name with the program's namespace), or None."""
        scopes = self.scopes.get(a, [])
        inside = [s for s in scopes if s not in NAMESPACES]
        if not inside:
            return None
        return inside[0], "::".join(scopes[: scopes.index(inside[0]) + 1])

    def program(self, a):
        """engine or game, by the address ranges of libraries.json, or None."""
        name = owner(self.libraries, a)
        return name if name in PROGRAMS else None

    def group(self, a):
        if not self.counted(a):
            return "demo" if self.functions[a]["group"] in DEMO else "libraries"
        program = self.program(a)
        if not program:
            return "unplaced"
        known = self.class_of(a)
        if not known:
            return program + "-none"
        base = self.classes.derives(known[1], ("cUnit", "cSystem", "cResource"))
        if base == "cUnit":
            return program + "-units"
        return "engine-systems" if base and program == "engine" else program + "-other"

    def file(self, a):
        """The source file a function is in; else its class, which is what its file will be named after; else where it
        is in memory."""
        if a in self.unit:
            return self.unit[a][len("src/") :]
        group = self.functions[a]["group"]
        if self.counted(a):
            place = self.program(a) or "program not known"
        else:
            place = "demo" if group in DEMO else group
        known = self.class_of(a)
        return "%s/%s" % (place, known[0] if known else "no class yet/0x%06X" % (a - a % REGION))


def deltas(values):
    """Each value less the one before it: smaller to send than the values."""
    return [b - a for a, b in zip([0] + values, values)]


def numbered(values):
    """(the distinct values in order of appearance, each value's number)."""
    index = {}
    return index, [index.setdefault(v, len(index)) for v in values]


def tables(code):
    """{file name: contents} of the site's data about functions. Every column has one entry per function, in address
    order. functions.json is what every page needs; calls.json is for the code views."""
    number = {a: i for i, a in enumerate(code.addresses)}
    files, file_column = numbered(code.file(a) for a in code.addresses)
    sources, source_column = numbered(code.source[code.unit[a]] for a in code.addresses if a in code.unit)
    source_of = dict(zip((a for a in code.addresses if a in code.unit), source_column))
    calls = [sorted(number[t] for t in code.calls[a]) for a in code.addresses]
    return {
        "functions.json": {
            "statuses": STATUSES,
            "groups": GROUPS,
            "files": list(files),
            "sources": list(sources),
            "address": deltas(code.addresses),
            # null for a function known only by its address: the site writes FUN_ and the address itself
            "name": [None if name == "FUN_%08x" % a else name for a in code.addresses for name in [code.names.get(a)]],
            "size": [code.size[a] for a in code.addresses],
            "status": [code.status[a] for a in code.addresses],
            "group": [GROUPS.index(code.group(a)) for a in code.addresses],
            "file": file_column,
            "source": [source_of.get(a, -1) for a in code.addresses],
        },
        "calls.json": {
            "height": [code.height[a] for a in code.addresses],
            "count": [len(targets) for targets in calls],
            "callee": [d for targets in calls for d in deltas(targets)],
        },
    }
