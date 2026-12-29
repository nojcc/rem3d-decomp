"""layout.py: give every section of the compiled objects its address, and every reference a named target.

A function section goes to the address of the function's name; a data section to the address that its named objects
agree on. Every relocation of what is placed must name something with an address. What has none and is referenced by
nothing placed (an unused inline copy, say) is linked past the image, where it is never written.
"""

import re
import struct

import elsewhere
from armlink import R_ARM_CALL, R_ARM_PC24, leaf_instruction
from elf import SHN_UNDEF, STT_FUNC, Elf
from project import BuildError, owner
from vtables import (
    CONSTRUCTOR,
    Vtables,
    check_length,
    check_registrations,
    own_functions,
    registration_tables,
)

from symbols import scopes

SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
SHT_NOBITS, SHT_GROUP = 8, 17
STT_OBJECT = 1
R_ARM_NONE, R_ARM_ABS32 = 0, 2
STRING_POOL = 0x30  # SHF_MERGE | SHF_STRINGS
VTABLE = ".constdata__ZTV"  # armcc gives each vtable a section of its own
DESTRUCTOR = re.compile(r"^(_ZN.*)D([012])(Ev)$")


class Object:
    def __init__(self, unit, path):
        self.unit = unit
        self.path = path
        self.elf = Elf.load(path)
        self.symbols = list(self.elf.symbols())
        self.relocations = self.elf.relocations()
        self.sections = {}  # index -> Section, without the discarded COMDAT copies
        self.defined = {}  # global symbol -> section index
        self.all = {}  # index -> Section, the discarded copies included
        self.renames = {}  # section index -> the name it is linked under


class Section:
    """One section of one object. kind: "code", "data", "bss" or "init"."""

    def __init__(self, obj, header, kind):
        self.obj = obj
        self.index = header["index"]
        self.name = header["name"]
        self.size = header["size"]
        self.kind = kind
        self.address = None
        self.label = "%s(%s)" % (obj.unit.name, self.name)
        self.unit = obj.unit  # the unit the function is counted in, where there are several copies
        self.context = False
        self.elsewhere = False  # the linked copy is another file's (elsewhere.py)
        self.leaf = None  # the instruction of a one-instruction function
        # String literals that data points at: the linker merges them with the program's others, one at a time.
        self.strings = header["flags"] & STRING_POOL == STRING_POOL
        self.comdat = False
        self.copies = []  # the other objects' copies, which the linker discards

    @property
    def placed(self):
        return self.address is not None and not self.context and not self.elsewhere


def is_helper(symbol):
    """A function armcc generates and numbers in its file: <Func1>, <Func2> and so on."""
    return symbol["name"].startswith("<Func") and symbol["shndx"] != SHN_UNDEF


def plain_helper_names(obj, plain):
    """Give the generated helpers of a file with NON_MATCHING code the names they have without it, which the function
    table uses: armcc numbers them after what the file holds. The same function refers to the same helper at the same
    place in both compiles. A helper only NON_MATCHING code refers to gets a name that no row has."""
    defined = {y["name"]: y["shndx"] for y in plain.symbols() if y["type"] == STT_FUNC and y["shndx"] != SHN_UNDEF}
    symbols, relocations = list(plain.symbols()), plain.relocations()
    found = {}  # symbol index in obj -> the name without NON_MATCHING
    for y in obj.symbols:
        if y["type"] != STT_FUNC or y["shndx"] == SHN_UNDEF or y["name"] not in defined:
            continue
        there = {offset: symbols[k] for offset, _, k in relocations.get(defined[y["name"]], [])}
        for offset, _, k in obj.relocations.get(y["shndx"], []):
            if is_helper(obj.symbols[k]) and offset in there and is_helper(there[offset]):
                found[k] = there[offset]["name"]
    for y in obj.symbols:
        if is_helper(y):
            y["name"] = found.get(y["index"], y["name"] + " (NON_MATCHING)")


def load_objects(all_units, plain_of, elsewhere_names=frozenset()):
    """The objects, one copy of each COMDAT group: the first object's, which is the one GNU ld keeps. The kept
    sections list the others as their copies. The copies of a function that "elsewhere" lists may differ in the size
    of its code: check_elsewhere compares each with the original."""
    objects, groups, kept = [], {}, {}
    for unit in all_units:
        obj = Object(unit, unit.obj)
        discarded, grouped = {}, {}  # member index -> the group's signature
        for header in obj.elf.sections:
            if header["type"] != SHT_GROUP:
                continue
            signature = obj.symbols[header["info"]]["name"]
            body = obj.elf.data(header["index"])
            members = [m for (m,) in struct.iter_unpack("<I", body[4:])]
            sizes = {
                obj.elf.sections[m]["name"]: obj.elf.sections[m]["size"]
                for m in members
                if obj.elf.sections[m]["flags"] & SHF_ALLOC
            }
            if signature in elsewhere_names:
                for code in ("i." + signature, "t." + signature):
                    sizes.pop(code, None)
            if signature in groups:
                discarded.update(dict.fromkeys(members, signature))
                first_path, first_sizes = groups[signature]
                if sizes != first_sizes:
                    raise BuildError("%s differs between %s and %s" % (signature, first_path, unit.name))
            else:
                groups[signature] = (unit.name, sizes)
                grouped.update(dict.fromkeys(members, signature))
        seen = {}  # armcc can give an object two .data sections; the later ones get a number
        for header in obj.elf.sections:
            flags = header["flags"]
            if not flags & SHF_ALLOC or not header["size"]:
                continue
            if header["name"].startswith(".ARM.exidx"):
                continue
            if header["name"] == ".init_array":
                kind = "init"
            elif flags & SHF_EXECINSTR:
                kind = "code"
            else:
                kind = "bss" if header["type"] == SHT_NOBITS else "data"
            section = obj.all[header["index"]] = Section(obj, header, kind)
            if section.index in discarded:
                kept[discarded[section.index], section.name].copies.append(section)
                continue
            section.comdat = section.index in grouped
            if section.comdat:
                kept[grouped[section.index], section.name] = section
            n = seen.get(header["name"], 0)
            seen[header["name"]] = n + 1
            if n:
                section.name = obj.renames[section.index] = "%s.%d" % (header["name"], n)
                section.label = "%s(%s)" % (unit.name, section.name)
            obj.sections[section.index] = section
        for y in obj.symbols:
            if y["bind"] != 0 and y["name"] and y["shndx"] in obj.sections:
                obj.defined[y["name"]] = y["shndx"]
        plain = plain_of(unit)
        obj.plain = None
        if plain:
            plain_helper_names(obj, plain)
            obj.plain = function_names(plain)
        objects.append(obj)
    return objects


def function_names(elf):
    return {y["name"] for y in elf.symbols() if y["type"] == STT_FUNC and y["shndx"] != SHN_UNDEF}


def function_symbols(section):
    return [
        y
        for y in section.obj.symbols
        if y["shndx"] == section.index and y["type"] == STT_FUNC and y["name"] != "__switch$$"
    ]


def is_context(section):
    """Whether a function is in its file only for NON_MATCHING code."""
    plain = section.obj.plain
    if plain is None:
        return False
    names = [y["name"] for y in function_symbols(section)]
    # armcc names a file's static initialiser after its first function, which may be a context one
    if any(n.startswith("__sti___") for n in names) and any(n.startswith("__sti___") for n in plain):
        return False
    return not plain.intersection(names)


def place_code(section, names, functions, original, base, elsewhere_names):
    obj = section.obj
    symbols = function_symbols(section)
    if not symbols or any(y["value"] > 1 for y in symbols):
        raise BuildError("%s: not exactly one function in the section" % section.label)
    symbols.sort(key=lambda y: -y["size"])  # a D2 or C2 alias has no size
    name, thumb = symbols[0]["name"], bool(symbols[0]["value"] & 1)
    section.label = name
    section.context = all(map(is_context, [section, *section.copies]))
    if not section.context and not thumb and not obj.relocations.get(section.index):
        section.leaf = leaf_instruction(obj.elf.data(section.index))
    addresses = {a for a in (names.lookup(y["name"], obj.unit.name) for y in symbols) if a is not None}
    if len(addresses) > 1:
        raise BuildError("%s: its names have different addresses" % name)
    if not addresses:  # Layout checks that leaving it out is safe
        return
    section.address = addresses.pop()
    if section.context:
        return
    entry = functions.get(section.address)
    if entry is None:
        raise BuildError("%s: %08x is not a function in the function table" % (name, section.address))
    if thumb != entry["thumb"]:
        raise BuildError("%s (%08x): ARM and Thumb differ from the function table" % (name, section.address))
    padding = entry["size"] - section.size
    # A Thumb function may end two bytes before the next one, which the linker aligned to four.
    if section.label in elsewhere_names:  # _mark_elsewhere and check_elsewhere look at every copy's size
        return
    if padding and not (thumb and padding == 2 and padded(original, section.address + section.size - base)):
        raise BuildError(
            "%s (%08x): size %d bytes; the original is %d" % (name, section.address, section.size, entry["size"])
        )


def padded(original, offset):
    return original is None or original[offset : offset + 2] in (b"\0\0", b"\x00\xbf", b"\xc0\x46")


def place_vtable(section, names):
    """A vtable is linked at its address and not written: the original linker zeroed the slots of the virtual functions
    that nothing calls, which GNU ld does not do. Layout checks the slots that are left."""
    section.context = True
    for y in section.obj.symbols:
        if y["shndx"] == section.index and y["type"] == STT_OBJECT and y["name"]:
            section.label = y["name"]
            address = names.lookup(y["name"], section.obj.unit.name)
            if address is not None:
                section.address = address - y["value"]


def place_data(section, names, project):
    obj = section.obj
    unit = obj.unit.name
    objects = [y for y in obj.symbols if y["shndx"] == section.index and y["type"] == STT_OBJECT and y["name"]]
    bases = {}
    for y in objects:
        address = names.lookup(y["name"], unit)
        if address is not None:
            bases.setdefault(address - y["value"], []).append(y["name"])
    if (unit, section.name) in names.unit_data:
        bases.setdefault(names.unit_data[unit, section.name], []).append(section.name)
    if not bases:
        return
    if len(bases) > 1:
        raise BuildError(
            "%s: its objects' addresses disagree: %s"
            % (section.label, "; ".join("%s give %08x" % (", ".join(v), a) for a, v in sorted(bases.items())))
        )
    address = next(iter(bases))
    wanted = (".bss",) if section.kind == "bss" else (".rodata", ".data")
    if not any(lo <= address and address + section.size <= hi for lo, hi in (project.segments[s] for s in wanted)):
        raise BuildError(
            "%s: %08x-%08x is outside %s" % (section.label, address, address + section.size, " and ".join(wanted))
        )
    section.address = address


def place_init(section, names, project, original):
    """A file's entry in the table of static constructors: a self-relative pointer to its initialiser."""
    obj = section.obj
    relocations = obj.relocations.get(section.index, [])
    if section.size != 4 or len(relocations) != 1:
        raise BuildError("%s: expected one static constructor" % section.label)
    name = obj.symbols[relocations[0][2]]["name"]
    target = names.lookup(name, obj.unit.name)
    if target is None:
        raise BuildError("%s: %s has no address: add it to symbols/functions.csv" % (obj.unit.name, name))
    if original is None:  # --objects: there is no table to look the entry up in
        return
    words = struct.iter_unpack("<I", original[: len(original) & ~3])
    found = [
        project.base + 4 * i
        for i, (w,) in enumerate(words)
        if w and (project.base + 4 * i + w) & 0xFFFFFFFF == target  # a zero word is no entry
    ]
    if len(found) != 1:
        raise BuildError(
            "%s: %d words of the image point to %s; expected one entry" % (section.label, len(found), name)
        )
    section.address = found[0]


class Layout:
    def __init__(self, project, names, functions, all_units, original):
        def plain_of(unit):
            return Elf.load(unit.plain) if unit.plain else None

        self.project, self.names, self.functions = project, names, functions
        listed = frozenset(project.config.get("elsewhere", ()))
        self.far_copies = 0  # "elsewhere" copies too far from their constants for an ldrd
        self.objects = load_objects(all_units, plain_of, listed)
        self.sections = [s for o in self.objects for s in o.sections.values()]
        for s in self.sections:
            if s.kind == "code":
                place_code(s, names, functions, original, project.base, listed)
            elif s.kind == "init":
                place_init(s, names, project, original)
            elif s.name.startswith(VTABLE):
                place_vtable(s, names)
            else:
                place_data(s, names, project)
        self._check_helpers()
        self._mark_elsewhere()
        self.definitions = {}
        for obj in self.objects:
            for symbol, index in obj.defined.items():
                self.definitions.setdefault(symbol, obj.sections[index])
        self.assignments = {}  # undefined name -> address
        self.string_references = []  # (section, offset, the string with its terminator)
        self.vtables_checked = self.vtables_unchecked = self.destructors_checked = 0
        self.tables = []  # what _check_vtables saw, for unplaced.py
        self._resolve()
        self._check_copies()
        self._choose_units()
        if original is not None:
            self._check_vtables(original)
            self._check_registrations(original)
        self._check_unused()
        self._check_overlaps()

    def _check_helpers(self):
        """A row for a generated helper names one that its file has: armcc may number them anew after an edit."""
        have = {(s.obj.unit.name, s.label) for s in self.sections if s.kind == "code"}
        for unit, name in sorted(self.names.helpers):
            if (unit, name) not in have:
                raise BuildError("symbols/functions.csv: %s@%s: %s has no such function" % (name, unit, unit))

    def _mark_elsewhere(self):
        """The functions that "elsewhere" names are not placed: references to them go to the original's code."""
        listed = set(self.project.config.get("elsewhere", ()))
        missing = listed - {s.label for s in self.sections if s.kind == "code"}
        if missing:
            raise BuildError("%s is listed as elsewhere but no file defines it" % ", ".join(sorted(missing)))
        for s in self.sections:
            if s.kind != "code" or s.label not in listed:
                continue
            if not s.comdat:
                raise BuildError("%s is listed as elsewhere but is not an inline function" % s.label)
            if s.address is None:
                raise BuildError("%s is listed as elsewhere but has no address" % s.label)
            entry = self.functions[s.address]
            short = (0, 2) if entry["thumb"] else (0,)
            if not any(entry["size"] - c.size in short for c in [s, *s.copies]):
                raise BuildError(
                    "no copy of %s passes the full comparison: size %d bytes; the original is %d"
                    % (s.label, s.size, entry["size"])
                )
            s.elsewhere = True

    def check_elsewhere(self, original):
        """Every copy of a function that is not placed is the original's, but for where it finds its constants
        (elsewhere.py)."""

        def resolve(obj, symbol):
            target = self.target(obj, symbol)
            if target is not None:
                return None if target.address is None else target.address + symbol["value"]
            return self.names.lookup(symbol["name"], obj.unit.name)

        for section in self.sections:
            if not section.elsewhere:
                continue
            entry = self.functions[section.address]
            copies = [section, *section.copies]
            self.far_copies += elsewhere.check_all(
                section.label, copies, section.address, entry["size"], entry["code"], original, self.project, resolve
            )

    def _resolve(self):
        referenced = set()
        for section in self.sections:
            obj = section.obj
            vtable = section.name.startswith(VTABLE)
            for offset, typ, k in obj.relocations.get(section.index, []):
                y = obj.symbols[k]
                if typ == R_ARM_NONE:  # armcc's requests to the linker change no bytes
                    if y["shndx"] == SHN_UNDEF and y["name"] not in self.definitions:
                        self.assignments.setdefault(y["name"], 0)
                    continue
                target = self.target(obj, y)
                if target is None:
                    if y["shndx"] != SHN_UNDEF or y["name"].startswith("Lib$$"):
                        continue
                    address = self.names.lookup(y["name"], obj.unit.name)
                    # A vtable, or a section without an address, is not written: any value will do.
                    if address is None and (vtable or section.address is None):
                        self.assignments.setdefault(y["name"], 0)
                        continue
                    if address is None:
                        raise BuildError("%s refers to %s, which has no address" % (section.label, y["name"]))
                    self.assignments[y["name"]] = address
                elif target.strings and typ == R_ARM_ABS32:
                    if section.placed:
                        self.string_references.append((section, offset, _string(section, offset, target, y)))
                elif target.address is None:
                    referenced.add(target)
                    by_call = target.leaf is not None and typ in (R_ARM_PC24, R_ARM_CALL)
                    if section.placed and not by_call:
                        raise BuildError(
                            "%s refers to %s, which has no address (%s +0x%x)"
                            % (section.label, y["name"] or target.name, obj.unit.name, offset)
                        )
        libraries = self.project.config["libraries"]
        for s in self.sections:
            listed = s.label in libraries[s.obj.unit.library].get("unused", ())
            unused = listed or s.comdat or s.context or s in referenced or self._other_destructor_placed(s)
            if s.kind == "code" and s.address is None and not unused:
                raise BuildError(
                    "%s: %s has no address and nothing calls it: add it to symbols/functions.csv"
                    % (s.obj.unit.name, s.label)
                )

    def _check_vtables(self, original):
        """Each vtable that can be found in the original has as many slots there as here, and each slot that names a
        function with an address holds that address, or zero."""
        rows = [(name, a) for (_, name), a in self.names.unit_data.items()] + list(self.names.data.items())
        tables = [a for name, a in rows if name.startswith("_ZTV")]
        others = [a for name, a in rows if not name.startswith("_ZTV")]
        vtables = Vtables(original, self.project.base, self.project.segments, tables, others)
        for section in self.sections:
            if not section.name.startswith(VTABLE):
                continue
            obj = section.obj
            slots, plain = {}, True  # offset in the section -> (name, its section or None, address or None)
            for offset, typ, k in obj.relocations.get(section.index, []):
                if typ == R_ARM_NONE:
                    continue
                y = obj.symbols[k]
                target = self.target(obj, y)
                address = target.address if target is not None else None
                if address is None:
                    address = self.names.lookup(y["name"], obj.unit.name)
                slots[offset] = y["name"], target, address
            # A table with a part for another base has a word there that is no function: its length is not compared.
            data = obj.elf.data(section.index)
            for offset in range(0, section.size, 4):
                plain = plain and (offset in slots or not any(data[offset : offset + 4]))
            start = section.address
            if start is None:
                own = own_functions(section.label)
                found = {(o - 8) // 4: a for o, (name, _, a) in slots.items() if name in own and a is not None}
                start = vtables.find(found) if found else None
            count = vtables.slot_count(start) if start is not None else None
            self.tables.append(dict(section=section, start=start, counted=count is not None and plain, slots=slots))
            if count is None or not plain:
                self.vtables_unchecked += 1
            else:
                self.vtables_checked += 1
                check_length(obj.unit.name, section.label, section.size // 4 - 2, count)
            if start is None:
                continue
            for offset, (name, _, address) in slots.items():
                if address is None:
                    continue
                (slot,) = struct.unpack_from("<I", original, start - self.project.base + offset)
                if slot and slot & ~1 != address:
                    raise BuildError(
                        "%s: %s +0x%x is %s (%08x); the original has %08x"
                        % (obj.unit.name, section.label, offset, name, address, slot)
                    )

    def _check_registrations(self, original):
        """Registrations' destructors, under the names of symbols/functions.csv and under those the placed functions
        have here."""
        constructor = self.names.functions.get(CONSTRUCTOR)
        if constructor is None:
            return
        base = self.project.base
        tables = registration_tables(original, base, self.project.segments, constructor)
        vtables = Vtables(original, base, self.project.segments)
        listed, placed = {}, {}
        for name, address in self.names.functions.items():
            listed.setdefault(address, set()).add(name)
        for section in self.placed_functions():
            placed.setdefault(section.address, set()).update(y["name"] for y in function_symbols(section))
        self.destructors_checked = check_registrations(vtables, tables, listed)
        check_registrations(vtables, tables, placed)

    def _check_unused(self):
        """A library's "unused" names are functions of its sources that the original linker removed: each is still
        defined and has no address. References to them from placed code fail as any other without an address."""
        for library, settings in self.project.config["libraries"].items():
            functions = {s.label: s for s in self.sections if s.kind == "code" and s.obj.unit.library == library}
            if not functions:  # none of its sources is here
                continue
            for name in settings.get("unused", ()):
                if name not in functions:
                    raise BuildError("%s: %s is listed as unused but no source defines it" % (library, name))
                if functions[name].address is not None:
                    raise BuildError("%s: %s is listed as unused but has an address" % (library, name))

    def _other_destructor_placed(self, section):
        """Whether section is a destructor that armcc emitted beside the placed one (D0 beside D1, or D1 beside D0):
        the linker removed the variant that nothing uses."""
        m = DESTRUCTOR.match(section.label)
        if not m:
            return False
        others = [m.group(1) + "D" + n + m.group(3) for n in "012" if n != m.group(2)]
        return any(s.placed for o in others if (s := self.definitions.get(o)) is not None)

    def _check_copies(self):
        """The copies the linker discards are the linked one, which is compared with the original."""
        for section in self.sections:
            if section.elsewhere:  # each copy loads from its own file; each is compared with the original
                continue
            for copy in section.copies:
                if _contents(copy) != _contents(section):
                    raise BuildError(
                        "%s differs between %s and %s" % (section.label, section.obj.unit.name, copy.obj.unit.name)
                    )

    def _choose_units(self):
        """Count a function that several units have a copy of in one of them: one of the library that owns its
        address; then the one named after its class; then the one config/us/matched.csv has; then the first."""
        listed = self.project.matched_units()
        for section in self.sections:
            if section.kind != "code" or not section.copies or section.address is None:
                continue
            library = owner(self.project.config["libraries"], section.address)
            preference = _preference(library, scopes(section.label), listed.get(section.address))
            # min() takes the first of equals, and the copies are in path order.
            section.unit = min([section, *section.copies], key=preference).obj.unit

    def target(self, obj, symbol):
        """The section a symbol of obj stands for, or None if no object defines it."""
        if symbol["shndx"] in obj.sections:
            return obj.sections[symbol["shndx"]]
        if symbol["name"] and (symbol["shndx"] == SHN_UNDEF or symbol["bind"] != 0):
            return self.definitions.get(symbol["name"])  # another object's, or the kept copy of a COMDAT
        return None

    def pieces(self):
        """The sections written to the image, in address order."""
        return sorted((s for s in self.sections if s.placed and s.kind != "bss"), key=lambda s: s.address)

    def placed_functions(self):
        return [s for s in self.pieces() if s.kind == "code"]

    def _check_overlaps(self):
        for group in (self.pieces(), sorted((s for s in self.sections if s.placed and s.kind == "bss"), key=_at)):
            for a, b in zip(group, group[1:]):
                if a.address + a.size > b.address:
                    raise BuildError("%s (%08x) overlaps %s (%08x)" % (a.label, a.address, b.label, b.address))


def _preference(library, classes, listed):
    """The order of the copies of a function that names classes (outermost first) and lies in library's ranges."""
    names = classes[::-1]  # innermost first

    def key(copy):
        stem = copy.obj.unit.name.rsplit("/", 1)[-1]
        return (
            is_context(copy),
            copy.obj.unit.library != library,
            names.index(stem) if stem in names else len(names),
            copy.obj.unit.name != listed,
        )

    return key


def _contents(section):
    """A section's bytes and what it refers to, in a form that does not depend on the object it is in."""
    obj = section.obj
    data = bytearray(obj.elf.data(section.index))
    references = []
    for offset, typ, k in obj.relocations.get(section.index, []):
        if typ == R_ARM_NONE:
            continue
        symbol, addend = obj.symbols[k], 0
        if typ == R_ARM_ABS32:  # the word is an offset from the symbol; a branch's stays in its instruction
            (addend,) = struct.unpack_from("<I", data, offset)
            data[offset : offset + 4] = bytes(4)
        target = obj.all.get(symbol["shndx"])
        if symbol["bind"] != 0 or target is None:
            meaning = (symbol["name"], addend)
        elif target.strings:
            meaning = ("string", _string(section, offset, target, symbol))
        else:
            offset_there = symbol["value"] + addend
            named = _global_at(obj, target, offset_there) if typ == R_ARM_ABS32 else None
            if named:  # as a file that does not define the object refers to it
                meaning = named
            elif target.address is not None:
                meaning = ("address", target.address + offset_there)
            else:
                meaning = (target.name, offset_there)
        references.append((offset, typ, meaning))
    return bytes(data), sorted(references)


def _global_at(obj, section, offset):
    """The global symbol of obj whose object holds this offset of section, and the offset in the object; or None."""
    found = sorted(
        (offset - y["value"], y["name"])
        for y in obj.symbols
        if y["shndx"] == section.index
        and y["bind"] != 0
        and y["name"]
        and y["value"] <= offset < y["value"] + y["size"]
    )
    return (found[0][1], found[0][0]) if found else None


def _string(section, offset, pool, symbol):
    """The string that the word at this offset of section points at, in its object's pool."""
    (addend,) = struct.unpack_from("<I", section.obj.elf.data(section.index), offset)
    data = pool.obj.elf.data(pool.index)
    start = symbol["value"] + addend
    return data[start : data.index(b"\0", start) + 1]


def _at(section):
    return section.address
