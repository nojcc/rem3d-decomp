"""armlink.py: the two things the game's linker did to the code that GNU ld does not do.

--branchnop: a branch to the next instruction, conditional or not, is mov r0, r0.
--inline: an unconditional BL to a function of one instruction and bx lr (or of bx lr or mov pc, lr alone) is that
instruction, and mov r0, r0 for the lone return. (nop, e320f000, is not the linker's: armcc emits it.)

What the executable shows: no BL reaches a lone bx lr, a one-instruction function or an svc stub, while branches
(tail calls) reach all three, so tail calls are left alone. BLs do reach functions that load from their literal
pool. No conditional BL reaches any of them, so what --inline does with one is unknown; it is left as it is.

A lone mov pc, lr counts too: __cxa_guard_release (0x72500c) is one, and no BL reaches it. Of its 733 guards, in 313
functions, the 420 that another guard follows in the same function all have mov r0, r0 where the call would be; the
calls at the end of a function are branches (287), left alone. One instruction and mov pc, lr is not replaced: four of
the five such functions are reached by BL (0x80cd90 16 times, 0x80d0e0 11, 0x102ebc and 0x103b2c once each).
"""

import struct

BX_LR = 0xE12FFF1E
MOV_PC_LR = 0xE1A0F00E
MOV_R0_R0 = 0xE1A00000
BRANCH_TO_NEXT = 0x0AFFFFFF  # a B without its condition
R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24 = 1, 28, 29


def leaf_instruction(body):
    """The instruction --inline puts in place of a BL to a function with this code, or None.

    A body longer than two words is never inlined: BLs to functions with a literal pool remain in the executable.
    The other refusals are assumptions, as the executable has no function of these forms to show either way: mov r0, r0
    or a conditional instruction or branch before bx lr, ldm and stm that write back, take user registers or are
    based on sp, lr or pc, and any other use of sp, lr or pc. No ldm or stm function exists either, so their
    acceptance is assumed too, as is that of coprocessor instructions other than VFP loads and stores.
    """
    words = [w for (w,) in struct.iter_unpack("<I", body[: len(body) & ~3])]
    if len(body) == 4 and words[0] in (BX_LR, MOV_PC_LR):
        return MOV_R0_R0
    if len(body) != 8 or words[1] != BX_LR:
        return None
    w = words[0]
    if w == MOV_R0_R0 or (w >> 28) != 0xE or (w & 0x0E000000) == 0x0A000000:
        return None
    if (w & 0x0F000000) == 0x0F000000:  # svc
        return w
    if (w & 0x0E000000) == 0x08000000:  # ldm, stm
        return None if (w & 0x0060E000) or ((w >> 16) & 0xF) >= 13 else w
    regs = {(w >> 16) & 0xF, (w >> 12) & 0xF}
    # The low four bits name a register unless they are part of an immediate.
    kind = (w >> 25) & 7
    halfword = kind == 0 and (w & 0x90) == 0x90 and (w & 0x60) != 0
    if kind == 3 or (kind == 0 and not (halfword and w & 0x00400000)):
        regs.add(w & 0xF)
    return None if regs & {13, 14, 15} else w


def apply(image, calls):
    """Rewrite the linked image. calls: (offset, relocation type, the callee's replacement instruction or None)
    for every branch relocation of the placed ARM code."""
    inlined = 0
    for off, typ, instruction in calls:
        (w,) = struct.unpack_from("<I", image, off)
        if typ in (R_ARM_PC24, R_ARM_CALL) and instruction is not None and (w & 0xFF000000) == 0xEB000000:
            struct.pack_into("<I", image, off, instruction)
            inlined += 1
        elif typ in (R_ARM_PC24, R_ARM_JUMP24) and w & 0x0FFFFFFF == BRANCH_TO_NEXT and w >> 28 != 0xF:
            struct.pack_into("<I", image, off, MOV_R0_R0)
    return inlined
