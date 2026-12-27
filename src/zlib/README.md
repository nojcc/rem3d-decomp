# zlib

The executable links two copies of [zlib](https://zlib.net/fossils/) by Jean-loup Gailly and Mark Adler, under the
licence in each `zlib.h`. These are files of the releases that linked functions come from; not all of them yet.

| folder | release | used by | sha256 of the release's `.tar.gz` |
| --- | --- | --- | --- |
| `1.2.1` | zlib 1.2.1 | the engine | `94ded52040ee9dd1c70cc3b9f01da283803c28c1194a5a40659e8cf7545990e3` |

The files are unchanged.

The inflate sources (`inflate.c`, `inftrees.c`, `inffast.c` and the headers that only they use) are not included
yet. So these linked functions are not built from source: `inflate`, `inflateInit_`, `inflateInit2_`, `inflateEnd`,
`updatewindow`, `inflate_table` and `inflate_fast`.

They are compiled as C90 (`config/us/libraries.json`). Functions that the game's linker removed are listed there
under `unused`. The `static` functions and data are named for their file in `symbols/data.csv`.
