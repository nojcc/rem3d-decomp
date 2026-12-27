"""elsewhere.py: an inline function whose linked copy came from a file that is not built from source yet.

The original linker kept one copy of an inline function. When that copy came from another file it loads from that
file's constant table, and ours from our own file's. config/us/libraries.json names such functions under "elsewhere".
Every copy we compile must then be the original's code, except for the address of its own file's constants and the
offsets of the words it loads from there; what it loads must be what the original loads.

An ldrd reaches 255 bytes into a table, so in a file with a longer one the compiler loads the same two words with two
ldr, and the code is a word longer. Such a far copy is compared with each pair read as the ldrd it stands for.
"""

import struct

from armlink import R_ARM_CALL, R_ARM_JUMP24, R_ARM_PC24
from project import BuildError

R_ARM_NONE, R_ARM_ABS32 = 0, 2
NEAR = 255  # the largest offset an ldrd has
BX_LR = 0xE12FFF1E
MOV_PC_LR, POP_PC = 0xE1A0F00E, 0xE49DF004  # mov pc, lr; ldr pc, [sp], #4


def own_constants(obj, symbol):
    """The object's constant section that a symbol stands for, if it is one that only this file can see."""
    section = obj.all.get(symbol["shndx"])
    local = symbol["bind"] == 0
    if local and section and section.name.startswith(".constdata") and not section.name.startswith(".constdata__ZTV"):
        return section
    return None


def check_all(name, copies, address, size, code_size, original, project, resolve):
    """Raise unless every copy is the function at this address, one of them word for word in size too. Returns the
    number of far copies."""
    far = sum(check(name, copy, address, size, code_size, original, project, resolve) for copy in copies)
    if far == len(copies):
        raise BuildError("no copy of %s passes the full comparison: every one is too far from its constants" % name)
    return far


def check(name, copy, address, size, code_size, original, project, resolve):
    """Raise unless this copy is the function at this address. resolve(object, symbol) gives the address of anything
    but the object's own constants, or None. Returns whether it is a far copy."""
    obj = copy.obj
    body = obj.elf.data(copy.index)
    base = project.base

    def fail(offset, why):
        raise BuildError("%s (%08x, %s) +0x%x: %s" % (name, address, obj.unit.name, offset, why))

    def word(data, offset):
        return struct.unpack_from("<I", data, offset)[0]

    theirs = original[address - base : address - base + size]
    split = _split_loads(body, theirs, code_size)  # offsets in the copy of the second ldr of each pair
    if len(body) - 4 * len(split) != size:
        raise BuildError(
            "%s (%08x, %s): size %d bytes; the original is %d" % (name, address, obj.unit.name, len(body), size)
        )

    def there(offset):
        """The offset in the original of an offset in the copy."""
        return offset - 4 * sum(at < offset for at in split)

    references = {o: (t, obj.symbols[k]) for o, t, k in obj.relocations.get(copy.index, []) if t != R_ARM_NONE}
    literals = {}  # offset of a word that holds our constants' address -> (our table, offset in it, the original's)
    for offset, (typ, symbol) in references.items():
        table = own_constants(obj, symbol)
        if table and typ == R_ARM_ABS32:  # armcc puts these after the code
            literals[offset] = (table, symbol["value"] + word(body, offset), word(theirs, there(offset)))

    bases = {}  # register that holds the address of constants -> the entry of literals it was loaded from
    loaded = set()  # the literals that an ldr put in such a register
    for offset in range(0, len(body), 4):
        if offset in literals or offset in split:
            continue
        ours, game = word(body, offset), word(theirs, there(offset))
        if offset in references:
            typ, symbol = references[offset]
            target = resolve(obj, symbol)
            if target is None:
                fail(offset, "refers to %s, which has no address" % symbol["name"])
            if typ == R_ARM_ABS32:
                same = (target + ours) & 0xFFFFFFFF == game
            elif typ in (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24):
                imm = (game & 0xFFFFFF) - ((game & 0x800000) << 1)
                reached = address + there(offset) + 8 + 4 * imm
                same = ours >> 24 == game >> 24 and reached == target and not bases
            else:
                same = False
            if not same:
                fail(offset, "refers to %s; the original has %08x" % (symbol["name"], game))
            continue
        if there(offset) >= code_size:
            if ours != game:
                fail(offset, "%08x, the original %08x" % (ours, game))
            continue
        if offset + 4 in split:  # two ldr for the original's ldrd
            (rn, _, _, _, first), (_, _, _, _, second) = _load(ours), _load(word(body, offset + 4))
            if rn not in bases:
                fail(offset, "%08x, the original %08x" % (ours, game))
            table, start, theirs_at = bases[rn]
            at = theirs_at + _load(game)[4]
            _same_constants(table, start + min(first, second), at, 8, original, project, offset, fail)
            for w in (ours, word(body, offset + 4)):
                bases.pop((w >> 12) & 0xF, None)
            continue
        load = _load(ours)
        if load and load[0] in bases:
            rn, targets, mask, size, at = load
            table, start, theirs_at = bases[rn]
            if ours & ~mask != game & ~mask:
                fail(offset, "%08x, the original %08x" % (ours, game))
            _same_constants(table, start + at, theirs_at + _load(game)[4], size, original, project, offset, fail)
            for r in targets:
                bases.pop(r, None)
            continue
        # past a split load, an instruction relative to pc has to reach the same word over another distance
        moved = split and _reach(ours, offset)
        if not (_same_reach(ours, offset, game, there) if moved else ours == game):
            fail(offset, "%08x, the original %08x" % (ours, game))
        if ours & 0x0F7F0000 == 0x051F0000:  # ldr rt, [pc, #...]
            rt = (ours >> 12) & 0xF
            at = offset + 8 + (ours & 0xFFF) * (1 if ours & 0x00800000 else -1)
            bases.pop(rt, None)
            if at in literals and ours >> 28 == 0xE:
                bases[rt] = literals[at]
                loaded.add(at)
            continue
        if not bases:
            continue
        effect = ({15}, set()) if ours == BX_LR else _overwritten(ours)
        if effect is None or effect[1] & set(bases) or (15 in effect[0] and not _returns(ours)):
            fail(offset, "%08x uses the address of its file's constants other than to load from it" % ours)
        for r in effect[0]:  # a return may restore r0 first: pop {r0, pc}
            bases.pop(r, None)
        if 15 in effect[0] and 0 in bases:
            fail(offset, "returns the address of its file's constants")
    if loaded != set(literals):  # read some other way, which is not followed
        fail(min(set(literals) - loaded), "the address of its file's constants is not loaded by an ldr")
    return bool(split)


def _split_loads(body, theirs, code_size):
    """Where the copy has two ldr for one ldrd of the original, with offsets an ldrd does not have: the offsets in the
    copy of the second ones. The two read neighbouring words from the ldrd's base into its two registers."""
    split, i = set(), 0
    for j in range(0, min(code_size, len(theirs)), 4):
        if i + 4 > len(body):
            break
        (game,), (first,) = struct.unpack_from("<I", theirs, j), struct.unpack_from("<I", body, i)
        wanted = _load(game)
        if wanted and wanted[3] == 8 and i + 8 <= len(body):
            (second,) = struct.unpack_from("<I", body, i + 4)
            pair = [_load(first), _load(second)]
            if all(load and load[0] == wanted[0] and load[3] == 4 for load in pair):
                (low, at), (high, next_) = sorted((load[1][0], load[4]) for load in pair)
                if (low, high) == wanted[1] and next_ == at + 4 and at > NEAR:
                    split.add(i + 4)
                    i += 4
        i += 4
    return split


def _reach(w, offset):
    """(the instruction without its distance, the offset it reaches) of an instruction relative to pc; else None."""
    if w & 0x0F7F0000 == 0x051F0000:  # ldr rt, [pc, #...]
        return w & ~0x00800FFF, offset + 8 + (w & 0xFFF) * (1 if w & 0x00800000 else -1)
    if w & 0x0F7F00F0 == 0x014F00D0:  # ldrd rt, [pc, #...]
        value = (w >> 4) & 0xF0 | w & 0xF
        return w & ~0x00800F0F, offset + 8 + (value if w & 0x00800000 else -value)
    if w & 0x0F3F0E00 == 0x0D1F0A00:  # vldr, [pc, #...]
        return w & ~0x008000FF, offset + 8 + 4 * (w & 0xFF) * (1 if w & 0x00800000 else -1)
    if w & 0x0FFF0000 in (0x028F0000, 0x024F0000):  # add or sub rd, pc, #... (adr)
        rotate, value = (w >> 7) & 0x1E, w & 0xFF
        value = (value >> rotate | value << (32 - rotate)) & 0xFFFFFFFF
        return w & 0xF000F000, offset + 8 + (value if w & 0x00800000 else -value)
    if w & 0x0E000000 == 0x0A000000:  # a branch with no relocation
        return w & 0xFF000000, offset + 8 + 4 * ((w & 0xFFFFFF) - ((w & 0x800000) << 1))
    return None


def _same_reach(ours, offset, game, there):
    """Whether two instructions relative to pc are the same but for the words that lie between them and their target
    in the copy."""
    a, b = _reach(ours, offset), _reach(game, there(offset))
    return bool(a and b and a[0] == b[0] and there(a[1]) == b[1])


def _load(w):
    """(base register, registers loaded, offset bits, size, offset) of an unconditional ldr or ldrd with an immediate
    offset added to its base, without writeback; else None."""
    rn, rt = (w >> 16) & 0xF, (w >> 12) & 0xF
    if w >> 28 != 0xE or rn == 15 or rt == 15:
        return None
    if w & 0x0FF00000 == 0x05900000:
        return rn, (rt,), 0xFFF, 4, w & 0xFFF
    if w & 0x0FF000F0 == 0x01C000D0:
        return rn, (rt, rt + 1), 0xF0F, 8, (w >> 4) & 0xF0 | w & 0xF
    return None


def _returns(w):
    """Whether an instruction that writes pc is a return."""
    return w in (BX_LR, MOV_PC_LR, POP_PC) or w & 0xFFFF8000 == 0xE8BD8000  # pop {..., pc}


def _overwritten(w):
    """(registers written, registers read) of the few other instructions that may run while a register holds the
    address of constants; None for any other."""
    rn, rd, rm = (w >> 16) & 0xF, (w >> 12) & 0xF, w & 0xF
    if w >> 28 != 0xE:
        return None
    if w & 0x0FEF0000 == 0x03A00000:  # mov rd, #imm
        return {rd}, set()
    if w & 0x0FEF0FF0 == 0x01A00000:  # mov rd, rm
        return {rd}, {rm}
    if w & 0x0FE00000 == 0x03800000:  # orr rd, rn, #imm
        return {rd}, {rn}
    if w & 0x0E500000 == 0x04000000:  # str rt, [rn, #imm]
        return set(), {rn, rd}
    if w & 0x0E5000F0 == 0x004000B0:  # strh rt, [rn, #imm]
        return set(), {rn, rd}
    if w & 0x0E5000F0 == 0x004000F0:  # strd rt, [rn, #imm]
        return set(), {rn, rd, rd + 1}
    if w & 0x0E5000F0 == 0x004000D0 or w & 0x0E500000 == 0x04100000:  # ldrd, ldr from somewhere else
        return {rd, rd + 1} if w & 0x04000000 == 0 else {rd}, {rn}
    if w & 0x0FFF0000 == 0x08BD0000:  # pop
        return {r for r in range(16) if w & (1 << r)}, {13}
    return None


def _same_constants(table, ours, theirs, size, original, project, offset, fail):
    """The bytes our copy loads from its file's table are those the original loads from its own."""
    lo, hi = project.segments[".rodata"]
    if not (0 <= ours and ours + size <= table.size and lo <= theirs and theirs + size <= hi):
        fail(offset, "loads from outside the constants")
    if any(ours - 4 < at < ours + size for at, _, _ in table.obj.relocations.get(table.index, [])):
        fail(offset, "loads an address from its file's constants")
    got = table.obj.elf.data(table.index)[ours : ours + size]
    want = original[theirs - project.base : theirs - project.base + size]
    if got != want:
        fail(offset, "loads %s from its file's constants; the original loads %s" % (got.hex(), want.hex()))
