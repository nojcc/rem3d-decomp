"""duplicate_layouts.py: one description of each object, not two types with the same fields.

Works out the layout of every class, struct and union (type_layout.py), opens member structs and arrays, and reports
each type whose fields have the same offsets and sizes as another's. Names do not count; neither do signedness or
what a pointer points to. Not reported: a registered class (MT_CLASS), whose registration makes it a class of the
game in its own right (the unregistered type that looks like it is reported); types of one field or none; a type and
what it derives from or holds; and the game's and the demo's class against each other. A type the layout cannot be
worked out for is a finding too.

What it cannot see: a partial copy (some of another type's fields, or a filler and a few fields), a stand-in that
declares methods and no fields, a copy that splits or joins a field differently, and types that differ only in a
base's or a member's padding.
"""

import collections
import re
import sys

import cxx
import type_layout

PROGRAMS = ("mercs", "app")


def shape(f):
    """What a field looks like, its name aside."""
    kind = f["type"]
    if kind.endswith(("*", "&")):
        kind = "ptr"
    elif kind in ("s32", "u32"):
        kind = "i32"
    elif kind in ("s16", "u16"):
        kind = "i16"
    elif kind in ("s8", "u8", "char", "bool"):
        kind = "i8"
    return (kind, f["size"], f["bits"])


def flat(layouts, fields, depth=0):
    """The fields with member structs and arrays opened, so that a struct matches the same members written out."""
    out = []
    for f in fields:
        m = re.match(r"([^\[]*)((?:\[\d+\])*)$", f["type"])
        base, dims = (m.group(1), [int(x) for x in re.findall(r"\d+", m.group(2))]) if m else (f["type"], [])
        count = 1
        for d in dims:
            count *= d
        inner = layouts.get(base)
        opened = inner["fields"] if inner is not None else []
        if depth >= 6 or not 0 < count <= 64 or not (opened or count > 1):
            out.append(f)
            continue
        each = f["size"] // count
        sub = opened or [{"off": 0, "size": each, "type": base, "bits": None}]
        for k in range(count):
            for g in flat(layouts, sub, depth + 1):
                out.append({**g, "off": f["off"] + k * each + g["off"]})
    return out


def holds(layouts, name):
    """The type's name and those of everything it derives from or holds."""
    seen, stack = set(), [name]
    while stack:
        n = stack.pop()
        if n in seen or n not in layouts:
            seen.add(n)
            continue
        seen.add(n)
        stack += layouts[n].get("bases", [])
        stack += [re.sub(r"\[.*", "", f["type"]) for f in layouts[n]["fields"] if f["type"] != "vptr"]
    return seen


def program(t):
    first = t.full.split("::")[0]
    return first if first in PROGRAMS else None


def find_in(files):
    index = type_layout.index(files)
    results = type_layout.computed(index)
    layouts = {t.full: layout for t, layout in results if layout is not None}
    found = []
    for error in index.errors:
        m = re.match(r"(\S+) \((.*):(\d+)\): (.*)", error)
        name, path, line, why = m.groups()
        if name.split("::")[-1] == "MyDTI":  # declared by MT_CLASS
            continue
        found.append(cxx.Finding(path, int(line), name, "unknown-layout", why))
    groups = collections.defaultdict(list)
    for t, layout in results:
        if layout is None or t.kind == "enum" or t.name == "MyDTI" or t.path.split("/")[1] == "demo":
            continue
        fields = flat(layouts, [f for f in layout["fields"] if f["type"] != "vptr"])
        if len(fields) > 1:
            groups[layout["size"], tuple((f["off"], *shape(f)) for f in fields)].append(t)
    for (size, fields), group in groups.items():
        if len(group) < 2:
            continue
        inside = {t.full: holds(layouts, t.full) for t in group}
        for t in group:
            if t.registered:
                continue
            twins = [
                u
                for u in group
                if u is not t
                and u.full not in inside[t.full]
                and t.full not in inside[u.full]
                and not (program(t) and program(u) and program(t) != program(u))
            ]
            if twins:
                names = ", ".join(sorted(u.full for u in twins)[:4]) + (", ..." if len(twins) > 4 else "")
                text = "size 0x%x, %d fields, laid out like %s" % (size, len(fields), names)
                found.append(cxx.Finding(t.path, t.line, t.full, "layout", text))
    return sorted(found)


def find(root):
    return find_in(cxx.read(root))


ADVICE = "Describe the object once and use that type; see docs/style.md."

if __name__ == "__main__":
    sys.exit(cxx.main("layouts", find, ADVICE))
