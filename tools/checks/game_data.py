#!/usr/bin/env python3
"""game_data.py: nothing from the game, no binary and no local path is committed.

Checks every file git tracks or would add: by its path (game files, build output, compilers, binaries) and by its
content (binary data, long byte arrays or encoded blobs, a home directory's path).
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import repo_files  # noqa: E402

FOLDERS = ("orig", "tools_cache", "build", "exefs", "romfs")
SUFFIXES = (
    ".3ds .cci .cxi .cfa .cia .app .bin .code .cro .crr .crs .arc .exe .dll .lib .a .o .obj .elf .axf .zip .7z .rar"
    " .png .jpg .wav .bcstm .bcwav .moflex .arz .tex .mod"
).split()
CONTENT = (
    ("a byte array", re.compile(r"(?:\b0x[0-9a-fA-F]{2}\s*,\s*){32}|(?:\\x[0-9a-fA-F]{2}){32}")),
    ("a word array", re.compile(r"(?:\b0x[0-9a-fA-F]{8}\s*,\s*){16}")),
    ("an encoded blob", re.compile(r"[0-9a-fA-F]{200}|[A-Za-z0-9+/]{400}")),
    ("a home directory's path", re.compile(r"/(?:Users|home)/[A-Za-z0-9_.-]+/|[A-Za-z]:\\+Users\\")),
)


def problems(rel, data):
    """What is wrong with one file: its path relative to the root and its bytes."""
    path = Path(rel)
    out = []
    if path.parts[0] in FOLDERS or path.suffix.lower() in SUFFIXES:
        out.append("%s: a game file, build output or binary by its path" % rel)
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        text = None
    if text is None or "\0" in text:
        return out + ["%s: binary content" % rel]
    for what, pattern in CONTENT:
        m = pattern.search(text)
        if m:
            out.append("%s:%d: %s" % (rel, text.count("\n", 0, m.start()) + 1, what))
    return out


def main():
    root = Path(repo_files.ROOT)
    # orig and tools_cache may be links into another checkout: links are not files of the project.
    files = [f for f in repo_files.files() if not (root / f).is_symlink()]
    found = [p for f in files for p in problems(f, (root / f).read_bytes())]
    if found:
        print("\n".join(found))
        return 1
    print("game_data: %d files clean" % len(files))
    return 0


if __name__ == "__main__":
    sys.exit(main())
