# Writing source

Write what the original programmer plausibly wrote. A function that only matches through pointer arithmetic on
casts, `volatile` where nothing is volatile, unions, `goto` or needless temporaries is not finished: leave it out, or
keep it under `#ifdef NON_MATCHING` if it is close and useful. No assembly, raw bytes or forced inlining tricks.

One exception: a function that does not match may stay outside `NON_MATCHING` when the file's shared table of constants
needs it, that is, when functions that do match read entries after its own. It then has no row in
`symbols/functions.csv`, so it is not counted, and a comment on it says why it is there.

## Names

Use a real name only where the executable shows it: class registrations, property names, source paths, strings.

| what | how it is written |
| --- | --- |
| function or data nobody can name | `FUN_00123456`, `DAT_008b1234` |
| class nobody can name | `Unk00123456`, after the address of its data or of its first function |
| unknown field | `unk1C`, its offset |
| virtual function known only by its slot | `vf1C`, its offset in the vtable |
| guessed purpose | a comment that says it is a guess |

Type names the executable does not hold (`MtVector3`, `MtAABB`, `MyDTI`, `mpInstance`) are ours. The link order gives
the class nested in each registered class a name of five letters that sorts after `Joint` and before `cKill`;
`MyDTI` is our choice within that.

An accessor may be named after its property (`get`, `set` or `is` and the property's name, without a leading `m`) only
when it is the function registered for that property and its mangled name fits the link order between its neighbours.
Otherwise it stays `FUN_<address>`.

A member is declared `const` or not as its address says, placeholders included: every `const` member lies above every
member that is not, and a free function below them all ([executable.md](executable.md#link-order)). The build's link
order check holds this.

## Where things go

`config/us/libraries.json` gives each library its folder and address ranges; a function's address decides its library
([executable.md](executable.md)). Sources are `src/<library>/<Class>.cpp` and headers `include/<library>/<Class>.h`.
A header holds one class, or a few that only make sense together; a class nested in another is declared in the outer
class's header. Each type is declared in one place.

## Typed members and single definitions

- A field is a member of its class, reached by name: no offset added to a pointer, no cast to reach into an object,
  no struct of filler that stands for part of another class. An offset that the game's own data holds is data, and is
  used as it is. An unknown field is `unk1C` at its real offset.
- A pointer has its type. `void*` is for memory that has none: allocators, copies of bytes.
- Each object is described once: one type, in one header, that everything uses.
- A helper, macro, constant or enum is defined once, where its users can include it.

```cpp
// not this                                  // this
void takeHit(void* player) {                 class Player {
    *(int*)((char*)player + 4) -= 10;            char* name;
}                                                s32 health;
                                                 void takeHit() { health -= 10; }
                                             };
```

`tools/check.py` holds this with `offsets`, `void-pointers`, `layouts` and `helpers`; the scripts in
`tools/checks/` say what each reports and what it cannot see, so a pass does not show that the rules are met.

Where the code has to stay as it is, list it in `config/us/exceptions.json`, under the check's name:

```json
{"file": "include/engine/cDraw.h", "symbol": "cDraw::allocConstants", "kind": "reinterpret-cast", "count": 2,
 "reason": "frame memory arena"}
```

`symbol` and `kind` are as the check prints them (`file:line: symbol [kind]`), `count` is 1 when left out, and the
reason says in plain words why this is right. An entry that allows more than there is fails too: lower or remove it.

## The two programs

The Mercenaries and the Revelations demo both define classes such as `uActionIcon`. Their symbols differ in an
outermost name that the executable does not hold:

- the game's classes are in `namespace mercs`, a placeholder;
- the demo's are in `namespace app`, which is probably its real name;
- the engine's are in no namespace.

A class goes by the program its registration names (the last argument: 1 the game, 2 the demo, 0 the engine). The
same class in both programs is declared twice, once in each folder, as the two can differ.

## Finding a function's class

The linker ordered functions by mangled name, so the members of one class sit together and an unknown function's
neighbours limit its name: between two members of a class, it almost surely belongs to that class. This does not
hold for static initialisers.

## Adding a registered class

```cpp
class cExample : public cParent {   // the parent its registration names
    MT_CLASS(cExample)              // registration, getDTI, operator new and delete

    cExample() : unk04(0) {
    }
    virtual ~cExample();

    u32 unk04;                      // up to the registered size
};
```

- Every class the executable registers is declared with `MT_CLASS`, with the registered parent and size and in its
  program's namespace, even when only a class nested in it is of interest: declare the parents too and fill the
  unknown part with `unk` members. `tools/check.py` compares each with the registrations. Where a class's own code
  shows another C++ base than the registered parent, list it with the reason in `OTHER_BASES` in
  `tools/checks/registrations.py`.
- In the `.cpp`, `MT_NEW_INSTANCE(cExample)` defines the factory and `cExample::~cExample() {}` the destructors.
- A factory or destructor with `mov r0, r0` where a call would be calls an empty function. Declare that base or
  member destructor and define it in another file, so that it is not inlined.
- Add the symbols to `symbols/functions.csv`, the registration (`_ZN8cExample3DTIE`) to `symbols/data.csv`, and the
  vtable if a placed function stores it. A vtable with an address is checked slot by slot, so declare the virtual
  functions the class overrides.
- The vtable, and with it the inline virtual functions, is compiled in the file that defines the first virtual
  function declared that is not inline. Declare the destructor before the overrides.
- A class with one instance read through a `volatile` pointer uses `MT_SINGLETON`.

## Commands

```bash
python3 compile.py                             # build and compare
python3 tools/words_off.py <object> <symbol>   # how far one function is from the original
python3 tools/checks/matched_kept.py --write   # record new matches and what does not match yet
python3 tools/check.py --fix                   # everything a commit has to pass
```
