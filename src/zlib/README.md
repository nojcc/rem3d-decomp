# zlib

The executable links two copies of [zlib](https://zlib.net/fossils/) by Jean-loup Gailly and Mark Adler, under the
licence in each `zlib.h`. These are the files of the releases that the linked functions come from.

| folder | release | used by | sha256 of the release's `.tar.gz` |
| --- | --- | --- | --- |
| `1.2.1` | zlib 1.2.1 | the engine | `94ded52040ee9dd1c70cc3b9f01da283803c28c1194a5a40659e8cf7545990e3` |
| `1.2.3` | zlib 1.2.3 | NEX | `1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e` |

Changes from the release:

- `1.2.1/inffast.c` is wrapped in `NON_MATCHING`. The game's `inflate_fast` of this copy (`0x7A07D8`) is what the
  file gives at `-O2`; the rest of the library, and the same code in the other copy, is built at `-O3`. The reason
  is not known.
- `1.2.3/zconf.h` includes `zprefix.h`, which renames everything this copy exports. In the executable these names
  sort as if they had a prefix, which it does not hold: `unk_` stands in for it.

They are compiled as C90 (`config/us/libraries.json`). Functions that the game's linker removed are listed there
under `unused`. The `static` functions and data are named for their file in `symbols/data.csv`, as both copies have
them.
