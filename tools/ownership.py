#!/usr/bin/env python3
"""ownership.py: test which code belongs to what, from code.bin itself (docs/executable.md).

    python3 tools/ownership.py               the evidence; exit 1 if the ranges contradict it
    python3 tools/ownership.py --functions   every function and its library, as CSV

The libraries' ranges are in config/us/libraries.json. This reads the class registrations of the static
initialisers and tests the ranges against them and against the call graph, then measures the link order.
"""

import argparse
import bisect
import difflib
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from project import BuildError, Project  # noqa: E402

INIT_TABLE = (0x8101C8, 0x8111AC)  # self-relative offsets of the static initialisers, in link order
REGISTER = 0x478E34  # the constructor of a class registration: this, name, parent, size, four stack words
PROGRAMS = {1: "game", 2: "demo", 0: "engine"}  # the last stack word


class Image:
    def __init__(self, project):
        self.project = project
        self.data = project.original()
        self.base = project.base
        self.functions = {a: f for a, f in sorted(project.functions().items())}
        self.starts = list(self.functions)
        self.ranges = sorted(
            (int(lo, 16), int(hi, 16), name)
            for name, lib in project.config["libraries"].items()
            for lo, hi in lib.get("ranges", [])
        )

    def word(self, address):
        return struct.unpack_from("<I", self.data, address - self.base)[0]

    def string(self, address):
        start = address - self.base
        return self.data[start : self.data.index(b"\0", start)].decode("ascii", "replace")

    def library(self, address):
        i = bisect.bisect_right(self.ranges, (address, float("inf"), "")) - 1
        return self.ranges[i][2] if i >= 0 and address < self.ranges[i][1] else None

    def branches(self, function):
        """(destination, is a call) of the function's branches that leave it."""
        for a in range(function, function + self.functions[function]["code"], 4):
            w = self.word(a)
            if (w >> 25) & 7 == 5 and w >> 28 != 15:
                offset = (w & 0xFFFFFF) - ((w & 0x800000) << 1)
                target = a + 8 + 4 * offset
                if not function <= target < function + self.functions[function]["size"]:
                    yield target, bool(w & 0x01000000)


def rotated(word):
    value, by = word & 0xFF, 2 * ((word >> 8) & 15)
    return ((value >> by) | (value << (32 - by))) & 0xFFFFFFFF


def shifted(word, value):
    """The last operand of a data processing instruction: the register's value, shifted by the constant in the word."""
    kind, by = (word >> 5) & 3, (word >> 7) & 31
    if kind == 0:
        return (value << by) & 0xFFFFFFFF
    if kind == 1:
        return value >> (by or 32)
    if kind == 2:
        return ((value - ((value & 0x80000000) << 1)) >> (by or 32)) & 0xFFFFFFFF
    return ((value >> by) | (value << (32 - by))) & 0xFFFFFFFF if by else None  # by 0 it takes in the carry


def registrations(image):
    """The classes the initialisers register, read by following constants through each initialiser in order."""
    text_end = image.project.segments[".text"][1]
    out = []
    for index, slot in enumerate(range(*INIT_TABLE, 4)):
        start = (slot + image.word(slot)) & 0xFFFFFFFF
        reg, stack, last = {}, {}, None
        for a in range(start, start + image.functions[start]["code"], 4):
            w = image.word(a)
            rd, rn = (w >> 12) & 15, (w >> 16) & 15
            if w >> 28 != 14:
                continue
            if w & 0x0F7F0000 == 0x051F0000:  # ldr rd, [pc, #n]
                offset = w & 0xFFF if w & 0x00800000 else -(w & 0xFFF)
                reg[rd] = image.word(a + 8 + offset)
            elif w & 0x0FEF0000 == 0x03A00000:  # mov rd, #n
                reg[rd] = rotated(w)
            elif w & 0x0FEF0FF0 == 0x01A00000:  # mov rd, rm
                reg[rd] = reg.get(w & 15)
            elif w & 0x0FE00000 in (0x02800000, 0x02400000):  # add or sub rd, rn, #n
                value = a + 8 if rn == 15 else reg.get(rn)
                step = rotated(w) if w & 0x00800000 else -rotated(w)
                reg[rd] = None if value is None else (value + step) & 0xFFFFFFFF
            elif w & 0x0FE00010 in (0x00800000, 0x00400000):  # add or sub rd, rn, rm, shifted by a constant
                value, step = reg.get(rn), reg.get(w & 15)
                step = None if step is None else shifted(w, step)
                if value is None or step is None:
                    reg[rd] = None
                else:
                    reg[rd] = (value + (step if w & 0x00800000 else -step)) & 0xFFFFFFFF
            elif w & 0x0FFF0000 == 0x058D0000:  # str rd, [sp, #n]
                stack[w & 0xFFF] = reg.get(rd)
            elif w & 0x0FFF0FF0 in (0x01CD00F0, 0x01CD08F0):  # strd rd, rd+1, [sp, #n]
                offset = (w & 15) | ((w >> 4) & 0xF0)
                stack[offset], stack[offset + 4] = reg.get(rd), reg.get(rd + 1)
            elif w & 0x0FFF0000 == 0x088D0000:  # stm sp, {...}
                for n, r in enumerate(r for r in range(16) if w >> r & 1):
                    stack[4 * n] = reg.get(r)
            elif w & 0x0FF00FFF == 0x05800000:  # str rd, [rn]: the registration's own vtable
                if last and reg.get(rn) == last["object"] and last["vtable"] is None:
                    last["vtable"] = reg.get(rd)
            elif w & 0x0F000000 == 0x0B000000:
                offset = (w & 0xFFFFFF) - ((w & 0x800000) << 1)
                this = reg.get(0)
                if a + 8 + 4 * offset == REGISTER:
                    last = {"object": this, "name": image.string(reg[1]), "parent": reg.get(2), "size": reg.get(3),
                            "tag": stack.get(12), "vtable": None, "unit": index, "initialiser": start}  # fmt: skip
                    out.append(last)
                for r in (1, 2, 3, 12, 14):
                    reg.pop(r, None)
                reg[0] = this
    # A class's getDTI is `ldr r0, [pc]; bx lr; .word registration`; its factory is slot 2 of the DTI's vtable.
    getters = {}
    for a, f in image.functions.items():
        if f["size"] == 12 and image.word(a) == 0xE59F0000 and image.word(a + 4) == 0xE12FFF1E:
            getters[image.word(a + 8)] = a
    for r in out:
        r["getter"] = getters.get(r["object"])
        factory = image.word(r["vtable"] + 8) if r["vtable"] else 0
        r["factory"] = factory if factory < text_end and factory in image.functions else None
    return out


def check_programs(image, classes):
    """A class tagged for one program has its members in that program's ranges, and nobody else's."""
    bad, seen = [], Counter()
    for r in classes:
        program = PROGRAMS.get(r["tag"])
        for member in (r["getter"], r["factory"]):
            if member is None:
                continue
            library = image.library(member)
            inside = library if library in ("game", "demo") else "engine"
            seen[program] += 1
            if inside != program:
                bad.append("%s (tag %s) has a member at %08x, in %s" % (r["name"], r["tag"], member, library))
    print("classes registered: %d; by tag: %s" % (len(classes), dict(Counter(r["tag"] for r in classes))))
    print("getDTI and factory functions on the side their tag says: %s, wrong: %d" % (dict(seen), len(bad)))
    return bad


def check_calls(image):
    """The two programs are closed: neither branches into the other."""
    bad, count = [], Counter()
    for a in image.functions:
        here = image.library(a)
        if here not in ("game", "demo"):
            continue
        for target, _ in image.branches(a):
            there = image.library(target)
            count[here] += 1
            if there in ("game", "demo") and there != here:
                bad.append("%08x (%s) branches to %08x (%s)" % (a, here, target, there))
    print("branches out of game and demo functions: %s; into the other program: %d" % (dict(count), len(bad)))
    return bad


def check_twins(image, classes):
    """The two programs share much source: their ranges hold the same function sizes in the same order."""
    print("\ndemo ranges against game ranges, by function size (runs of 3 or more):")
    ranges = {p: [(lo, hi) for lo, hi, name in image.ranges if name == p] for p in ("demo", "game")}
    for demo, game in zip(ranges["demo"], ranges["game"]):
        a, b = ([f for f in image.functions if lo <= f < hi] for lo, hi in (demo, game))
        sizes = [[image.functions[f]["size"] for f in side] for side in (a, b)]
        runs = [r for r in difflib.SequenceMatcher(None, *sizes, autojunk=False).get_matching_blocks() if r.size >= 3]
        first, last = runs[0], runs[-1]
        print(
            "  %06x against %06x: %4d of %4d demo functions paired; first pair %06x = %06x, last %06x = %06x"
            % (
                demo[0],
                game[0],
                sum(r.size for r in runs),
                len(a),
                a[first.a],
                b[first.b],
                a[last.a + last.size - 1],
                b[last.b + last.size - 1],
            )  # fmt: skip
        )
    both = {}
    for r in classes:
        if r["tag"] in (1, 2) and r["getter"]:
            both.setdefault(r["name"], {})[r["tag"]] = r["getter"]
    pairs = sorted((v[1], v[2]) for v in both.values() if len(v) == 2)
    rising = longest_rising([demo for _, demo in pairs])
    print("  classes of both programs: %d; their getDTI in the same order in both: %d" % (len(pairs), rising))


def longest_rising(keys):
    tails = []
    for k in keys:
        i = bisect.bisect_right(tails, k)
        tails[i : i + 1] = [k]
    return len(tails)


def report_order(label, items, hypotheses, show=0):
    """items: (address, name). Each hypothesis maps a name to a sort key."""
    items = sorted(items)
    print("\n%s: %d names" % (label, len(items)))
    for title, key in hypotheses:
        keys = [key(name) for _, name in items]
        rising = sum(x <= y for x, y in zip(keys, keys[1:]))
        print(
            "  %-34s neighbours in order %5.1f%%, longest ordered chain %5.1f%%"
            % (title, 100 * rising / (len(keys) - 1), 100 * longest_rising(keys) / len(keys))
        )
    key = hypotheses[0][1]
    for (a, x), (_, y) in zip(items, items[1:]) if show else []:
        if key(x) > key(y) and show:
            show -= 1
            print("    out of order at %08x: %s, then %s" % (a, x, y))


def check_order(image, classes):
    """The names that are known whole: const members of the engine's classes outside any unnamed namespace."""
    lengths = lambda name: [(len(part), part) for part in name.split("::")]  # noqa: E731
    mangled = lambda name: "".join("%d%s" % p for p in lengths(name))  # noqa: E731
    order = {r["name"]: r["unit"] for r in classes}
    for member, title, tail in (
        ("getter", "getDTI", "6getDTIEv"),
        ("factory", "DTI factories", "5MyDTI11newInstanceEv"),
    ):
        items = {r[member]: r["name"] for r in classes if r["tag"] == 0 and r[member] and "<" not in r["name"]}
        report_order(
            title,
            items.items(),
            [
                ("section name (mangled, ASCII)", lambda n, tail=tail: mangled(n) + tail),
                ("name length as a number, then name", lengths),
                ("class name alone", str),
                ("order of the initialisers", order.get),
            ],
            show=8,
        )
    # An initialiser that registers one outer name is taken to be that file's.
    units = {}
    for r in classes:
        units.setdefault(r["initialiser"], set()).add(r["name"].split("::")[0].split("<")[0])
    items = [(a, next(iter(names))) for a, names in units.items() if len(names) == 1]
    report_order(
        "static initialisers",
        items,
        [
            ("file stem length, then stem", lambda s: (len(s), s)),
            ("section name, ASCII", lambda s: "%d_%s" % (len(s) + 4, s)),
            ("stem alone", str),
        ],
    )


def functions_csv(image, classes):
    """Every function: its range's library; an initialiser's by the classes it registers; else unknown."""
    tags = {}
    for r in classes:
        tags.setdefault(r["initialiser"], set()).add(PROGRAMS.get(r["tag"]))
    initialisers = {(s + image.word(s)) & 0xFFFFFFFF for s in range(*INIT_TABLE, 4)}
    print("address,size,library,basis")
    for a, f in image.functions.items():
        library, basis = image.library(a), "range"
        if library is None and a in initialisers:
            called = {image.library(t) for t, _ in image.branches(a)} & {"game", "demo"}
            owners = tags.get(a) or (called if len(called) == 1 else set())
            library = next(iter(owners)) if len(owners) == 1 else None
            basis = "initialiser"
        print("%08x,%d,%s,%s" % (a, f["size"], library or "unknown", basis if library else ""))


def check_ranges(image):
    bad, end = [], 0
    edges = set(image.starts) | {INIT_TABLE[0], image.project.segments[".text"][1]}
    for lo, hi, name in image.ranges:
        if lo < end:
            bad.append("%s %08x overlaps the range before it" % (name, lo))
        if lo not in edges or hi not in edges:
            bad.append("%s %08x-%08x does not start and end between functions" % (name, lo, hi))
        end = hi
    total = Counter()
    for a, f in image.functions.items():
        total[image.library(a) or "(no range)"] += f["code"]
    print("code bytes by range: %s\n" % ", ".join("%s %d" % kv for kv in total.most_common()))
    return bad


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--functions", action="store_true", help="list every function and its library")
    ap.add_argument("--root", default=Path(__file__).resolve().parent.parent)
    args = ap.parse_args(argv)
    image = Image(Project(args.root))
    classes = registrations(image)
    if args.functions:
        functions_csv(image, classes)
        return 0
    bad = check_ranges(image) + check_programs(image, classes) + check_calls(image)
    check_twins(image, classes)
    check_order(image, classes)
    for line in bad[:40]:
        print("wrong: %s" % line)
    return 1 if bad else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
