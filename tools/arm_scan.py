"""arm_scan.py: what an ARM word does, from the bits alone.

Only the questions gen_functions.py asks: where control goes, which words are read PC-relatively and which
address an ADR computes.
"""

NOP = 0xE1A00000  # mov r0, r0
MOV_LR_PC = 0xE1A0E00F


def cond(w):
    return w >> 28


def branch_target(w, addr):
    """(target, link) for B and BL, else None."""
    if cond(w) == 0xF or (w >> 25) & 7 != 5:
        return None
    imm = w & 0xFFFFFF
    if imm & 0x800000:
        imm -= 0x1000000
    return (addr + 8 + imm * 4) & 0xFFFFFFFF, bool(w & (1 << 24))


def literal_read(w, addr):
    """(first address, number of words, is VFP) read by a PC-relative load at addr, else None."""
    if cond(w) == 0xF:
        return None
    pc = addr + 8
    up = bool(w & (1 << 23))
    if w & 0x0F3F0000 in (0x051F0000, 0x055F0000):  # LDR/LDRB Rt, [pc, #imm12]
        imm = w & 0xFFF
        return (pc + imm if up else pc - imm) & ~3, 1, False
    if w & 0x0F3F0E00 == 0x0D1F0A00:  # VLDR, one or two words
        imm = (w & 0xFF) * 4
        return pc + imm if up else pc - imm, 2 if w & 0x100 else 1, True
    imm = ((w >> 4) & 0xF0) | (w & 0xF)
    if w & 0x0F7F00F0 == 0x014F00D0:  # LDRD
        return pc + imm if up else pc - imm, 2, False
    if w & 0x0F7F0090 == 0x015F0090 and w & 0x60:  # LDRH, LDRSB, LDRSH
        return (pc + imm if up else pc - imm) & ~3, 1, False
    return None


def adr_target(w, addr):
    """(register, address) for ADR (ADD or SUB rd, pc, #imm), else None."""
    if cond(w) == 0xF or w & 0x0FFF0000 not in (0x028F0000, 0x024F0000):
        return None
    imm, rot = w & 0xFF, ((w >> 8) & 0xF) * 2
    value = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF
    target = addr + 8 + value if w & 0x0FFF0000 == 0x028F0000 else addr + 8 - value
    return (w >> 12) & 0xF, target


def block_length(w, reg):
    """Words read by an LDM or VLDM from base register reg, else 0."""
    if cond(w) == 0xF or (w >> 16) & 0xF != reg:
        return 0
    if w & 0x0E100000 == 0x08100000:  # LDM
        return bin(w & 0xFFFF).count("1")
    if w & 0x0E100E00 == 0x0C100A00 and w & 0x01200000 != 0x01000000:  # VLDM, not VLDR
        return w & 0xFF
    return 0


def writes_pc(w):
    """Whether the instruction, when its condition holds, loads pc (branch immediates excluded)."""
    if cond(w) == 0xF:
        return False
    if w & 0x0FFFFFD0 == 0x012FFF10:  # BX, BLX register
        return True
    if w & 0x0E108000 == 0x08108000:  # LDM with pc
        return True
    if w & 0x0C10F000 == 0x0410F000:  # LDR pc
        return not (w & 0x02000000 and w & 0x10)
    if w & 0x0C00F000 == 0x0000F000:  # data processing into pc
        if (w >> 21) & 0xF in (8, 9, 10, 11):  # TST..CMN and the miscellaneous instructions
            return False
        return not (w & 0x02000000 == 0 and w & 0x90 == 0x90)  # multiplies and extra loads
    return False


def is_register_return(w):
    """BX lr or MOV pc, lr, under any condition."""
    return w & 0x0FFFFFFF in (0x012FFF1E, 0x01A0F00E)


def may_set_flags(w):
    """Whether the instruction can change the condition flags: a data-processing S bit, a call, MSR or VMRS."""
    if (w >> 24) & 0xF in (0xB, 0xF) or is_call_through_register(w):
        return True
    if w & 0x0C100000 == 0x00100000:  # data processing and multiplies with S, compares, and more
        return True
    msr = w & 0x0DB0F000 == 0x0120F000 and w & 0x000F0000  # with no field it is a hint: the NOP armcc emits
    return bool(msr) or w & 0x0FFFFFFF == 0x0EF1FA10


def stack_effect(w):
    """(bytes the stack grows by, whether lr is then saved on it: True, False, or None for no change)."""
    if cond(w) == 0xF:
        return 0, None
    lr, pc = bool(w & 0x4000), bool(w & 0x8000)
    count = bin(w & 0xFFFF).count("1")
    if w & 0x0FFF0000 == 0x092D0000:  # STMDB sp!: push
        return 4 * count, True if lr else None
    if w & 0x0FFF0000 == 0x08BD0000:  # LDMIA sp!: pop
        return -4 * count, False if lr or pc else None
    if w & 0x0FBF0E00 == 0x0D2D0A00:  # VPUSH
        return 4 * (w & 0xFF), None
    if w & 0x0FBF0E00 == 0x0CBD0A00:  # VPOP
        return -4 * (w & 0xFF), None
    if w & 0x0FEFF000 in (0x024DD000, 0x028DD000):  # SUB or ADD sp, sp, #imm
        imm, rot = w & 0xFF, ((w >> 8) & 0xF) * 2
        value = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF
        return value if w & 0x00400000 else -value, None
    if w & 0x0E0F0000 == 0x040D0000:  # LDR or STR relative to sp
        moves = not w & 0x01000000 or w & 0x00200000
        offset = (w & 0xFFF) if w & 0x00800000 else -(w & 0xFFF)
        saved = None
        if (w >> 12) & 0xF == 14:
            saved = not w & 0x00100000
        return -offset if moves else 0, saved
    return 0, None


def is_pop(w):
    """LDMIA sp! or LDR rd, [sp], #4: the stack shrinks."""
    return w & 0x0FFF0000 == 0x08BD0000 or w & 0x0FFF0FFF == 0x049D0004


def is_call_through_register(w):
    return w & 0x0FFFFFF0 == 0x012FFF30


def table_jump(w):
    """LDR pc, [pc, rN, lsl #2]: armcc's switch through a table of addresses."""
    return w & 0x0FFFFFF0 == 0x079FF100


def branch_slot_jump(w):
    """ADD pc, pc, rN, lsl #2: a switch through a run of branches."""
    return w & 0x0FFFFFF0 == 0x008FF100


def is_push_lr(w):
    """STMDB sp!, {..., lr} or STR lr, [sp, #-4]!: a frame that keeps the return address."""
    return (w & 0xFFFF4000 == 0xE92D4000) or w == 0xE52DE004


def is_pop_lr(w):
    """LDMIA sp!, {..., lr} without pc, or LDR lr, [sp], #4: the frame's end before a tail call."""
    return (w & 0xFFFFC000 == 0xE8BD4000) or w == 0xE49DE004
