# The function table

`config/us/functions.csv` cuts USA 1.0's `.text` (`0x100000`-`0x8111AC`) into pieces, one row each:
`address` (hex), `size` (up to the next row, so the rows cover `.text` exactly), `code`, `thumb`, `kind`
(`func`, `pad` or `data`) and `group`, empty unless the row is a function. It holds no names.

`group` is one of `main`, `uncertain`, `startup`, `demo_init`, `demo`, `sdk`, `nex`, `mobiclip`, `runtime` and
`zlib`; [executable.md](executable.md#groups) says what they are and how far to trust them.

```bash
python3 tools/gen_functions.py           # rewrite the table
python3 tools/gen_functions.py --check   # exit 1 if it differs (77 without orig/us/code.bin)
```

Only the generator writes the table. It reads `code.bin` and files under `config/` with the standard
library alone and takes under a minute. Corrections it cannot work out go in
`config/us/function_overrides.csv` (`address,action,reason`; the action is `func`, `data`, `pad` or
`merge`), never into the table. There are three, all in library code: two
`merge` where the `nop` was not a tail call, and one `func` that splits two of zlib's functions.

## Method

armlink drops sections nothing uses, so functions follow one another with only their pools between them.
The generator walks `.text` in order: from a function's entry it follows the control flow, and the next
function starts after the last instruction and the pool.

- **Sure entries** are the start of `.text`, the static initialisers (from the runtime's table of
  self-relative offsets, which is the one large `data` row), and frames that are called or that `.rodata`
  or `.data` point at. Calls and unconditional branches that leave a function add more, until nothing changes.
- **Flow** covers conditional branches, both forms of switch (a table of addresses, a run of branch slots),
  calls through a register, and a `push` scheduled after the first instructions or after an early return.
- **A `pop` that restores `lr`** returns nowhere, so the function goes on. An address right after it that the data
  or a pool only holds does not start a function: GPU register numbers look like that. A call or branch there does.
- **Pools and strings** are whatever a PC-relative load or an `ADR` in the function reaches.
- **Each path carries its state:** whether `lr` is saved on the stack, how many bytes it has there, and which
  condition holds since the flags were last set. So `popne {..., lr}; bne` is one exit, and nothing runs past a
  branch whose condition is the opposite of an earlier exit's.
- **The linker's `nop`.** armlink makes `mov r0, r0` of a branch to the word that follows it. A function can
  only call once it has saved `lr`, so where every path arrives with `lr` in the register and nothing on the
  stack, the branch was a tail call and the function ends. It goes on if a literal pool read before lies further
  ahead, since a pool is in its function's own section.
- **Neighbours kept together** by a tail branch are split at a pointed-at address, a `push` or an unreached
  instruction, unless a conditional branch or a switch joins the two sides.
- **Data in `.text`** is what cannot be a function's first instruction: a table or a string.

No Thumb code was found (no `BLX` with an immediate and no veneers), so `thumb` is 0 in every row.

## The `code` column

`code` ends after the function's last instruction. If a `VLDR` reads a constant from the pool that follows,
it ends after the pool's last number instead, integers included. Strings are not counted.

This was compared with objects built by armcc 4.0 b821, 4.0 b902 and 4.1 b791 (186 function builds):

- The end of the last instruction matched the compiler's `$d` mapping symbol in all of them, and the piece's
  extent matched the section size.
- The size of the function symbol depends on a flag. With `-Ospace` it never includes the pool. With `-Otime`
  it includes the whole section when the pool holds a float or a string. `code` agreed with the symbol in 67
  of 93 `-Otime` builds and 42 of 93 `-Ospace` builds.

So a byte check must not expect `code` to equal the symbol size for a function with a float or a string in
its pool. Once the game's flags are known, `code_end` in the generator is the one place to change.

## How far to trust it

- Two random samples (64 and 40 rows) read in the disassembly had correct boundaries. Samples of this size miss
  rare mistakes: merged functions were found by review afterwards, and led to the rules on carried state and on
  the linker's `nop`.
- A `nop` where `lr` is free that stays inside a row is one of these: reached on another path with `lr` saved;
  before a pool read earlier; before a `pop`; or one of the two overrides.
- Every address in `.rodata` or `.data` that points into the middle of a `func` row was classified (653). They
  are round constants, strings and pool words, loop and case targets, or instructions the one before runs into;
  none looked like the start of a function.
- Against a Ghidra 12 auto-analysis of the same file (not an input): 34,642 entries in common.
  - 3,678 only in Ghidra are a `push` that the compiler scheduled after the function's first instructions.
    Ghidra starts a function at the `push`.
  - About 200 more only in Ghidra are round constants taken for pointers, words inside pools, strings and
    labels in hand-written routines.
  - 1,439 only in the table are mostly functions Ghidra missed: nothing calls them directly, or they are
    leaf routines right after another function.
- Weakest spots: the hand-written runtime and codec routines, which have several entry points, shared pools
  and computed jumps. Where its sections are chained by removed branches, a routine comes out as several rows,
  some reached only by running on from the row before. A function without a frame that nothing refers to, after
  one that ends in a call that never returns, would be left joined to it.
