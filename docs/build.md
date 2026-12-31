# Building

`python3 compile.py` compiles `src/`, puts each function at its original address, takes every other byte from your
`orig/us/code.bin` and checks that the result is the original executable. `--objects` only compiles and checks names
and sizes, without the game; `--clean` removes `build/us`; `--no-check` leaves a mismatching image to look at.

## What you need

- Docker. Without `wibo` on your `PATH`, the scripts run themselves in the `rem3d-build` image (`docker/`).
- `orig/us/code.bin` (see the README).
- The compiler, in `tools_cache/armcc/<version>/<build>/` with its `bin/armcc.exe` and `include/`. It is not part of
  this repository. `config/us/libraries.json` pins the hash of each executable.

## Configuration

| File | Contents |
| --- | --- |
| `config/versions.json` | the executable's segments, size and hashes |
| `config/us/libraries.json` | the source folder of each library, its compiler and flags |
| `config/us/functions.csv` | every function: `address,size,code,thumb,kind` |
| `symbols/functions.csv` | `vaddr,name,mangled` |
| `symbols/data.csv` | `vaddr,name,unit`; `unit` (a source path without suffix) limits a row to one file |
| `config/us/matched.csv` | the matched functions, so that none is lost |
| `config/us/unmatched.csv` | the functions with source that does not match yet |
| `config/us/call_graph.csv` | the calls between the functions, for the site |

To use another compiler or other flags, edit `default` in `libraries.json`, or give one library its own
`compiler` or `flags`.

## Names

The rows of the two tables in `symbols/`, of `matched.csv` and of `unmatched.csv` are sorted by address, and nothing is in them twice.
git merges these files line by line (`.gitattributes`), so branches that add rows do not conflict.

A real name must also fit the order in which the linker put the functions ([Link order](executable.md#link-order)):
`tools/checks/link_order.py` reports two names that cannot both be right. A name it rejects is a wrong one, so the
function goes back to `FUN_<address>`. The script says what it cannot judge.

A function goes to the address of its name: its symbol (the mangled name for C++) in `symbols/functions.csv`, or
`FUN_<address>`, also as a C++ function or member. Data is found the same way, with `DAT_<address>` and
`symbols/data.csv`. armcc names a helper it generates `<Func1>`, `<Func2>` and so on, anew in every file (the default
constructor that `new T[n]` needs when `T`'s constructor only has default arguments, say), so such a row's mangled
name carries its file: `<Func1>@src/game/cFlowStateManager`. The number is the one the compile without
`NON_MATCHING` gives, and it can change when the file changes; the build fails if a row's helper is gone. A file's
`.data`, `.bss` or `.constdata` section is placed where its named objects say, and they
must agree; a section without named objects can be named by its section name with a unit. Every reference from
placed code or data must end at a named address, so a wrong call or a wrong global changes bytes and fails. A
table of strings is the exception: the linker merged string literals one at a time, so a placed pointer to one takes
the original's address once the string there is the same.

A file's static constructor (`__sti___...`) needs a name too; its entry in the constructor table is found in your
`code.bin`.

A vtable is given the address of its `_ZTV...` name in `symbols/data.csv` (two words before its first slot) but is not
written: the original linker zeroed the slots of the virtual functions nothing calls. Every slot the original kept is
checked against the address of the function the compiled vtable has there, when that function has one. The compiled
table must also have as many slots as the original's, found by its `_ZTV` row or by the class's destructors,
`getDTI` or factory; a table ends where the next one begins or at a word that is no function, and a table whose end that
does not settle is not compared (`tools/vtables.py`).

A registration's vtable is one that a static initialiser stores after calling `MtDTI`'s constructor. The function in
its first slot is named as that class's `MyDTI` destructor, and such a name is nowhere else.

Code under `#ifdef NON_MATCHING` is compiled with its file but never placed or counted. Its functions are listed in
`config/us/unmatched.csv`, which `tools/checks/matched_kept.py --write` writes along with `matched.csv`; the build check
fails if either is out of date.

## Functions the original does not have

A function without an address is compared with nothing, so it could be one that the original does not have. The build
lists each such case that nothing else accounts for (`build/us/unplaced.json`), and
`tools/checks/absent_functions.py`, part of `tools/check.py`, fails on every one that `config/us/exceptions.json` does
not list under `absent-functions`: a body where the original has `__cxa_pure_virtual` or zero, an override where the
original has the same function as other classes, a vtable that cannot be found, a copy of an inline function that only
`NON_MATCHING` code keeps, and so on. The script describes the kinds and what it cannot see.

## Functions linked from another file

The original linker kept one copy of an inline function. If that copy came from a file that is not built from source
yet, it loads from that file's constant table, while the copy we compile loads from ours. Such a function is named,
by its symbol, in the `elsewhere` list of `config/us/libraries.json`, and has its address in
`symbols/functions.csv`. Calls then go to the original's code. It is neither written nor counted as matched.

Every copy we compile is still compared with the original, and must have its size and its words. The only
differences allowed are the word that holds the address of the file's own constants, and the offset of an `ldr` or
`ldrd` from that address, where the bytes loaded are the original's. The address may be used for nothing else, and
calls and other references must lead where the original's do. A function that returns the address is refused
however it returns. The list takes inline functions that some file defines.

An `ldrd` reaches only 255 bytes into a table. A copy that loads from its file's constants at a higher offset may
load the same two words with two `ldr` in its place. Each such pair is read as the `ldrd` it stands for, and the copy
must be the original's in everything else. Another copy must have the `ldrd`s. The build prints how many copies it
accepted this way.

When the file that the original copy came from is built, remove the name: the function is then placed and counted as
any other.

## Linker

GNU ld links the objects. Two things the original linker did are applied afterwards (`tools/armlink.py`):

- a branch to the next instruction is `mov r0, r0`, whether it is conditional or not;
- a `bl` to a function of one instruction and `bx lr` is that instruction, and a `bl` to a function that is only
  `bx lr` or `mov pc, lr` is `mov r0, r0`. One instruction and `mov pc, lr` is still called.

A compiled function without an address is left out if it is unused: an inline copy, a destructor whose other
variant is placed, or a one-instruction function that only placed `bl`s call. A third-party library also has
functions that the original linker removed; its `unused` list in `libraries.json` names them.

Of the copies of a COMDAT group (an inline function, say) one is linked, the first in path order, and every other
must be the same: the same bytes and the same references. A function with several copies is counted in one unit:

1. one of the library whose ranges hold its address,
2. then the one named after its class (`MtObject` for `MtObject::vf0C`),
3. then the one that `config/us/matched.csv` already has, so that a new file does not take it over,
4. then the first in path order.

`tools/progress.py` counts a function for the library that owns its address, and for its unit's library only where
no range holds it.

The headline of the site and the README's badges count the table's groups `main`, `uncertain` and `startup` only
([executable.md](executable.md#groups)); `tools/progress.py` also prints every group.

## The site

`site/` is the project's site, <https://nojcc.github.io/rem3d-decomp/>. `tools/site/export.py` writes its data and the
README's two badges from the tables in `config/us/` and their git history: names, addresses, sizes and calls, and
nothing else from the game. `config/us/call_graph.csv` holds the calls that the machine code names, so no virtual
call; `python3 tools/call_graph.py` writes it from your `code.bin`, and it changes only when `functions.csv` does.

With Node 22 or later, and `npx playwright install chromium` once for the tests:

```bash
python3 tools/site/export.py           # the data; run it again when the tables change
cd site
npm ci
npm run dev                            # the site while you edit it
npm run check                          # format, lint, types, tests, the build and its tests in a browser
npm run preview                        # the built site, at http://127.0.0.1:4173/rem3d-decomp/
```

The goals and their counts on the front page come from Linear, read when the site is built with the key in
`LINEAR_API_KEY` or in a `.env` file at the root. Without a key the published ones stay. On every push to
`main` and every six hours, `.github/workflows/pages.yml` does all this and publishes the site; `pr.yml` checks pull
requests.

## Checks

```bash
python3 tools/check.py                # every check: formatting and lint, the source checks, tests, build, classes, link order
python3 tools/check.py --fix          # apply the formatters and sort the tables first
python3 tools/progress.py             # matched code bytes
python3 tools/check.py --only classes  # sizes and parents against the registrations
python3 tools/checks/matched_kept.py --write   # after matching new functions
python3 tools/words_off.py build/us/obj/src/....o <symbol>   # how far a function is from the original
```

A row of `symbols/functions.csv` whose mangled name is wrong places nothing, so after the build the rows are compared
with the objects (`tools/checks/symbol_names.py`): a row for a compiled function, or for a member of a compiled class,
must give a name that some compiled file defines or refers to.

The build passes only if each placed function has the original's size and bytes, each piece of data its bytes, and
the whole image the hash in `config/versions.json`. The tests build a made-up program as their "original", so they
need the compiler but nothing from the game.
