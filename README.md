# Resident Evil: The Mercenaries 3D

A WIP matching decompilation of *Resident Evil: The Mercenaries 3D* for the Nintendo 3DS. The goal
is source code that compiles to the same bytes as the original game.

**Supported version:** USA, 1.0 (`CTR-P-ABME`)

This repository contains no game files. You need your own decrypted copy of the game.

## Extracting the code

You need Python 3, with no extra packages, and a decrypted `.3ds`, `.cci`, `.cxi` or `.cia` of the supported
version. From the root of the repository, run:

```bash
python3 tools/extract_code.py "<your dump>.3ds"
```

This checks the dump and writes `code.bin` and `exheader.bin` to `orig/us/`, which git ignores. An encrypted,
damaged or unknown dump is rejected and nothing is written.

## Legal

This project is not affiliated with or endorsed by Capcom or Nintendo.

The project's own work is released under [CC0 1.0](LICENSE); the game itself is not covered.
