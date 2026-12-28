"""Tests of tools/gen_functions.py on small hand-assembled images."""

import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import gen_functions as gen  # noqa: E402

BASE = 0x100000
PUSH = 0xE92D4010  # push {r4, lr}
POP = 0xE8BD8010  # pop {r4, pc}
RET = 0xE12FFF1E  # bx lr
MOV = 0xE3A00000  # mov r0, #0
CMP = 0xE3500000  # cmp r0, #0
POP_LR = 0xE8BD4010  # pop {r4, lr}
NOP = 0xE1A00000  # mov r0, r0
SUB_THIS = 0xE2400024  # sub r0, r0, #36
MOVEQ = 0x03A00000  # moveq r0, #0
ADD_LR = 0xE28FE004  # add lr, pc, #4
HINT_NOP = 0xE320F000  # nop
PUSH_R4 = 0xE92D0010  # push {r4}
POP_R4 = 0xE8BD0010  # pop {r4}
POPLT_LR = 0xB8BD4010  # poplt {r4, lr}
AL, EQ, NE, LS, LT = 0xE, 0x0, 0x1, 0x9, 0xB


def branch(at, to, link=False, cond=AL):
    return cond << 28 | (0x0B if link else 0x0A) << 24 | (to - (at + 8)) // 4 & 0xFFFFFF


def ldr(at, to):
    return 0xE59F0000 | to - (at + 8)


def vldr(at, to):
    return 0xED9F0A00 | (to - (at + 8)) // 4


def adr(at, to):
    return 0xE28F1000 | to - (at + 8)


def table(words, pointers=()):
    """The rows for a .text of these words, followed by a .data that holds the pointers."""
    text_end = BASE + 4 * len(words)
    code = struct.pack("<%dI" % (len(words) + len(pointers)), *words, *pointers)
    segments = {".text": [BASE, text_end], ".data": [text_end, text_end + 4 * len(pointers)]}
    rows = gen.analyze(gen.Image(code, segments))
    at = BASE
    for address, size, code_size, thumb, _ in rows:
        assert address == at and size > 0 and code_size <= size and thumb == 0
        at += size
    assert at == text_end
    return [(a - BASE, size, code_size, kind) for a, size, code_size, _, kind in rows]


def test_integer_pool_is_not_code():
    words = [ldr(BASE, BASE + 8), RET, 0x12345678, MOV, RET]
    assert table(words) == [(0, 12, 8, "func"), (12, 8, 8, "func")]


def test_pool_with_a_float_is_code():
    words = [vldr(BASE, BASE + 12), ldr(BASE + 4, BASE + 16), RET, 0x3F800000, 0x12345678]
    assert table(words) == [(0, 20, 20, "func")]


def test_string_reached_by_adr_is_not_code():
    words = [adr(BASE, BASE + 8), RET, 0x64636261, 0x00000065, MOV, RET]
    assert table(words) == [(0, 16, 8, "func"), (16, 8, 8, "func")]


def test_a_pointer_splits_what_a_tail_branch_would_swallow():
    # f: b h    g: bx lr (only a pointer reaches it)    h: bx lr
    words = [branch(BASE, BASE + 8), RET, RET]
    assert table(words, [BASE + 4]) == [(0, 4, 4, "func"), (4, 4, 4, "func"), (8, 4, 4, "func")]


def test_a_number_that_looks_like_an_address_does_not_cut_a_tail_call_off():
    # push {r4, lr}; pop {r4, lr}; bx r2, where a word of the data holds the address of the bx
    words = [PUSH, POP_LR, 0xE12FFF12]
    assert table(words, [BASE + 8]) == [(0, 12, 12, "func")]


def test_an_early_return_before_the_frame_is_one_function():
    words = [CMP, branch(BASE + 4, BASE + 16, cond=NE), MOV, RET, PUSH, POP]
    assert table(words) == [(0, 24, 24, "func")]


def test_a_frame_nothing_leads_to_starts_a_function():
    words = [PUSH, POP, PUSH, POP]
    assert table(words) == [(0, 8, 8, "func"), (8, 8, 8, "func")]


def test_a_nop_after_the_frame_ends_is_a_tail_call():
    # armlink made the branch to the next function a nop; nothing points at that function
    words = [PUSH, POP_LR, SUB_THIS, NOP, MOV, RET]
    assert table(words) == [(0, 16, 16, "func"), (16, 8, 8, "func")]


def test_a_nop_in_a_function_without_a_frame_is_a_tail_call():
    # neither a compare before it nor armcc's own hint nop changes that
    assert table([MOV, NOP, MOV, RET]) == [(0, 8, 8, "func"), (8, 8, 8, "func")]
    assert table([CMP, NOP, MOV, RET]) == [(0, 8, 8, "func"), (8, 8, 8, "func")]
    assert table([HINT_NOP, NOP, MOV, RET]) == [(0, 8, 8, "func"), (8, 8, 8, "func")]


def test_a_nop_where_lr_is_saved_goes_on():
    assert table([PUSH, NOP, MOV, POP]) == [(0, 16, 16, "func")]


def test_registers_pushed_without_lr_must_be_popped_first():
    balanced = [PUSH_R4, POP_R4, NOP, MOV, RET]
    assert table(balanced) == [(0, 12, 12, "func"), (12, 8, 8, "func")]
    assert table([PUSH_R4, NOP, POP_R4, RET]) == [(0, 16, 16, "func")]


def test_each_path_is_judged_by_what_it_did():
    # push; cmp; bne out; pop {r4, lr}; b far  |  out: nop (lr still saved on this path); pop {r4, pc}
    words = [PUSH, CMP, branch(BASE + 8, BASE + 20, cond=NE), POP_LR, branch(BASE + 16, BASE + 32), NOP, MOV, POP, RET]
    assert table(words, [BASE + 32]) == [(0, 32, 32, "func"), (32, 4, 4, "func")]


def test_a_conditional_and_a_plain_tail_call_to_the_next_function():
    # f: cmp r0, #0; beq g; nop    g: push {r4, lr}; pop {r4, pc}
    words = [CMP, branch(BASE + 4, BASE + 12, cond=EQ), NOP, PUSH, POP]
    assert table(words) == [(0, 12, 12, "func"), (12, 8, 8, "func")]


def test_a_nop_before_the_function_s_own_pool_goes_on():
    words = [ldr(BASE, BASE + 16), NOP, MOV, RET, 0x12345678]
    assert table(words) == [(0, 20, 16, "func")]


def test_opposite_branches_out_of_a_function_end_it():
    # f: bx lr    g: cmp r0, #0; bne f; moveq r0, #0; beq f    h: bx lr
    words = [RET, CMP, branch(BASE + 8, BASE, cond=NE), MOVEQ, branch(BASE + 16, BASE, cond=EQ), RET]
    assert table(words, [BASE + 4]) == [(0, 4, 4, "func"), (4, 16, 16, "func"), (20, 4, 4, "func")]


def test_opposite_branches_that_return_do_not_end_a_function():
    # add lr, pc, #4 makes the two branches calls that come back to the instruction after them
    words = [RET, ADD_LR, branch(BASE + 8, BASE, cond=EQ), branch(BASE + 12, BASE, cond=NE), MOV, RET]
    assert table(words, [BASE + 4]) == [(0, 4, 4, "func"), (4, 20, 20, "func")]


def test_a_conditional_pop_and_branch_is_one_exit():
    # f: bx lr    g: push; cmp; poplt {r4, lr}; blt f; nop (lr is still saved here); pop {r4, pc}
    words = [RET, PUSH, CMP, POPLT_LR, branch(BASE + 16, BASE, cond=LT), NOP, POP]
    assert table(words, [BASE + 4]) == [(0, 4, 4, "func"), (4, 24, 24, "func")]


def test_a_switch_keeps_its_cases():
    cases = BASE + 20
    words = [
        CMP,
        LS << 28 | 0x079FF100,  # ldrls pc, [pc, r0, lsl #2]
        branch(BASE + 8, cases + 8),
        cases,
        cases + 4,
        RET,
        RET,
        RET,
    ]
    assert table(words) == [(0, 32, 32, "func")]


def test_called_function_and_padding():
    words = [PUSH, branch(BASE + 4, BASE + 16, link=True), POP, 0, MOV, RET]
    assert table(words) == [(0, 12, 12, "func"), (12, 4, 0, "pad"), (16, 8, 8, "func")]


def test_static_initialisers_come_from_their_table():
    runtime = [
        PUSH,
        0xE59F400C,  # ldr r4, [pc, #12]
        0xE08F4004,  # add r4, pc, r4
        0xE59F5008,  # ldr r5, [pc, #8]
        0xE08F5005,  # add r5, pc, r5
        POP,
        0,
        0,
    ]
    start = BASE + 4 * len(runtime) + 8  # after two initialisers of one word each
    end = start + 8
    runtime[6] = start - (BASE + 16)
    runtime[7] = end - (BASE + 24)
    first = BASE + 4 * len(runtime)
    words = runtime + [RET, RET] + [(first - start) & 0xFFFFFFFF, (first + 4 - start - 4) & 0xFFFFFFFF]
    assert table(words) == [(0, 32, 24, "func"), (32, 4, 4, "func"), (36, 4, 4, "func"), (40, 8, 0, "data")]


def test_overrides_split_merge_and_retype():
    rows = [[BASE, 16, 16, 0, "func"], [BASE + 16, 8, 8, 0, "func"]]
    end = BASE + 24
    split = gen.apply_overrides(rows, [(BASE + 8, "data", "a table")], end)
    assert split == [[BASE, 8, 8, 0, "func"], [BASE + 8, 8, 0, 0, "data"], [BASE + 16, 8, 8, 0, "func"]]
    assert gen.apply_overrides(rows, [(BASE + 16, "merge", "one function")], end) == [[BASE, 24, 24, 0, "func"]]
    for bad in [(BASE + 8, "func", " "), (BASE + 8, "merge", "no row"), (end, "func", "outside")]:
        with pytest.raises(ValueError):
            gen.apply_overrides(rows, [bad], end)


def test_the_table_is_written_as_text():
    rows = [[BASE, 8, 4, 0, "func"], [BASE + 8, 4, 0, 0, "pad"]]
    text = gen.render(rows, {BASE: "main"})
    assert text == "address,size,code,thumb,kind,group\n00100000,8,4,0,func,main\n00100008,4,0,0,pad,\n"
