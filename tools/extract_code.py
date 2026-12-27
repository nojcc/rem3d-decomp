#!/usr/bin/env python3
"""extract_code.py: pull the executable out of a decrypted dump of the game.

Reads a decrypted cartridge image (.3ds / .cci), a bare NCCH (.cxi) or a decrypted .cia, checks the hashes
stored in it, and compares the executable with config/versions.json. Only a known version is written:

  <outdir>/code.bin      the ExeFS .code, decompressed: the image as it sits in memory from its .text address
  <outdir>/exheader.bin  the 0x400-byte extended header

No decryption is done here. Dump the game decrypted (GodMode9 can do it).

Usage:
  python3 tools/extract_code.py <dump> [outdir]      extract; outdir defaults to orig/us
  python3 tools/extract_code.py --identify <dump>    print what the dump is and write nothing
  python3 tools/extract_code.py --list-romfs <dump>  print the size and path of every RomFS file

Exit codes: 0 success, 1 a bad dump or an unknown version.
"""

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ROOT / "config" / "versions.json"
MEDIA_UNIT = 0x200
PAGE = 0x1000
NONE = 0xFFFFFFFF


class DumpError(Exception):
    """The dump is encrypted, damaged or not a 3DS game."""


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u64(b, o):
    return struct.unpack_from("<Q", b, o)[0]


def align(x, a):
    return (x + a - 1) // a * a


def read_at(f, offset, size):
    f.seek(offset)
    data = f.read(size)
    if len(data) != size:
        raise DumpError("the dump ends early: 0x%x bytes wanted at 0x%x" % (size, offset))
    return data


def check_hash(what, data, stored):
    if hashlib.sha256(data).digest() != stored:
        raise DumpError("%s does not match its stored hash: the dump is damaged or encrypted" % what)


def blz_decompress(data):
    """Undo the backward LZSS (BLZ) used for .code.

    The last 8 bytes are a u24 size of the compressed tail, a u8 size of the footer and a u32 with the bytes
    decompression adds. Decoding runs from the end to the start. A set flag bit is a copy of length and distance,
    a clear one is a literal.
    """
    size = len(data)
    if size < 8:
        raise DumpError(".code is too short to be compressed")
    added = u32(data, size - 4)
    tail = u32(data, size - 8) & 0xFFFFFF
    footer = data[size - 5]
    if added == 0 or not 8 <= footer <= tail <= size:
        raise DumpError(".code has no valid compression footer")
    buf = bytearray(data) + bytearray(added)
    src = size - footer
    dst = len(buf)
    stop = size - tail
    mask = flags = 0
    try:
        while dst > stop:
            mask >>= 1
            if mask == 0:
                src -= 1
                flags = buf[src]
                mask = 0x80
            if flags & mask:
                src -= 2
                pair = buf[src + 1] << 8 | buf[src]
                distance = (pair & 0xFFF) + 3
                for _ in range((pair >> 12) + 3):
                    dst -= 1
                    buf[dst] = buf[dst + distance]
            else:
                src -= 1
                dst -= 1
                buf[dst] = buf[src]
            if src < stop:
                raise DumpError(".code does not decompress: it reads past its start")
    except IndexError:
        raise DumpError(".code does not decompress: a copy starts outside the image") from None
    if dst != stop:
        raise DumpError(".code does not decompress: it writes past its start")
    return bytes(buf)


def find_ncch(f):
    """The offset of the game's NCCH: partition 0 of a cartridge image, content 0 of a CIA."""
    header = read_at(f, 0, 0x200)
    if header[0x100:0x104] == b"NCSD":
        return u32(header, 0x120) * MEDIA_UNIT
    if header[0x100:0x104] == b"NCCH":
        return 0
    # CIA: the header, certificate chain, ticket, TMD and content, each aligned to 64 bytes.
    sizes = [u32(header, 0), u32(header, 8), u32(header, 12), u32(header, 16)]
    if sizes[0] != 0x2020:
        raise DumpError("not a .3ds, .cci, .cxi or .cia file")
    return sum(align(s, 64) for s in sizes)


def read_exefs(f, base, ncch):
    """The ExeFS's files by name, each checked against its hash."""
    start = base + u32(ncch, 0x1A0) * MEDIA_UNIT
    check_hash("the ExeFS header", read_at(f, start, u32(ncch, 0x1A8) * MEDIA_UNIT), ncch[0x1C0:0x1E0])
    header = read_at(f, start, 0x200)
    files = {}
    for i in range(10):
        name = header[i * 16 : i * 16 + 8].rstrip(b"\0").decode("ascii")
        if name:
            offset, size = struct.unpack_from("<II", header, i * 16 + 8)
            files[name] = read_at(f, start + 0x200 + offset, size)
            check_hash("ExeFS " + name, files[name], header[0xC0 + (9 - i) * 32 : 0xC0 + (10 - i) * 32])
    return files


def segments(exheader):
    """Each segment's exact (start, end). .bss starts where .data ends, not on the next page."""
    out = {}
    for name, at in ((".text", 0x10), (".rodata", 0x20), (".data", 0x30)):
        start, _, size = struct.unpack_from("<III", exheader, at)
        out[name] = (start, start + size)
    bss = out[".data"][1]
    out[".bss"] = (bss, bss + u32(exheader, 0x3C))
    return out


def read_game(f):
    base = find_ncch(f)
    ncch = read_at(f, base, 0x200)
    if ncch[0x100:0x104] != b"NCCH":
        raise DumpError("no NCCH at 0x%x: the dump is encrypted or not a 3DS game" % base)
    if not ncch[0x18F] & 0x04:
        raise DumpError("the NCCH is encrypted: dump the game decrypted")
    exheader = read_at(f, base + 0x200, 0x400)
    check_hash("the extended header", exheader, ncch[0x160:0x180])
    code = read_exefs(f, base, ncch).get(".code")
    if code is None:
        raise DumpError("the ExeFS has no .code")
    if exheader[0x0D] & 1:
        code = blz_decompress(code)
    segs = segments(exheader)
    size = align(segs[".data"][1], PAGE) - segs[".text"][0]  # the image pads each segment to whole pages
    if len(code) != size:
        raise DumpError(".code is 0x%x bytes and the extended header describes 0x%x" % (len(code), size))
    return {
        "title_id": "%016X" % u64(ncch, 0x118),
        "product_code": ncch[0x150:0x160].rstrip(b"\0").decode("ascii"),
        "remaster_version": u16(exheader, 0x0E),
        "segments": segs,
        "exheader": exheader,
        "code": code,
    }


def list_romfs(f):
    """(path, size) of every RomFS file, sorted by path."""
    base = find_ncch(f)
    ncch = read_at(f, base, 0x200)
    if ncch[0x100:0x104] != b"NCCH" or not ncch[0x18F] & 0x04:
        raise DumpError("the dump is encrypted or not a 3DS game")
    if not u32(ncch, 0x1B4):
        return []
    start = base + u32(ncch, 0x1B0) * MEDIA_UNIT
    check_hash("the RomFS header", read_at(f, start, u32(ncch, 0x1B8) * MEDIA_UNIT), ncch[0x1E0:0x200])
    ivfc = read_at(f, start, 0x60)
    # The file system is the last hash level, stored right after the header and master hash.
    level = start + align(0x60 + u32(ivfc, 8), 1 << u32(ivfc, 0x4C))
    header = read_at(f, level, 0x28)
    dirs = read_at(f, level + u32(header, 0x0C), u32(header, 0x10))
    files = read_at(f, level + u32(header, 0x1C), u32(header, 0x20))

    def name(table, at, fixed):
        return table[at + fixed : at + fixed + u32(table, at + fixed - 4)].decode("utf-16-le")

    out = []
    todo = [(0, "")]
    while todo:
        at, path = todo.pop()
        child, file = u32(dirs, at + 8), u32(dirs, at + 12)
        while file != NONE:
            out.append((path + name(files, file, 0x20), u64(files, file + 0x10)))
            file = u32(files, file + 4)
        while child != NONE:
            todo.append((child, path + name(dirs, child, 0x18) + "/"))
            child = u32(dirs, child + 4)
    return sorted(out)


def known_version(game, versions):
    """The key of the version whose identity, layout and hashes all match, or None."""
    for key, v in versions.items():
        same = all(game[k] == v[k] for k in ("title_id", "product_code", "remaster_version"))
        layout = {name: [int(x, 16) for x in v["segments"][name]] for name in v["segments"]}
        same = same and {name: list(s) for name, s in game["segments"].items()} == layout
        for part, field in (("code", "code_bin"), ("exheader", "exheader_bin")):
            same = same and len(game[part]) == int(v[field]["size"], 16)
            same = same and hashlib.sha256(game[part]).hexdigest() == v[field]["sha256"]
        if same:
            return key
    return None


def describe(game):
    print("title %(title_id)s  %(product_code)s  remaster version %(remaster_version)d" % game)
    for name, (start, end) in game["segments"].items():
        print("%-8s 0x%08x-0x%08x" % (name, start, end))
    for part in ("code", "exheader"):
        data = game[part]
        print("%s.bin  0x%x bytes" % (part, len(data)))
        for algorithm in ("md5", "sha1", "sha256"):
            print("  %-6s %s" % (algorithm, hashlib.new(algorithm, data).hexdigest()))


def main():
    ap = argparse.ArgumentParser(description="Extract the executable from a decrypted dump of the game.")
    ap.add_argument("dump", type=Path, help="decrypted .3ds, .cci, .cxi or .cia")
    ap.add_argument("outdir", type=Path, nargs="?", default=ROOT / "orig" / "us", help="default: orig/us")
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--identify", action="store_true", help="print what the dump is and write nothing")
    mode.add_argument("--list-romfs", action="store_true", help="print the size and path of every RomFS file")
    args = ap.parse_args()

    with open(args.dump, "rb") as f:
        if args.list_romfs:
            for path, size in list_romfs(f):
                print("%10d %s" % (size, path))
            return 0
        game = read_game(f)
    versions = json.loads(VERSIONS.read_text(encoding="utf-8")) if VERSIONS.exists() else {}
    key = known_version(game, versions)
    if args.identify or key is None:
        describe(game)
    if key is None:
        print("unknown version: it matches nothing in config/versions.json, so nothing was written", file=sys.stderr)
        return 1
    print("known version: %s (%s %s)" % (key, versions[key]["region"], versions[key]["version"]))
    if not args.identify:
        args.outdir.mkdir(parents=True, exist_ok=True)
        (args.outdir / "code.bin").write_bytes(game["code"])
        (args.outdir / "exheader.bin").write_bytes(game["exheader"])
        print("wrote code.bin and exheader.bin")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (DumpError, OSError) as e:
        sys.exit("error: %s" % e)
