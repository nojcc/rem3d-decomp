#!/usr/bin/env python3
"""groups.py: which group each function of .text belongs to, the `group` column of config/us/functions.csv.

    python3 tools/groups.py --why 0x3b710c   how the two programs reach a function, and its group

tools/gen_functions.py calls classify() and writes the result. The inputs are orig/us/code.bin, the table's own
rows, config/us/libraries.json and config/us/groups.json, which holds the library ranges and every exception with
its reason. The groups and their evidence are described in docs/executable.md.

Two questions are answered separately and then combined:

- whose library a function is: ranges read from the image, then, where no range says, who refers to it;
- which of the two programs reaches it: a graph of branches, literals, data pointers and class registrations.
"""

import argparse
import bisect
import collections
import csv
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import arm_scan  # noqa: E402
import ownership  # noqa: E402
from project import BuildError, Project  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "us" / "groups.json"
LIBRARIES = ("sdk", "nex", "mobiclip", "runtime", "zlib")
PROGRAMS = {"engine": ("game", "demo"), "game": ("game",), "demo": ("demo",)}
DTI_SIZE = 0x24  # a class registration in .bss


def hexes(values):
    return [int(v, 16) for v in values]


def narrowest(ranges, address):
    """The smallest of the (start, end, ...) ranges that holds the address, or None."""
    held = [r for r in ranges if r[0] <= address < r[1]]
    return min(held, key=lambda r: r[1] - r[0]) if held else None


def inside(address, ranges):
    return narrowest(ranges, address) is not None


class Image:
    """The executable and the table's functions, in the form ownership.registrations() reads them."""

    def __init__(self, code, segments, rows, libraries):
        self.data = code
        self.segments = segments
        self.base, self.text_end = segments[".text"]
        self.end = self.base + len(code)
        self.words = struct.unpack_from("<%dI" % (len(code) // 4), code)
        self.rows = {r[0]: (r[1], r[2], r[4]) for r in rows}  # address -> size, code, kind
        self.row_starts = sorted(self.rows)
        self.functions = {a: {"size": s, "code": c} for a, (s, c, k) in sorted(self.rows.items()) if k == "func"}
        self.starts = list(self.functions)
        ranges = ((name, pair) for name, x in libraries.items() for pair in x.get("ranges", ()))
        self.ranges = [(*hexes(pair), name) for name, pair in ranges]
        self.project = self  # ownership.registrations() asks image.project.segments

    def word(self, address):
        return self.words[(address - self.base) // 4]

    def string(self, address):
        start = address - self.base
        return self.data[start : self.data.index(b"\0", start)].decode("ascii", "replace")

    def row(self, address):
        """The start of the table row that holds the address."""
        return self.row_starts[bisect.bisect_right(self.row_starts, address) - 1]

    def in_text(self, value):
        return self.base <= value < self.text_end

    def in_section(self, name, value):
        lo, hi = self.segments[name]
        return lo <= value < hi

    def in_data(self, value):
        return self.in_section(".rodata", value) or self.in_section(".data", value)


# ---- the code of one function -----------------------------------------------------------------------------


class Code:
    """What following a function's control flow finds."""

    def __init__(self):
        self.visited = set()
        self.literals = set()  # pool words read, and jump table entries
        self.out = []  # (from, to, is a call) of branches that leave the function
        self.adrs = []  # (register, address)


def walk(image, start, extra=()):
    """Follow the flow of the function at start, also from the addresses in extra that others branch to."""
    end = start + image.rows[start][0]
    found = Code()
    todo = [start, *extra]
    while todo:
        a = todo.pop()
        while a < end and a not in found.visited and a not in found.literals:
            w = image.word(a)
            found.visited.add(a)
            always = arm_scan.cond(w) == 0xE
            read = arm_scan.literal_read(w, a)
            if read:
                found.literals.update(read[0] + 4 * i for i in range(read[1]))
            adr = arm_scan.adr_target(w, a)
            if adr:
                found.adrs.append(adr)
            branch = arm_scan.branch_target(w, a)
            if arm_scan.table_jump(w):
                at = a + 8
                while at < end and start <= image.word(at) < end and not image.word(at) & 3:
                    found.literals.add(at)
                    todo.append(image.word(at))
                    at += 4
                if always:
                    break
            elif arm_scan.branch_slot_jump(w):
                at = a + 8
                while at < end and (image.word(at) >> 24) & 15 == 10:
                    todo.append(at)
                    at += 4
                if always:
                    todo.append(a + 4)
                    break
            elif branch:
                target, link = branch
                if start <= target < end and not (link and target == start):
                    todo.append(target)
                else:
                    found.out.append((a, target, link))
                if always and not link:
                    break
            elif arm_scan.writes_pc(w) and always and not returns_here(image, start, a):
                break
            a += 4
    return found


def returns_here(image, start, a):
    """Whether the write of pc at a is a call through a register."""
    if arm_scan.is_call_through_register(image.word(a)) or image.word(a - 4) == arm_scan.MOV_LR_PC:
        return True
    return any(image.word(x) & 0x0FFFF000 == 0x028FE000 for x in range(max(start, a - 24), a, 4))


def walk_all(image):
    """address -> Code of every function, with branches into the middle of a function followed too."""
    found = {f: walk(image, f) for f in image.functions}
    entries = collections.defaultdict(set)
    for code in found.values():
        for _, target, _ in code.out:
            if image.in_text(target) and image.row(target) != target:
                entries[image.row(target)].add(target)
    for f, more in entries.items():
        if f in found:
            found[f] = walk(image, f, sorted(more))
    return found


# ---- libraries --------------------------------------------------------------------------------------------


class Libraries:
    """Whose library each function is: an owner and whether it is only a guess."""

    def __init__(self, image, code, classes, initialisers, config):
        self.image = image
        self.initialisers = initialisers  # in the order of the runtime's table
        self.ranges = [(*hexes(r[:2]), r[2], r[3]) for r in config["ranges"]]
        self.c_ranges = [(*hexes(r[:2]), r[2], r[3]) for r in config["c_ranges"]]
        self.by_referrers = [hexes(r[:2]) for r in config["by_referrers"]]
        self.thunks = hexes(config["thunks"]["range"])
        self.templates = [hexes(r[:2]) for r in config["by_referrers"] if r[2] == "templates"]
        self.operators = hexes(config["replaced_operators"]["range"])
        functions = image.functions
        self.calls = {a: [t for _, t, _ in c.out if not a <= t < a + functions[a]["size"]] for a, c in code.items()}
        self.refs = {a: values_named(image, c) for a, c in code.items()}
        self.registered = collections.defaultdict(list)
        self.members = set()
        for r in classes:
            self.registered[r["initialiser"]].append(r)
            self.members.update((r["getter"], r["factory"]))
        self.loaders = collections.defaultdict(set)  # value -> functions that name it
        self.callers = collections.defaultdict(set)
        for a in functions:
            for t in self.calls[a]:
                self.callers[t].add(a)
            for v in self.refs[a]:
                self.loaders[v].add(a)
        self.find_vtables()
        self.owner, self.guess = {}, set()
        self.assumed = set()  # owners taken from libraries.json: they steer the rules but decide no group

    def find_vtables(self):
        """From an address that code loads to the next one; zero words are removed virtual functions."""
        image = self.image
        points = sorted(v for v in self.loaders if image.segments[".rodata"][0] <= v < image.end - 3 and not v & 3)
        self.vtables, self.in_vtables = {}, collections.defaultdict(set)
        for i, start in enumerate(points):
            end = points[i + 1] if i + 1 < len(points) else image.end - 3
            members = []
            for at in range(start, end, 4):
                w = image.word(at)
                if w in image.functions:
                    members.append(w)
                elif w:
                    break
            if members:
                self.vtables[start] = members
                for m in members:
                    self.in_vtables[m].add(start)

    def put(self, address, owner, guess=False):
        self.owner[address] = owner
        self.guess.discard(address)
        self.assumed.discard(address)
        if guess:
            self.guess.add(address)

    def referrers(self, a):
        found = set(self.callers[a]) | self.loaders.get(a, set())
        for v in self.in_vtables.get(a, ()):
            found |= self.loaders[v]
        return found - {a}

    def run(self):
        self.from_ranges()
        self.in_engine_ranges()
        undecided = [a for a in self.image.functions if a not in self.owner and inside(a, self.by_referrers)]
        self.from_referrers(undecided)
        self.from_neighbours(undecided)
        self.static_initialisers()
        self.from_initialisers(undecided)
        self.from_c_ranges()
        return self

    def from_c_ranges(self):
        """The assembly and C areas. Their ranges rest on callers and strings, not on the link order, so they take
        no part in the rules above."""
        for a in self.image.functions:
            held = narrowest(self.c_ranges, a)
            if held:
                self.put(a, held[2], held[3] == "guess")

    def from_ranges(self):
        """A range of groups.json, else libraries.json; initialisers and referrer ranges are decided later."""
        image = self.image
        for a in image.functions:
            held = narrowest(self.ranges, a)
            if held:
                self.put(a, held[2], held[3] == "guess")
            elif a not in self.initialisers and not inside(a, self.by_referrers):
                named = narrowest(image.ranges, a)
                if named:
                    self.put(a, named[2])
                    self.assumed.add(a)

    def in_engine_ranges(self):
        """A function of an engine range that only one library's code refers to is that library's: a library
        cannot name the engine's code. The C runtime is referred to by the others."""
        image = self.image
        engine = [r for r in image.ranges if r[2] == "engine"]
        candidates = [
            a
            for a in image.functions
            if self.owner.get(a) == "engine"
            and a not in self.members
            and not self.operators[0] <= a < self.operators[1]
            and inside(a, engine)
            and not inside(a, self.ranges)
        ]
        moved = True
        while moved:
            moved = False
            for a in candidates:
                owners = {self.owner.get(r) for r in self.referrers(a)}
                if self.owner[a] == "engine" and owners and owners <= set(LIBRARIES):
                    if len(owners - {"runtime"}) <= 1:
                        self.put(a, (owners - {"runtime"} or owners).pop())
                        moved = True

    def nearest_owners(self, a):
        """The owners of the nearest decided functions that refer to a, through undecided ones."""
        seen, todo, found = {a}, [a], set()
        while todo:
            for r in self.referrers(todo.pop()):
                if r in seen or r in self.initialisers:
                    continue
                seen.add(r)
                if r in self.owner:
                    found.add(self.owner[r])
                else:
                    todo.append(r)
        return found - {"unknown"}

    def from_referrers(self, undecided):
        found = {}
        for a in undecided:
            owners = self.nearest_owners(a)
            libraries = owners & set(LIBRARIES)
            named = libraries - {"runtime"}
            if len(named) == 1:
                found[a] = (named.pop(), False)
            elif libraries == {"runtime"}:
                found[a] = ("runtime", False)
            elif named:
                found[a] = ("unknown", True)
            elif owners:
                found[a] = (owners.pop() if len(owners) == 1 else "engine", False)
            elif self.thunks[0] <= a < self.thunks[1]:
                # nothing refers to it: a thunk or forwarder is its target's
                targets = {self.owner.get(t) for t in self.calls[a]} - {None, "runtime"}
                if len(targets) == 1:
                    found[a] = (targets.pop(), False)
        for a, (owner, guess) in found.items():
            self.put(a, owner, guess)

    def from_neighbours(self, undecided):
        """No referrer: a template between two functions of one library that calls nothing outside it may be that
        library's too, which is only a guess. The rest stay unknown."""
        functions = self.image.starts
        for a in undecided:
            if a in self.owner:
                continue
            near = []
            for step in (-1, 1):
                i = bisect.bisect_left(functions, a) + step
                while 0 <= i < len(functions) and self.owner.get(functions[i]) in (None, "unknown"):
                    i += step
                near.append(self.owner.get(functions[i]) if 0 <= i < len(functions) else None)
            called = {self.owner.get(t) for t in self.calls[a]} - {None, "runtime"}
            library = near[0]
            alike = near[1] == library and library in LIBRARIES and called <= {library}
            if alike and inside(a, self.templates):
                self.put(a, library, guess=True)
            else:
                self.put(a, "unknown", guess=True)

    def static_initialisers(self):
        """An initialiser that registers no class belongs to what it calls, or to what uses its data."""
        image = self.image
        data_users = collections.defaultdict(set)
        for a in image.functions:
            for v in self.refs[a]:
                if image.segments[".data"][0] <= v < image.segments[".bss"][1]:
                    data_users[v].add(a)

        def users(a):
            found = collections.Counter(
                self.owner[u]
                for v in self.refs[a]
                for u in data_users.get(v, ())
                if u != a and u not in self.initialisers and u in self.owner
            )
            found.pop("unknown", None)
            return found

        # runs of the init table (link input order) without any registration that hold a library's data
        runs, run = {}, []
        for a in [*self.initialisers, None]:
            if a is not None and a not in self.registered:
                run.append(a)
                continue
            total = collections.Counter()
            for x in run:
                used = users(x)
                if used and set(used) <= set(LIBRARIES):
                    total.update(used)
            if len(run) >= 4 and total:
                runs.update(dict.fromkeys(run, total.most_common(1)[0][0]))
            run = []

        capcom = {"engine", "game", "demo"}
        low, high = self.operators
        for a in self.initialisers:
            if a in self.registered:
                self.put(a, "engine")  # a registered class's: Capcom's
                continue
            called = collections.Counter(
                self.owner[t]
                for t in self.calls[a]
                if t in image.functions
                and not low <= t < high
                and self.owner.get(t) not in (None, "runtime", "unknown")
            )
            used, of_run = users(a), runs.get(a)
            used_libraries = collections.Counter({k: v for k, v in used.items() if k in LIBRARIES})
            if capcom & set(called):
                self.put(a, "engine")
            elif of_run and set(called) == {of_run}:
                self.put(a, of_run, guess=not used.get(of_run))
            elif used_libraries and (of_run or not capcom & set(used)):
                named = collections.Counter({k: v for k, v in used_libraries.items() if k != "runtime"})
                self.put(a, (named or used).most_common(1)[0][0])
            elif capcom & set(used):
                self.put(a, "engine")
            elif of_run:
                self.put(a, called.most_common(1)[0][0] if called else of_run, guess=True)
            else:
                self.put(a, "unknown", guess=True)

    def from_initialisers(self, undecided):
        """What only an initialiser refers to (a destructor it registers), and what its vtable then holds."""
        moved = True
        while moved:
            moved = False
            for a in undecided:
                if self.owner[a] != "unknown":
                    continue
                named = {self.owner[r] for r in self.referrers(a) if r in self.owner and r not in self.guess}
                slots = {
                    self.owner[u]
                    for v in self.refs[a]
                    if v in self.vtables
                    for u in self.loaders[v] | set(self.vtables[v])
                    if u != a and u in self.owner
                }
                for owners in (named - {"unknown", "runtime"}, slots - {"unknown", "runtime"}):
                    if len(owners) == 1 and owners <= set(LIBRARIES):
                        self.put(a, owners.pop())
                        moved = True
                        break


def values_named(image, code):
    """The words a function's loads read from the pools, and the addresses it computes from pc."""
    found = [image.word(a) for a in code.literals if image.base <= a < image.end - 3]
    return found + [value for _, value in code.adrs]


# ---- reachability -----------------------------------------------------------------------------------------


def search(edges, roots, removed=None):
    """Breadth first: node -> the node it was first reached from (None for a root)."""
    removed = removed or {}
    parent = dict.fromkeys(roots)
    queue = collections.deque(parent)
    while queue:
        x = queue.popleft()
        for y in edges.get(x, ()):
            if y not in parent and y not in removed.get(x, ()):
                parent[y] = x
                queue.append(y)
    return parent


def label(node):
    if isinstance(node, int):
        return "%06x" % node
    return "%s:%06x" % ({"d": "data", "r": "registration"}[node[0]], node[1])


class Graph:
    """Nodes are functions (their address), data objects ("d", address) and registrations ("r", address)."""

    def __init__(self, image, code, classes, config):
        self.image = image
        self.config = config
        self.objects = sorted(r["object"] for r in classes)
        self.edges = collections.defaultdict(dict)  # node -> {node: kind}
        named = []  # (function, value)
        for f, c in code.items():
            for _, target, link in c.out:
                if image.in_text(target):
                    self.edges[f].setdefault(image.row(target), "call" if link else "branch")
            self.fall_through(f, c)
            named += [(f, v) for v in values_named(image, c)]
        numbers = [hexes((r["function"], r["from"], r["to"])) for r in config["numbers"]]
        named = [(f, v) for f, v in named if not any(f == g and lo <= v < hi for g, lo, hi in numbers)]
        self.find_objects(classes, named)
        for f, v in named:
            node = self.node_of(v)
            if node is not None and node != f:
                self.edges[f].setdefault(node, "reference")
        for at, v in self.pointers:
            source, node = ("d", self.object_of(at)), self.node_of(v)
            if node is not None and node != source:
                self.edges[source].setdefault(node, "data pointer")
        for r in classes:
            if r["vtable"]:
                self.edges[("r", r["object"])].setdefault(self.node_of(r["vtable"]), "vtable")
        for cut in config["cuts"]:
            source, value = hexes([cut["from"], cut["to"]])
            self.edges[source].pop(self.node_of(value), None)

    def fall_through(self, f, c):
        """The linker turns a tail branch to the next word into a nop, so control runs on into the next piece."""
        image = self.image
        body = c.visited - c.literals
        if not body:
            return
        last = max(body)
        w = image.word(last)
        branch = arm_scan.branch_target(w, last)
        always = arm_scan.cond(w) == 0xE
        ends = always and ((branch is not None and not branch[1]) or arm_scan.writes_pc(w))
        calls = always and branch is not None and branch[1]  # a call in last place does not return
        size, length, _ = image.rows[f]
        if ends or calls or last + 4 >= image.text_end or not (last + 4 >= f + length or w == arm_scan.NOP):
            return
        target = f + size
        while target < image.text_end and image.rows[target][2] == "pad":
            target += image.rows[target][0]
        if target in image.functions:
            self.edges[f].setdefault(target, "fall-through")

    def find_objects(self, classes, named):
        """A data object runs from an address that code or data names to the next one."""
        image = self.image
        tables = [hexes(r[:2]) for r in self.config["numeric_tables"]]
        registrations = set(self.objects)
        numbers = numeric_words(image, set(image.functions) | registrations)
        cuts = {v for _, v in named if image.in_data(v)}
        cuts.update(r["vtable"] for r in classes if r["vtable"])
        self.pointers = []  # (data address, value)
        for name in (".rodata", ".data"):
            lo, hi = image.segments[name]
            cuts.add(lo)
            for at in range(lo, hi - 3, 4):
                v = image.word(at)
                if at in numbers or inside(at, tables):
                    continue
                if image.in_data(v):
                    if v & 3 and image.data[v - image.base - 1]:
                        continue  # unaligned, and no string starts there
                    cuts.add(v)
                    self.pointers.append((at, v))
                elif v in registrations or (v in image.functions and v != image.base):
                    self.pointers.append((at, v))
        self.cuts = sorted(cuts)

    def object_of(self, value):
        return self.cuts[bisect.bisect_right(self.cuts, value) - 1]

    def node_of(self, value):
        """The node a value points at; other .bss and the middle of functions are none."""
        image = self.image
        if value in image.functions and value != image.base:
            return value
        if image.in_data(value):
            return ("d", self.object_of(value))
        if image.in_section(".bss", value):
            i = bisect.bisect_right(self.objects, value) - 1
            if i >= 0 and value < self.objects[i] + DTI_SIZE:
                return ("r", self.objects[i])
        return None


def direct(edges):
    """node -> the nodes its own code branches to, calls and tail calls, without what it only refers to."""
    return {x: [y for y, kind in e.items() if kind in ("call", "branch", "fall-through")] for x, e in edges.items()}


def numeric_words(image, exact):
    """Data words that sit in a table of numbers (character sets, codec tables) and so are no pointers.

    A word is one when, of the 65 words around it, at most one is exactly a function or a registration and at
    least 60% are neither zero, nor an address of the initialised data, nor four ASCII characters.
    """
    found = set()
    for name in (".rodata", ".data"):
        lo, hi = image.segments[name]
        words = [image.word(a) for a in range(lo, hi - 3, 4)]
        pointers, others = [0], [0]
        for v in words:
            text = all(b == 0 or 32 <= b < 127 for b in v.to_bytes(4, "little"))
            pointers.append(pointers[-1] + (v in exact))
            others.append(others[-1] + (v != 0 and v not in exact and not image.in_data(v) and not text))
        for i in range(len(words)):
            a, b = max(0, i - 32), min(len(words), i + 33)
            if pointers[b] - pointers[a] <= 1 and others[b] - others[a] >= 0.6 * (b - a):
                found.add(lo + 4 * i)
    return found


def initialiser_programs(initialisers, classes, listed):
    """initialiser -> game, demo or engine (both run it): by the classes it registers, else as listed."""
    tags = collections.defaultdict(set)
    for r in classes:
        if r["tag"] in (1, 2):
            tags[r["initialiser"]].add({1: "game", 2: "demo"}[r["tag"]])
    out = {}
    for a in initialisers:
        owners = tags.get(a, set())
        out[a] = listed.get(a) or (next(iter(owners)) if len(owners) == 1 else "engine")
    return out


class Programs:
    """What each program reaches.

    A lookup by name or id returns a class whose tag is 0 or the running program's, so the game can make every
    class tagged 1 or 0 and the demo every class tagged 2 or 0 without a reference to it. game0 and demo0 follow
    references only (there an initialiser does not reach the engine classes it registers); game and demo add the
    lookup.
    """

    def __init__(self, graph, classes, initialisers, config):
        image = graph.image
        app = int(config["demo_app"]["registration"], 16)
        listed = {int(r["address"], 16): r["program"] for r in config["initialisers"]}
        programs = initialiser_programs(initialisers, classes, listed)
        self.demo_inits = {a for a, p in programs.items() if p == "demo"}
        roots = {p: [a for a, of in programs.items() if p in PROGRAMS[of]] for p in ("game", "demo")}
        roots["game"].insert(0, image.base)
        roots["demo"].append(("r", app))
        engine = set()
        for r in classes:
            if r["tag"] == 0:
                engine.update((("r", r["object"]), graph.node_of(r["vtable"])))
        removed = dict.fromkeys(initialisers, engine)

        def lookup(tag):
            return [("r", r["object"]) for r in classes if r["tag"] in (0, tag) and r["object"] != app]

        self.game0 = search(graph.edges, roots["game"], removed)
        self.demo0 = search(graph.edges, roots["demo"], removed)
        # the references' own paths are the ones worth printing
        self.game = {**search(graph.edges, roots["game"] + lookup(1)), **self.game0}
        self.demo = {**search(graph.edges, roots["demo"] + lookup(2)), **self.demo0}
        self.startup = startup(graph, classes, self.demo_inits)

    def verdict(self, f):
        """demo_init, startup, demo, uncertain or main."""
        if f in self.demo_inits:
            return "demo_init"
        if f in self.game0:
            return "main"
        if f in self.game:
            return "uncertain" if f in self.demo0 else "main"
        if f in self.startup:
            return "startup"
        return "demo" if f in self.demo else "uncertain"


def startup(graph, classes, demo_inits):
    """What the game runs of the demo's code besides its initialisers, as far as direct branches show.

    The constructor of sResource calls the factory of every class under cResource with no test of the tag, then its
    getExt (vtable slot 7) and releases it (destructor, slot 1). The demo's initialisers construct static objects.
    """
    image = graph.image
    by_object = {r["object"]: r for r in classes}

    def is_resource(r):
        while r:
            if r["name"] == "cResource":
                return True
            r = by_object.get(r["parent"]) if r["parent"] != r["object"] else None
        return False

    holders = collections.defaultdict(list)
    for at, v in graph.pointers:
        holders[v].append(at)
    roots = list(demo_inits)
    for r in classes:
        if r["tag"] != 2 or not is_resource(r):
            continue
        if r["factory"]:
            roots.append(r["factory"])
        for at in holders.get(r["getter"], []):  # getDTI is slot 5
            for slot in (1, 7):
                target = image.word(at + 4 * (slot - 5))
                if target in image.functions:
                    roots.append(target)
    return search(direct(graph.edges), sorted(roots))


# ---- the two together -------------------------------------------------------------------------------------


def combine(owner, guess, verdict):
    """A library's function is that library's unless that is a guess; then the programs decide, and a guess that
    the demo does not claim stays uncertain."""
    library = owner in LIBRARIES or owner == "unknown"
    if library and not guess and owner != "unknown":
        return owner
    if verdict in ("demo", "demo_init", "startup"):
        return verdict
    return "uncertain" if library else verdict


class Analysis:
    def __init__(self, code, segments, rows, libraries, config):
        image = Image(code, segments, rows, libraries)
        walked = walk_all(image)
        classes = ownership.registrations(image)
        lo, hi = ownership.INIT_TABLE
        initialisers = [(a + image.word(a)) & 0xFFFFFFFF for a in range(lo, hi, 4)]
        self.image = image
        self.libraries = Libraries(image, walked, classes, dict.fromkeys(initialisers), config["libraries"]).run()
        self.graph = Graph(image, walked, classes, config["programs"])
        self.programs = Programs(self.graph, classes, initialisers, config["programs"])
        self.doubtful = {int(r["address"], 16) for r in config["doubtful"]}

    def group(self, f):
        owners = self.libraries
        owner = None if f in owners.assumed else owners.owner.get(f)
        group = combine(owner, f in owners.guess, self.programs.verdict(f))
        return "uncertain" if group == "main" and f in self.doubtful else group


def load_config(path=CONFIG):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def classify(code, segments, rows, libraries, config):
    """address -> group for every function among the table rows (address, size, code, thumb, kind)."""
    analysis = Analysis(code, segments, rows, libraries, config)
    return {f: analysis.group(f) for f in analysis.image.functions}


def analyze(project):
    """The analysis of the user's code.bin and the project's function table."""
    code = project.original()
    with project.table_path.open(newline="") as table:
        rows = [
            (int(r["address"], 16), int(r["size"]), int(r["code"]), int(r["thumb"]), r["kind"])
            for r in csv.DictReader(table)
        ]
    return Analysis(code, project.segments, rows, project.config["libraries"], load_config())


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--why", type=lambda a: int(a, 16), required=True, metavar="ADDRESS")
    args = parser.parse_args(argv)
    try:
        analysis = analyze(Project(ROOT))
    except BuildError as e:
        sys.exit("error: %s" % e)
    f = args.why
    if f not in analysis.image.functions:
        sys.exit("%08x is no function" % f)
    owners = analysis.libraries
    print("group %s; owner %s%s" % (analysis.group(f), owners.owner.get(f), " (guess)" if f in owners.guess else ""))
    for name in ("game", "demo", "startup"):
        parent = getattr(analysis.programs, name)
        path, node = [], f
        while node is not None and node in parent:
            path.append(label(node))
            node = parent[node]
        print("%-8s %s" % (name, " <- ".join(path) or "not reached"))


if __name__ == "__main__":
    main()
