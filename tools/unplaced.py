"""unplaced.py: what the build could not hold against the original, for tools/checks/absent_functions.py.

A function without an address is linked past the image and never compared, so it can be one the original does not
have. compile.py lists in build/us/unplaced.json each such function, or vtable slot, that no other evidence covers.
What counts as evidence is here; which of the listed cases are accepted is in config/us/exceptions.json.
"""

import json
import re
import struct

from armlink import R_ARM_CALL, R_ARM_JUMP24, R_ARM_PC24

BRANCHES = (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24)
# What the compiler makes for a class with a virtual destructor, and what the registration macro defines.
GENERATED = re.compile(r"D[012]Ev$|^_ZNK.*(6getDTIEv|5MyDTI11newInstanceEv)$")
PURE = "__cxa_pure_virtual"


def generated(name):
    return bool(GENERATED.search(name))


def find(layout, original):
    """A list of findings: dictionaries with kind, name (mangled), unit, table, offset, original and context."""
    out = []
    base = layout.project.base
    pure = layout.names.lookup(PURE)
    uses = {}  # code section -> [(table, located, value of the original's slot)]
    shared = {}  # (offset, function of the original) -> {our name: (table, unit, address)}

    def add(kind, name, unit, table="", offset=None, value=None, context=False):
        out.append(dict(kind=kind, name=name, unit=unit, table=table, offset=offset, original=value, context=context))

    for table in layout.tables:
        section, start = table["section"], table["start"]
        unit = section.obj.unit.name
        for offset, (name, target, address) in sorted(table["slots"].items()):
            value = None
            if start is not None:
                (value,) = struct.unpack_from("<I", original, start - base + offset)
            if target is not None:
                uses.setdefault(target, []).append((section.label, offset - 8, value))
            if name == PURE:
                continue
            if value and value == pure:
                add("pure-slot", name, unit, section.label, offset - 8, value, bool(target and target.context))
            elif value:
                shared.setdefault((offset - 8, value), {}).setdefault(name, (section.label, unit, address))

    held = {target for target, slots in uses.items() if any(value is not None for _, _, value in slots)}
    for table in layout.tables:
        if table["counted"]:
            continue
        section = table["section"]
        for offset, (name, target, _) in sorted(table["slots"].items()):
            body = target is not None and target.address is None and target not in held and not generated(name)
            kind = "unchecked-slot-body" if body else "unchecked-slot"
            add(kind, name, section.obj.unit.name, section.label, offset - 8)

    # One function of the original in the same slot of several tables, which we give several names: a class that has
    # the function there under its own name declares an override that the original does not have.
    for (offset, value), names in sorted(shared.items()):
        if len(names) < 2 or all(map(generated, names)):
            continue
        for name, (table, unit, address) in sorted(names.items()):
            if address is None or address != value & ~1:
                add("shared-slot", name, unit, table, offset, value)

    called = set()  # one-instruction functions that compared code calls: the call there is the instruction
    for section in layout.placed_functions():
        for _, typ, k in section.obj.relocations.get(section.index, []):
            target = layout.target(section.obj, section.obj.symbols[k]) if typ in BRANCHES else None
            if target is not None and target.address is None and target.leaf is not None:
                called.add(target)

    libraries = layout.project.config["libraries"]
    for section in layout.sections:
        if section.kind != "code" or section.address is not None:
            continue
        name, unit = section.label, section.obj.unit.name
        slots = uses.get(section, [])
        values = [(t, o, v) for t, o, v in slots if v is not None]
        if any(v == pure for _, _, v in values):
            continue  # reported above
        filled = [(t, o, v) for t, o, v in values if v]
        if generated(name) and (slots or layout._other_destructor_placed(section)):
            continue
        if filled:
            if not section.context:
                add("unplaced-slot", name, unit, *filled[0])
            continue
        if section in called or name in libraries[section.obj.unit.library].get("unused", ()):
            continue
        if section.context and not section.comdat:
            table, offset, value = (values or slots or [("", None, None)])[0]
            add("nonmatching-address", name, unit, table, offset, value, True)
        elif values:
            add("removed-slot", name, unit, *values[0], context=section.context)
        elif slots:
            continue  # its tables are listed slot by slot as unchecked
        else:
            add("no-slot", name, unit, context=section.context)

    # A function that is only NON_MATCHING context is not compared: its address has to be a function of the original.
    compared = {s.address: s.label for s in layout.placed_functions()}
    for section in layout.sections:
        if section.kind == "code" and section.context and section.address is not None:
            if section.address not in layout.functions or section.address in compared:
                add("wrong-address", section.label, section.obj.unit.name, value=section.address, context=True)
    lo, hi = layout.project.segments[".text"]
    for name, address in sorted(layout.names.functions.items()):
        if lo <= address < hi and address not in layout.functions:
            add("wrong-address", name, "symbols/functions", value=address)
    return out


def write(layout, original):
    text = json.dumps(find(layout, original), indent=1)
    (layout.project.build / "unplaced.json").write_text(text + "\n")
