"""The vtables of the original: where one lies and how many slots it has.

A vtable is two zero words (the offset to the top and the type information, which the game was built without) and
then its slots, each a function or zero where the linker removed the function. The vtables lie together, one after
the other. So a table ends where the next one starts, or at a word that is neither a function nor zero.

A next table is known by its two zero words and by code or data holding its first slot's address. Zeros alone can
look like that too, so it counts only if a function is just before it or among its first four slots. Else, and where
zeros come before a word of another kind, they could belong to either side: the table's length is not known.
"""

import struct

from project import BuildError


class Vtables:
    def __init__(self, original, base, segments, known=()):
        """known: the addresses of vtables that symbols/data.csv names."""
        self.original, self.base = original, base
        self.text = segments[".text"]
        lo, self.end = segments[".rodata"]
        referenced = set()
        for first, last in (segments[".text"], segments[".data"]):
            chunk = original[first - base : last - base]
            referenced.update(v for (v,) in struct.iter_unpack("<I", chunk[: len(chunk) & ~3]))
        self.known = frozenset(known)
        self.starts = set(known)
        for v in referenced:
            if lo + 8 <= v < self.end and not v & 3 and not self.word(v - 8) and not self.word(v - 4):
                self.starts.add(v - 8)

    def word(self, address):
        at = address - self.base
        return struct.unpack_from("<I", self.original, at)[0] if at + 4 <= len(self.original) else 0

    def is_function(self, value):
        return self.text[0] <= value & ~1 < self.text[1]

    def slot_count(self, start):
        """The number of slots of the table at start, or None if its end is not certain."""
        first = address = start + 8
        while address < self.end and address not in self.starts:
            value = self.word(address)
            if value and not self.is_function(value):
                break
            address += 4
        else:
            after = any(self.is_function(self.word(address + 8 + 4 * k)) for k in range(4))
            if address < self.end and (after or self.is_function(self.word(address - 4))):
                return (address - first) // 4
        if address != first and not self.word(address - 4):
            return None
        return (address - first) // 4

    def find(self, own):
        """The start of the one table that has each of these functions, as slot -> address, or zero in its place.
        A table that symbols/data.csv names is another class's: find is for a class it names none for. A derived class
        that declares no destructor or getDTI holds those of its base, so its row keeps it from passing for the
        base's table."""
        found = [
            start
            for start in self.starts - self.known
            if any(self.word(start + 8 + 4 * slot) & ~1 == address for slot, address in own.items())
            and all(self.word(start + 8 + 4 * slot) & ~1 in (0, address) for slot, address in own.items())
        ]
        return found[0] if len(found) == 1 else None


def own_functions(table):
    """The names, after the table's, of the functions that only this class's table holds: its destructors and getDTI,
    and for a DTI its factory."""
    name = table[len("_ZTV") :]
    name = name[1:-1] if name.startswith("N") else name
    return {"_ZN%sD0Ev" % name, "_ZN%sD1Ev" % name, "_ZNK%s6getDTIEv" % name, "_ZNK%s11newInstanceEv" % name}


def check_length(unit, label, compiled, original):
    if original is not None and compiled != original:
        raise BuildError(
            "%s: %s has %d slots; the original has %d: is a virtual function declared that overrides nothing?"
            % (unit, label, compiled, original)
        )
