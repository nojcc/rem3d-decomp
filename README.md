# Resident Evil: The Mercenaries 3D

[![Code](https://img.shields.io/endpoint?url=https%3A%2F%2Fnojcc.github.io%2Frem3d-decomp%2Fbadges%2Fcode.json)](config/us/matched.csv)
[![Functions](https://img.shields.io/endpoint?url=https%3A%2F%2Fnojcc.github.io%2Frem3d-decomp%2Fbadges%2Ffunctions.json)](config/us/matched.csv)

A WIP matching decompilation of *Resident Evil: The Mercenaries 3D* for the Nintendo 3DS. The goal
is source code that compiles to the same bytes as the original game.

**Supported version:** USA, 1.0 (`CTR-P-ABME`)

This repository contains no game files. You need your own decrypted copy of the game.

## Scope

- **Matching:** the main game and Capcom's engine.
- **Excluded:** the *Resident Evil: Revelations* demo and third-party libraries (Nintendo's SDK, NEX, Mobiclip, zlib
  and the compiler runtime), which are in the same executable.

The progress numbers count only what is in scope.

## Extracting the code

You need Python 3, with no extra packages, and a decrypted `.3ds`, `.cci`, `.cxi` or `.cia` of the supported
version. From the root of the repository, run:

```bash
python3 tools/extract_code.py "<your dump>.3ds"
```

This checks the dump and writes `code.bin` and `exheader.bin` to `orig/us/`, which git ignores. An encrypted,
damaged or unknown dump is rejected and nothing is written.

## Building

With Docker, the extracted code and the compiler in `tools_cache/`, `python3 compile.py` rebuilds the executable
from the sources and your `code.bin` and checks that it matches. See [docs/build.md](docs/build.md), and
[docs/style.md](docs/style.md) for how the source is written.

## Legal

This project is not affiliated with or endorsed by Capcom or Nintendo.

The project's own work is released under [CC0 1.0](LICENSE); the game itself is not covered.
