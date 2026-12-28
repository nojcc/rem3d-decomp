# The executable

USA 1.0. `code.bin` loads at `0x100000`.

| section | range |
|---|---|
| `.text` | `0x100000`-`0x8111AC` |
| `.rodata` | `0x812000`-`0x8A9EE4` |
| `.data` | `0x8AA000`-`0x8D59E0` |
| `.bss` | `0x8D59E0`-`0x92D9FC` |

The image is one link of two programs on a shared engine: The Mercenaries (**game** below) and a Resident Evil:
Revelations demo (**demo**).

All of `.text` is ARM. The words shaped like `BLX` with an immediate are bytes of literal pools and strings, and
there are no interworking veneers.

```bash
python3 tools/ownership.py               # the evidence below; exit 1 if the ranges contradict it
python3 tools/ownership.py --functions   # every function and its library, as CSV
```

## Link order

The compiler (`--split_sections`) puts each function in a section of its own, and the linker orders those sections
by section name, in ASCII. Sections with the same name keep their input order. A name starts with:

| section | holds |
|---|---|
| `.text` and other names before `i.` | hand-written assembly |
| `i.<Func<n>>` | helpers armcc generates, such as a default constructor made from a default argument; `n` starts again in each file |
| `i.<symbol>` | functions, inline ones included |
| `i.__sti___<n>_<file>_cpp` | static initialisers (`n` is the length of `<file>_cpp`) |
| `t.<symbol>` | instances of templates and members of class templates |

So the `i.` sections run: the generated helpers (`<` sorts before `_`, so they lie between the assembly and the first
`_Z` name; `<Func10>` comes before `<Func1>`), then C++ (`_Z<length>...`, `_ZN...`, `_ZNK...`, `_ZNSt`, `_ZSt`, thunks `_ZT`, `_Z<operator>`),
then C names beginning `__`, then lower-case C names; the templates follow in the same order among themselves.
So even a function without a name shows whether it is a const member: `tools/checks/link_order.py` compares a
`FUN_<address>` or `vf<offset>` as far as that.
Digits compare as characters: `_ZN10...` comes before `_ZN2nn...`, which comes before `_ZN30...`.

**How well it holds.** For the engine's classes, `getDTI` and the DTI factory have fully known names, save for a
namespace that a few registrations leave out:

| order by | `getDTI` (641) neighbours in order | longest ordered chain |
|---|---|---|
| mangled name, ASCII | 99.7% | 99.4% |
| each name's length as a number, then the name | 86.7% | 53.5% |
| class name alone | 75.3% | 13.4% |
| order of the static initialisers (link input) | 72.5% | 16.2% |

The factories give the same figures within two points. The two breaks are such registrations (`BlendState` and
its neighbours). C names obey the same rule: zlib's public names appear in ASCII order in both of its copies.

**Static initialisers** do not follow ASCII order of their section names. They are ordered by the length of the
source file's stem as a number (3 up to 34), then by the stem. The reason is not known. The `.init_array` table
(`0x8101C8`) keeps the order of the objects instead. `tools/checks/link_order.py` holds the
names of the initialisers in `symbols/data.csv` to this order.

### What the order says about unknown names

A function between two known neighbours has a mangled name that sorts between theirs. For example:

- `BlendState`, `SamplerState`, `Draw` and `Language` lie between the members of `nCec::MessageID` and
  `nHID::CameraParam`. So they are in one namespace of four characters that sorts after `nCec` and before `nHID`.
  Among themselves they are in the order of `10BlendState`, `12SamplerState`, `4Draw`, `8Language`.
- Inside a namespace, names go by their length written in digits, then by the name. A function between two classes
  whose lengths are both 12 belongs to a name of length 12 between them (or to a nested name of the first).
- Nothing about the order of source files can be read from `i.` or `t.` sections: it is lost in the sort.

## The two programs

Each class registration carries a word at `+0x20`, the constructor's last argument: 1 in the game (1,176
classes), 2 in the demo (659), 0 in the engine (648). All 4,919 `getDTI` and factory functions found lie on the
side their registration says. No function of one program branches into the other (38,803 branches leave a
function of either).

Both define classes such as `uPlayer`, with different sizes. Their symbols differ in the outermost name, so the
linker treats them as unrelated; they are not a separately placed block, as each sits where its names sort:

| program | sorts between | so its outermost name has |
|---|---|---|
| demo | names of 30 or more characters and `nAI` | 3 characters, before `nAI` |
| game | `cWind` and `nDraw` | 5 characters, between those two |

Both register some template classes with the same text, over types in `app::game::chara`, `app::game::unit` and
`app::game::mission`, so the text of a name does not show how one of the two was renamed. The names themselves are
not in the executable. Within a program the order is consistent with one namespace per module (`unit`, `chara`,
`mission`, ...). Of the 473 classes in both programs, 472 have their `getDTI` in the same relative order in both,
and much of the two programs' code pairs up function by function by size.

## What lives where

The ranges are in `config/us/libraries.json`. **game** and **demo** are certain apart from a few functions at an
edge; the other confidences are given per row.

| range | owner | confidence | how the edges are known |
|---|---|---|---|
| `100000`-`10004C` | runtime: entry and `.bss` clear | high | the code |
| `10004C`-`100590` | hand-written VFP routines | unassigned | engine or SDK is not known |
| `100590`-`103EF0` | C runtime (`armlib`) | medium | `memcpy`, `printf`, `__aeabi_*` helpers |
| `103EF0`-`123DD0` | Mobiclip, assembly | medium | SIMD and computed jumps; C++ starts at the upper edge |
| `123DD0`-`3200AC` | engine, `_Z<length>`, `_ZN10`-`_ZN29` | high | name order; `_ZN2mw` follows |
| `3200AC`-`320124` | Mobiclip C++ (`mw`) | medium | calls into the Mobiclip C code |
| `320124`-`329FF8` | SDK (`nn`, before `nex`) | high | service names, system calls |
| `329FF8`-`3A1A20` | NEX (`nn::nex`) | high, edges medium | name order after `nn::ndm`; protocol strings |
| `3A1A20`-`3B6138` | SDK (`nn`, after `nex`) | high, edges medium | service names (`nwm::UDS`, `frd:u`, `soc:U`) |
| `3B6138`-`3B710C` | engine, `_ZN30`-`_ZN34` | medium | registered classes of those lengths |
| `3B710C`-`46631C` | demo | high | tags, closed call graph, sizes that mirror the game's |
| `46631C`-`4945A0` | engine, `_ZN3nAI`-`_ZN5cWind` | high | name order |
| `4945A0`-`5F2320` | game | high | as for the demo |
| `5F2320`-`6D5BFC` | engine, `_ZN5nDraw` on, `_ZNK10`-`_ZNK29` | high | name order |
| `6D5BFC`-`6D5F50` | SDK and Mobiclip `const` members | low | callers |
| `6D5F50`-`6DABC4` | NEX `const` members | medium | callers |
| `6DAC0C`-`6DADE4` | SDK `const` members | low | callers |
| `6DADE4`-`6DAF08` | engine, `_ZNK30`-`_ZNK34` | medium | registered classes |
| `6DAF08`-`6EF610` | demo, `const` members | high | tags, name order |
| `6EF610`-`6F1304` | engine, `_ZNK3nAI`-`_ZNK5cWind` | high | name order |
| `6F1304`-`715DE8` | game, `const` members | high | tags, name order |
| `715DE8`-`720B1C` | engine, `_ZNK5nDraw`-`_ZNK9` | high | name order |
| `720B1C`-`72E99C` | C++ library, thunks, operators | unassigned | `_ZNSt` to `_Zn`; several owners |
| `72E99C`-`78F46C` | static initialisers | per function | `--functions` gives each by the classes it registers |
| `78F46C`-`7AED50` | C functions | zlib high, rest unassigned | names of all libraries interleave |
| `7AED50`-`7D0574` | engine templates | low | callers |
| `7D0574`-`7D0A78` | SDK templates | low | callers |
| `7D0A78`-`7D4730`, `7DBE40`-`7EA1D8` | NEX templates | medium | called by NEX only |
| `7D5FE8`-`7D9C58`, `7FCD84`-`7FD200` | demo templates | high | tags, sizes that mirror the game's |
| `7F5480`-`7FA050`, `7FD200`-`7FD7A8` | game templates | high | as for the demo |
| `7FD7A8`-`810188` | later templates, program start, `main`, SDK support, C runtime | unassigned | no order found |
| `810188`-`8101C8` | runtime: calls the static initialisers | high | the code |

Within the C functions:

- **zlib**, two copies: one with its public names unchanged (used by the engine) and one whose public names
  differ and sort later, as with a prefix (used by NEX). Both are found from their callers, their error strings and
  each other: the `static` functions, which have the same name in both, sit in pairs. The first is zlib 1.2.1 and
  the second 1.2.3; `src/zlib` has both, without their inflate sources yet: `inflate`, `inflateInit_`,
  `inflateInit2_`, `inflateEnd`, `updatewindow`, `inflate_table` and `inflate_fast` of each copy, and 1.2.3's
  `inflateReset`, are not built from source. A few of their functions lie outside the runs of the others, where the
  linker moved a tail caller next to what it calls (`zcalloc` and `zcfree` beside `malloc` and `free`).
- **Mobiclip** C functions, `7A13E8`-`7A259C`: called by the `mw` wrappers and the movie player (medium).
- The rest is SDK, runtime and other C code that is not told apart.

About 4% of `.text` is left without an owner.

## Groups

The last column of the function table, `group`, says what each function is: the project's own code, the demo's, or a
third party's. [tools/groups.py](../tools/groups.py) works it out from the executable, the ranges above and
`config/us/groups.json`, which holds every library range and exception with its reason.
`python3 tools/groups.py --why <address>` shows how the two programs reach a function.

| group | holds | functions | code bytes |
|---|---|---|---|
| `main` | the main game and the engine | 23,306 | 5,123,992 |
| `uncertain` | neither shown to be the demo's nor a library's | 205 | 25,776 |
| `startup` | demo code that runs while the main game starts | 83 | 9,404 |
| `demo_init` | static initialisers of the demo's files | 232 | 102,140 |
| `demo` | code only the demo reaches | 6,296 | 782,104 |
| `sdk` | Nintendo's SDK and the graphics driver | 1,381 | 258,192 |
| `nex` | NEX | 3,266 | 604,776 |
| `mobiclip` | Mobiclip | 917 | 144,328 |
| `runtime` | the C and C++ runtime | 331 | 50,152 |
| `zlib` | zlib, both copies | 60 | 57,684 |

A function of a library is in that library's group, unless the evidence is only a guess; then it is judged by who
reaches it, and is `uncertain` unless only the demo does.

### Libraries

| evidence | used for | confidence |
|---|---|---|
| link order, service names, system calls, protocol and error strings | the `nn`, `nn::nex` and C++ library bands | high |
| callers, strings, globals and hardware use, read range by range | the assembly and C areas, the Moflex demuxer | medium |
| who refers to the function, where no range says | thunks, templates, static initialisers, strays in engine bands | medium |
| the public sources build to the same bytes | most of zlib | proven |

- The weakest large block is the graphics driver (`725BE8`-`72E99C` and parts of the C functions): that it is
  Nintendo's and not Capcom's rests on its callers, on its globals and on Capcom's code being C++.
- A template that only Capcom code refers to stays with the engine or a program, even if its body comes from a
  library's header: without names the two cannot be told apart. So the libraries are, if anything, too small.
- The engine bands were not searched through for further libraries.
- The entry and the `.bss` clear (`100000`-`10004C`), which `libraries.json` gives the runtime, are `main`: no range
  of `groups.json` covers them.

### The demo

A graph holds the branches and literals of every function, the pointers in the data and the class registrations.
The game is followed from the program's entry and its initialisers, the demo from its initialisers and from
`sBHRSkeletonMain`, which only the restart callback makes. The callback itself is cut. A lookup by name or id
returns only classes of tag 0 or of the running program, so each program also reaches every class it could look up.

- `demo`: the demo reaches it and the game does not. Every way found from a name, an id or a file extension to a
  class tests the tag, and no branch leads from one program into the other. Not examined: a walk of the class tree
  of a shape the search does not know, and a demo callback left in an engine object when the demo restarts the game.
- `startup`: the constructor of `sResource` (`0x6A5E60`) calls the factory of every resource class, whatever its
  tag, and the demo's initialisers construct static objects. The factories run for certain; which virtual functions
  run on the objects is read from the code (medium).
- `demo_init`: an initialiser is the demo's if it registers a class tagged 2, or if `groups.json` lists it with a
  reason. A range alone never makes it one.
- `uncertain` also holds what neither program reaches, and engine classes' functions that only demo code refers to,
  as the game could make those classes by name.

## Libraries' compiler

| code | evidence | compiler |
|---|---|---|
| zlib, both copies | the functions built from `src/zlib` match (no inflate sources yet) | RVCT 4.0, `-O3 -Otime`, C90; for NEX's `adler32` no 4.1 build does |
| SDK | service call wrappers such as `0x3206D4` match | RVCT 4.0 |
| Mobiclip | the allocator helpers from `0x7A17BC` match | RVCT 4.0 |
| NEX C++ | nothing matched that separates versions | probably 4.0, as its zlib |
| C runtime | prebuilt by ARM | not testable |
