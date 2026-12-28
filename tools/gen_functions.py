#!/usr/bin/env python3
"""gen_functions.py: write config/us/functions.csv, the table of the pieces of .text.

One row per piece, covering .text exactly: its address, its size up to the next piece, its code size (without
the literal pool and strings after its last instruction, but with any constant a VLDR reads there), whether
it is Thumb, its kind (func, pad or data) and, for a function, its group (tools/groups.py). The inputs are
orig/us/code.bin and the files under config/; the same game always gives the same table. The method is described
in docs/function_table.md.

Usage:
  python3 tools/gen_functions.py           write the table
  python3 tools/gen_functions.py --check   exit 1 if the table on disk differs, 77 without the game's code
"""

import argparse
import bisect
import csv
import difflib
import hashlib
import io
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import arm_scan  # noqa: E402
import groups  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ROOT / "config" / "versions.json"
CODE = ROOT / "orig" / "us" / "code.bin"
TABLE = ROOT / "config" / "us" / "functions.csv"
LIBRARIES = ROOT / "config" / "us" / "libraries.json"
OVERRIDES = ROOT / "config" / "us" / "function_overrides.csv"
FIELDS = ("address", "size", "code", "thumb", "kind", "group")
INT, FLOAT, BYTES = 1, 2, 3  # a word of the pool: integer, VLDR constant, what an ADR points at


class Image:
    """The loaded executable: words by address, and the bounds of .text and the initialised data."""

    def __init__(self, code, segments):
        self.code = code
        self.base, self.text_end = segments[".text"]
        self.data_ranges = [segments[name] for name in (".rodata", ".data") if name in segments]
        self.words = struct.unpack_from("<%dI" % (len(code) // 4), code)

    def word(self, addr):
        return self.words[(addr - self.base) // 4]

    def in_text(self, addr):
        return self.base <= addr < self.text_end and not addr & 3

    def byte(self, addr):
        return self.code[addr - self.base]


def find_init_array(image):
    """(start, end, targets) of the table of static initialisers, or (text_end, text_end, []).

    The runtime walks a table of self-relative offsets, loading its bounds with two `ldr; add rN, pc` pairs.
    """
    for i in range((image.text_end - image.base) // 4 - 4):
        addr = image.base + 4 * i
        first, add4, second, add5 = image.words[i : i + 4]
        if add4 != 0xE08F4004 or add5 != 0xE08F5005 or first >> 16 != 0xE59F or second >> 16 != 0xE59F:
            continue
        start = (addr + 12 + image.word(addr + 8 + (first & 0xFFF))) & 0xFFFFFFFF
        end = (addr + 20 + image.word(addr + 16 + (second & 0xFFF))) & 0xFFFFFFFF
        if not (image.in_text(start) and start < end <= image.text_end and not end & 3):
            continue
        targets = [(a + image.word(a)) & 0xFFFFFFFF for a in range(start, end, 4)]
        if all(image.in_text(t) for t in targets):
            return start, end, targets
    return image.text_end, image.text_end, []


def data_pointers(image):
    """Aligned words of the initialised data that point into .text: vtables, callback tables and the like."""
    found = set()
    for lo, hi in image.data_ranges:
        hi = min(hi, image.base + len(image.words) * 4)
        for addr in range(lo, hi - 3, 4):
            value = image.word(addr)
            if image.in_text(value):
                found.add(value)
    return found


def string_end(image, addr):
    """The word-aligned address after the terminator of the string at addr (UTF-16 when its second byte is 0)."""
    wide = addr + 1 < image.text_end and image.byte(addr + 1) == 0 and image.byte(addr) != 0
    step = 2 if wide else 1
    at = addr
    while at + step <= image.text_end and any(image.code[at - image.base : at - image.base + step]):
        at += step
    return (at + step + 3) & ~3


class Piece:
    """What exploring one entry found."""

    def __init__(self, entry):
        self.entry = entry
        self.visited = set()
        self.data = {}  # address -> INT, FLOAT or BYTES
        self.calls = set()
        self.tails = set()  # targets of branches that leave the function
        self.pointers = set()  # code addresses this function takes
        self.edges = []  # (from, to) of conditional branches and switch cases inside the function
        self.falls = set()  # instructions that run on into the next word


def sets_return_address(image, addr):
    """Whether lr was just set from pc, which makes the write of pc at addr a call through a register.

    The compiler's `mov lr, pc` is next to the jump; the hand-written runtime puts `add lr, pc, #n` a few
    instructions earlier.
    """
    if addr > image.base and image.word(addr - 4) == arm_scan.MOV_LR_PC:
        return True
    return any(image.word(at) & 0x0FFFF000 == 0x028FE000 for at in range(max(addr - 24, image.base), addr, 4))


def may_start_function(image, addr):
    """Whether the words at addr can be a function's first instructions.

    Flags are undefined on entry, so the first instruction is unconditional (or is in the unconditional
    space, as NEON is). Two more words that are zero or in the invalid part of that space give away a table
    or a string whose first word happens to look right.
    """
    w = image.word(addr)
    if ends_flow(image, addr):
        return True
    if addr + 4 < image.text_end and arm_scan.cond(w) == 0xE and ends_flow(image, addr + 4):
        return True
    if w >> 24 in (0xF2, 0xF3, 0xF4, 0xF5):
        return True
    if arm_scan.cond(w) != 0xE:
        return False
    if arm_scan.branch_target(w, addr):
        return True
    following = [image.word(at) for at in range(addr + 4, min(addr + 12, image.text_end - 3), 4)]
    return all(n and n >> 24 != 0xFF for n in following)


def removed_call(image, addr):
    """Whether a nop at addr, met with lr in the register and nothing on the stack, ends a function.

    armlink makes `mov r0, r0` of a branch to the word that follows it. A function can only call once it has
    saved lr, so here the branch was a tail call. A pop or a conditional instruction cannot start a function.
    """
    if image.word(addr) != arm_scan.NOP or addr + 4 >= image.text_end:
        return False
    return not arm_scan.is_pop(image.word(addr + 4)) and may_start_function(image, addr + 4)


def explore(image, entry, limit, entries, pointers):
    """Follow the control flow of the function at entry, which ends at or before limit.

    Each path carries its state: the bytes it has on the stack, whether lr is saved there, and the condition
    known to hold since the last instruction that set the flags, so that `popne; bne` is one exit and a branch
    with the opposite condition of an earlier exit is always taken.
    """
    piece = Piece(entry)
    work = [(entry, (0, False, None))]
    seen = set()
    adrs = set()
    stopped, passed = set(), set()  # nops that ended a path, and those a path went through

    def starts_function(addr):
        return (addr in pointers or addr in entries) and arm_scan.is_push_lr(image.word(addr))

    while work:
        addr, state = work.pop()
        while entry <= addr < limit and addr not in piece.data and (addr, state) not in seen:
            seen.add((addr, state))
            w = image.word(addr)
            piece.visited.add(addr)
            read = arm_scan.literal_read(w, addr)
            if read:
                first, count, vfp = read
                for at in range(first, first + 4 * count, 4):
                    if image.in_text(at):
                        piece.data[at] = FLOAT if vfp else INT
                        value = image.word(at)
                        if not vfp and image.in_text(value):
                            piece.pointers.add(value)
            adr = arm_scan.adr_target(w, addr)
            if adr and adr[0] != 14 and adr[0] != 15 and entry < adr[1] < image.text_end:
                adrs.add((addr, adr[0], adr[1]))

            depth, saved, known = state
            cond = arm_scan.cond(w)
            runs = cond >= 0xE or known != cond ^ 1
            skips = cond < 0xE and known != cond
            taken = (depth, saved, cond if cond < 0xE else known)  # the state when the condition holds
            skipped = (depth, saved, cond ^ 1) if cond < 0xE else state
            leaves = False  # whether the instruction, when it runs, goes elsewhere for good
            targets = []
            branch = arm_scan.branch_target(w, addr)
            if branch and branch[1]:
                piece.calls.add(branch[0])
            elif branch:
                target = branch[0]
                external = not entry <= target < limit or (
                    target != entry and cond == 0xE and arm_scan.is_push_lr(image.word(target))
                )
                if not external:
                    targets = [target]
                elif cond == 0xE:  # a conditional branch also reaches into a neighbour in hand-written code
                    piece.tails.add(target)
                # `add lr, pc, #n` before it makes the branch a call that comes back
                leaves = cond == 0xE or not sets_return_address(image, addr)
            elif arm_scan.table_jump(w):
                at = addr + 8
                while at < limit and entry <= image.word(at) < limit and not image.word(at) & 3:
                    piece.data[at] = INT
                    targets.append(image.word(at))
                    at += 4
                leaves = True
            elif arm_scan.branch_slot_jump(w):
                at = addr + 8
                while at < limit and ends_flow(image, at):  # each slot is a branch or a return
                    targets.append(at)
                    at += 4
                leaves = True
                if cond == 0xE:
                    work.append((addr + 4, state))
            elif arm_scan.writes_pc(w) and not arm_scan.is_call_through_register(w):
                leaves = not sets_return_address(image, addr)
            for target in targets if runs else ():
                work.append((target, taken))
                if cond != 0xE or not branch:
                    piece.edges.append((addr, target))

            if w == arm_scan.NOP:
                # a pool read from further on lies in this function's own section, which thus goes on
                pool_ahead = any(at > addr and kind != BYTES for at, kind in piece.data.items())
                if depth == 0 and not saved and not pool_ahead and removed_call(image, addr):
                    stopped.add(addr)
                    break
                passed.add(addr)
            grows, saves = arm_scan.stack_effect(w)
            after = [] if runs else [state]  # a skipped instruction changes nothing
            if runs and not leaves:
                if grows or saves is not None:
                    after.append((max(-256, min(depth + grows, 4096)), saved if saves is None else saves, taken[2]))
                else:
                    after.append(state)
            if runs and skips and (leaves or grows or saves is not None):
                after.append(skipped)
            if arm_scan.may_set_flags(w):
                after = [(d, s, None) for d, s, _ in after]
            if not after:
                break
            piece.falls.add(addr)
            following = addr + 4
            if following < limit:
                if following in pointers or following in entries:
                    if starts_function(following) or (arm_scan.is_pop_lr(w) and following in entries):
                        break
            work.extend((following, other) for other in after[1:])
            addr, state = following, after[0]
        if not work:
            # ADR targets are looked at once the flow is known, since a code label is not data
            for at, reg, target in sorted(adrs):
                if target in piece.visited or target in piece.data:
                    continue
                if target in pointers or target in entries or starts_function(target):
                    continue
                if target < limit and not target & 3 and arm_scan.is_push_lr(image.word(target)):
                    piece.pointers.add(target)
                    continue
                count = 0
                for later in range(at + 4, min(at + 36, image.text_end - 3), 4):
                    count = arm_scan.block_length(image.word(later), reg)
                    if count:
                        break
                stop = target + 4 * count if count else string_end(image, target)
                for word_at in range(target & ~3, min(stop, image.text_end), 4):
                    piece.data.setdefault(word_at, BYTES)
            adrs = set()
    piece.tails |= {at + 4 for at in stopped - passed}
    return piece


def ends_flow(image, addr):
    """Whether the word at addr is an unconditional return or branch."""
    w = image.word(addr)
    if arm_scan.cond(w) != 0xE or arm_scan.is_call_through_register(w):
        return False
    branch = arm_scan.branch_target(w, addr)
    return not branch[1] if branch else arm_scan.writes_pc(w)


def computed_jump(image, addr):
    """Whether the word at addr writes pc from a value worked out at run time, other than a call or a return."""
    w = image.word(addr)
    if not arm_scan.writes_pc(w) or arm_scan.is_call_through_register(w) or sets_return_address(image, addr):
        return False
    if w & 0x0E000000 == 0x08000000 or w == 0xE49DF004:  # pop, ldm
        return False
    return not (arm_scan.is_register_return(w) or arm_scan.table_jump(w) or arm_scan.branch_slot_jump(w))


def unreached_starts(image, piece, end, pointers):
    """Words inside a piece where a function may start: nothing in the piece was seen to lead there.

    Those are pointed-at addresses, frames, and the first instruction of each unreached run. A piece with a
    computed jump reaches code that exploring cannot see, so only its pointers and frames are offered.
    """
    found = {at for at in pointers[bisect.bisect_right(pointers, piece.entry) : bisect.bisect_left(pointers, end)]}
    computed = any(computed_jump(image, at) for at in piece.visited)
    in_run = False
    for at in range(piece.entry + 4, end, 4):
        if at in piece.visited or at in piece.data:
            in_run = False
            continue
        if arm_scan.is_push_lr(image.word(at)):
            found.add(at)
        if not in_run and not computed and image.word(at) not in (0, arm_scan.NOP) and may_start_function(image, at):
            found.add(at)
            in_run = True
    return found


def split_functions(image, pieces, pointers):
    """Starts of functions that exploring kept inside their neighbour.

    A branch to a later address stays inside the function being explored, which swallows the functions
    between when the branch is really a tail call. One of the unreached starts is taken as a function when it
    follows a return, a branch, a pool or an unreached word. One that was reached is left alone when a
    conditional branch or a switch joins the code on both sides.
    """
    found = set()
    ordered = sorted(pointers)
    for piece, end in pieces:
        for at in unreached_starts(image, piece, end, ordered):
            if at in piece.data or not may_start_function(image, at):
                continue
            if at - 4 in piece.falls and not ends_flow(image, at - 4):
                continue
            joined = any((src < at <= to) or (src >= at and piece.entry < to < at) for src, to in piece.edges)
            # code that nothing leads to is no part of the function, whatever jumps over it
            if not joined or at not in piece.visited:
                found.add(at)
    return found


def data_after(image, piece, end, limit, pointers):
    """Where the piece ends: after its code come its literal pool and strings.

    A pool can hold words that nothing reads pc-relatively (the tail of a string reached by ADR). They are
    taken too when a later word is read and they cannot be the start of another function. Routines written by
    hand can share one pool at the end of the group, so code in between is not taken.
    """
    last = max((at for at in piece.data if end <= at < limit), default=end - 4)
    while end <= last and (end in piece.data or not may_start_function(image, end)):
        # an address the data holds, that the function does not read itself, starts a table or a string
        if end in pointers and end not in piece.data:
            break
        end += 4
    return end


def data_end(image, start, limit, pointers):
    """Where the run of data (a table, or strings nothing reads pc-relatively) from start ends."""
    addr = start + 4
    while addr < limit:
        w = image.word(addr)
        if (addr in pointers or arm_scan.is_push_lr(w)) and may_start_function(image, addr):
            break
        if may_start_function(image, addr) and addr + 8 < limit:
            if ends_flow(image, addr) or ends_flow(image, addr + 4):
                break
            if all(arm_scan.cond(image.word(addr + 4 * i)) == 0xE for i in range(3)):
                break
        addr += 4
    return addr


def code_end(piece, end):
    """Where the piece's code ends: after its last instruction, or after its literal pool when a VLDR reads it.

    armcc leaves a pool of integers out of the function's symbol and keeps one that holds a float, integers
    included. Strings and tables that only an ADR reaches are not code.
    """
    stop = max(piece.visited) + 4
    pool = {at: kind for at, kind in piece.data.items() if stop <= at < end}
    if FLOAT in pool.values():
        stop = max(at + 4 for at, kind in pool.items() if kind != BYTES)
    return stop


def carve(image, entries, pointers, table_start):
    """Cut [base, table_start) into pieces, in order.

    Returns the rows, the entries and pointers found on the way, and each explored piece with its end.
    """
    ordered = sorted(entries)
    rows, found_entries, found_pointers, pieces = [], set(), set(), []
    start = image.base
    while start < table_start:
        index = bisect.bisect_right(ordered, start)
        limit = min(ordered[index] if index < len(ordered) else table_start, table_start)
        if start not in entries and not may_start_function(image, start):
            end = data_end(image, start, limit, pointers)
            rows.append([start, end - start, 0, 0, "data"])
            start = end
            continue
        piece = explore(image, start, limit, entries, pointers)
        found_entries |= piece.calls | piece.tails
        found_pointers |= piece.pointers
        end = max(piece.visited) + 4
        end = data_after(image, piece, end, limit, pointers)
        pieces.append((piece, end))
        rows.append([start, end - start, code_end(piece, end) - start, 0, "func"])
        # zero and nop words that nothing reads or reaches are padding
        pad = end
        while pad < limit and image.word(pad) in (0, arm_scan.NOP) and pad not in pointers and pad not in piece.data:
            pad += 4
        if pad != end:
            rows.append([end, pad - end, 0, 0, "pad"])
        start = pad
    return rows, found_entries, found_pointers, pieces


def call_targets(image):
    """Targets of every word that reads as an unconditional BL, instruction or not."""
    found = set()
    for i in range((image.text_end - image.base) // 4):
        if image.words[i] >> 24 == 0xEB:
            target = arm_scan.branch_target(image.words[i], image.base + 4 * i)[0]
            if image.in_text(target):
                found.add(target)
    return found


def analyze(image):
    """The table's rows for an image."""
    table_start, table_end, initialisers = find_init_array(image)
    pointers = data_pointers(image)
    # Start from as many sure entries as possible: what is decided while the limits are loose stays decided.
    frames = {t for t in pointers | call_targets(image) if t < table_start and arm_scan.is_push_lr(image.word(t))}
    entries = {image.base, *initialisers, *frames}
    while True:
        rows, found_entries, found_pointers, pieces = carve(image, entries, pointers, table_start)
        found_entries |= split_functions(image, pieces, pointers)
        found_entries = {t for t in found_entries if image.in_text(t) and t < table_start}
        if found_entries <= entries and found_pointers <= pointers:
            break
        entries |= found_entries
        pointers |= found_pointers
    if table_start < table_end:
        rows.append([table_start, table_end - table_start, 0, 0, "data"])
    if table_end < image.text_end:
        rows.append([table_end, image.text_end - table_end, 0, 0, "data"])
    return rows


def apply_overrides(rows, overrides, text_end):
    """Manual corrections: (address, action, reason), action being func, data, pad or merge.

    func, data and pad start a piece of that kind at the address (or retype the one there); merge joins the
    piece at the address to the one before it.
    """
    starts = {row[0]: list(row) for row in rows}
    for address, action, reason in overrides:
        if action not in ("func", "data", "pad", "merge") or not reason.strip():
            raise ValueError("bad override at %#x: it needs an action and a reason" % address)
        order = sorted(starts)
        if not order[0] <= address < text_end or address & 1:
            raise ValueError("override outside .text: %#x" % address)
        index = bisect.bisect_right(order, address) - 1
        row = starts[order[index]]
        if action == "merge":
            if row[0] != address or index == 0:
                raise ValueError("nothing to merge at %#x" % address)
            before = starts[order[index - 1]]
            if before[4] == "func":
                before[2] = before[1] + row[2]
            before[1] += row[1]
            del starts[address]
            continue
        if row[0] != address:
            size = row[0] + row[1] - address
            row[1] = address - row[0]
            row[2] = min(row[2], row[1])
            row = [address, size, size, 0, action]
            starts[address] = row
        row[4] = action
        row[2] = (row[2] or row[1]) if action == "func" else 0
    return [starts[a] for a in sorted(starts)]


def read_overrides(path):
    if not path.exists():
        return []
    with path.open(newline="") as f:
        return [(int(r["address"], 16), r["action"], r["reason"]) for r in csv.DictReader(f)]


def render(rows, group_of=()):
    out = io.StringIO()
    writer = csv.writer(out, lineterminator="\n")
    writer.writerow(FIELDS)
    group_of = dict(group_of)
    writer.writerows(["%08x" % a, size, code, thumb, kind, group_of.get(a, "")] for a, size, code, thumb, kind in rows)
    return out.getvalue()


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true", help="compare with the table on disk")
    args = parser.parse_args(argv)
    if not CODE.exists():
        print("%s is missing: run tools/extract_code.py first" % CODE.relative_to(ROOT), file=sys.stderr)
        return 77 if args.check else 1
    config = json.loads(VERSIONS.read_text())["us"]
    code = CODE.read_bytes()
    if hashlib.sha256(code).hexdigest() != config["code_bin"]["sha256"]:
        print("code.bin is not the supported version", file=sys.stderr)
        return 1
    segments = {name: [int(v, 16) for v in bounds] for name, bounds in config["segments"].items()}
    image = Image(code, segments)
    rows = apply_overrides(analyze(image), read_overrides(OVERRIDES), image.text_end)
    libraries = json.loads(LIBRARIES.read_text())["libraries"]
    text = render(rows, groups.classify(code, segments, rows, libraries, groups.load_config()))
    funcs = [r for r in rows if r[4] == "func"]
    summary = "%d rows: %d func (%d bytes of code), %d pad, %d data" % (
        len(rows),
        len(funcs),
        sum(r[2] for r in funcs),
        sum(r[4] == "pad" for r in rows),
        sum(r[4] == "data" for r in rows),
    )
    if args.check:
        old = TABLE.read_text() if TABLE.exists() else ""
        if old != text:
            diff = difflib.unified_diff(old.splitlines(), text.splitlines(), "on disk", "generated", lineterm="", n=1)
            print("\n".join(list(diff)[:40]))
            print("%s differs from the generator's output" % TABLE.relative_to(ROOT), file=sys.stderr)
            return 1
        print(summary)
        return 0
    TABLE.parent.mkdir(parents=True, exist_ok=True)
    TABLE.write_text(text, newline="\n")
    print(summary)
    return 0


if __name__ == "__main__":
    sys.exit(main())
