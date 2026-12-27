#!/usr/bin/env python3
"""words_off.py: how many words a compiled function is from the original's.

    python3 tools/words_off.py OBJECT SYMBOL [ADDRESS] [--table FILE]

ADDRESS defaults to the symbol's. The words are aligned with difflib; relocated words compare by opcode only, and
so does a branch that leaves the function.
"""

import argparse
import difflib
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elf import STT_FUNC, Elf  # noqa: E402
from project import BuildError, Project  # noqa: E402

from symbols import Names  # noqa: E402


def tokens(code, relocated):
    """One token for each word. relocated: the offsets the compiled object relocates."""
    out = []
    for i, (w,) in enumerate(struct.iter_unpack("<I", code[: len(code) & ~3])):
        off = 4 * i
        branch = (w & 0x0E000000) == 0x0A000000 and (w >> 28) != 0xF
        target = off + 8 + 4 * ((w & 0xFFFFFF) - ((w & 0x800000) << 1))
        if branch and (off in relocated or not 0 <= target < len(code)):
            out.append("branch %02x" % (w >> 24))
        elif off in relocated:
            out.append("relocated")
        else:
            out.append("%08x" % w)
    return out


def count(a, b):
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in matcher.get_opcodes() if op != "equal")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("object")
    ap.add_argument("symbol")
    ap.add_argument("address", nargs="?", type=lambda a: int(a, 16))
    ap.add_argument("--table", help="function table (default config/us/functions.csv)")
    args = ap.parse_args()
    project = Project(Path(__file__).resolve().parent.parent, args.table)
    address = args.address or Names(project.root).lookup(args.symbol)
    entry = project.functions().get(address)
    if entry is None:
        raise BuildError("%s: no function in the table at its address" % args.symbol)
    elf = Elf.load(args.object)
    found = [y for y in elf.symbols() if y["name"] == args.symbol and y["type"] == STT_FUNC and y["shndx"]]
    if not found:
        raise BuildError("%s: no function %s" % (args.object, args.symbol))
    index = found[0]["shndx"]
    relocated = {off for off, _type, _sym in elf.relocations().get(index, [])}
    offset = address - project.base
    game = tokens(project.original()[offset : offset + entry["size"]], relocated)
    built = tokens(elf.data(index), relocated)
    print("%s: %d words, %d off (original %d)" % (args.symbol, len(built), count(game, built), len(game)))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
