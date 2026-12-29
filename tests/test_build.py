"""The whole build on a made-up game: a small program compiled by the real compiler is the "original".

No game data is used. Needs wibo (run in the build image) and the compiler in tools_cache/.
"""

import collections
import hashlib
import json
import shutil
import struct
from pathlib import Path
from types import SimpleNamespace

import absent_functions
import armlink
import compiler
import elsewhere
import matched_kept
import pytest
import registrations
import vtables
from elf import STT_FUNC, Elf
from project import BuildError, Project

ROOT = Path(__file__).resolve().parent.parent
IMAGE_SIZE = 0x8000
SEGMENTS = {
    ".text": ["0x100000", "0x104000"],
    ".rodata": ["0x104000", "0x106000"],
    ".data": ["0x106000", "0x108000"],
    ".bss": ["0x108000", "0x109000"],
}
INIT_ENTRY = 0x103F00

HEADER = """struct Base {
    Base();
    virtual ~Base();
    virtual int get();
    int x;
};
inline int counter() {
    static int count = 7;
    return ++count;
}
struct Empty {
    virtual void key();
    ~Empty();
};
struct Holder : Empty {
    virtual void key();
    virtual ~Holder();
};
int external(int);
int other(int);
extern int gValue;
extern int gStart;
extern int gShared;
extern int gUnrelated;
"""

FIRST = """#include "types.h"
Holder::~Holder() {}
Base::Base() : x(0) {}
Base::~Base() {}
int Base::get() {
    return x;
}
int gValue;
int gStart = 5;
struct Registration {
    Registration(const char* name, int size);
    int kept;
};
static Registration s_registration("a made-up name", 16);
__declspec(noinline) int one() {
    return 1;
}
int caller(int a) {
    return external(a) + gValue + gShared + counter() + one();
}
int tail(int a) {
    return external(a + 2);
}
#ifdef NON_MATCHING
int unfinished(int a) {
    return a * 1234;
}
#endif
"""

SECOND = """#include "types.h"
Empty::~Empty() {}
int again() {
    return counter() * 3;
}
"""

# name -> address; "after" must follow tail(), so that the branch to it becomes a no-op
FUNCTIONS = {
    "_ZN4BaseC1Ev": 0x100100,
    "_ZN4BaseD1Ev": 0x100140,
    "_ZN4BaseD0Ev": 0x100180,
    "_ZN4Base3getEv": 0x1001C0,
    "_Z3onev": 0x100200,
    "_ZN6HolderD0Ev": 0x100700,  # calls the empty ~Empty(), which has no address
    "_Z6calleri": 0x100240,
    "_Z5againv": 0x100300,
    "_Z4taili": 0x100400,
    "sti": 0x100500,
    "_Z10unfinishedi": 0x100600,
    "_Z5otheri": 0x102000,
    "_ZN12RegistrationC1EPKci": 0x102100,
    "_ZdlPv": 0x102200,
    "__cxa_guard_acquire": 0x102300,
    "__cxa_guard_release": 0x102400,
    "__aeabi_atexit": 0x102500,
}
DATA = {
    "_ZTV4Base": 0x104000,
    "gStart": 0x106000,
    "_ZZ7countervE5count": 0x106100,
    "gValue": 0x106004,
    "gShared": 0x106200,
    "gUnrelated": 0x106300,
    "_ZGVZ7countervE5count": 0x108004,
    "__dso_handle": 0x108800,
}

needs_compiler = pytest.mark.skipif(
    not (shutil.which("wibo") and (ROOT / "tools_cache" / "armcc").exists()), reason="needs wibo and the compiler"
)


def write_csv(path, header, rows):
    path.write_text("\n".join([header, *rows]) + "\n")


class Game:
    """A project directory with its own sources, symbols, table and original."""

    def __init__(self, root):
        self.root = root
        for folder in ("config/us", "symbols", "src/game", "include", "orig/us"):
            (root / folder).mkdir(parents=True)
        (root / "tools_cache").symlink_to((ROOT / "tools_cache").resolve())
        libraries = json.loads((ROOT / "config" / "us" / "libraries.json").read_text())
        libraries.pop("elsewhere", None)  # the made-up game has none of these functions
        (root / "config" / "us" / "libraries.json").write_text(json.dumps(libraries))
        (root / "include" / "types.h").write_text(HEADER)
        (root / "src" / "game" / "first.cpp").write_text(FIRST)
        (root / "src" / "game" / "second.cpp").write_text(SECOND)
        self.set_original(bytes(IMAGE_SIZE))
        self.describe()

    def set_original(self, data):
        (self.root / "orig" / "us" / "code.bin").write_bytes(data)
        version = {
            "code_bin": {"size": hex(len(data)), "sha256": hashlib.sha256(data).hexdigest()},
            "segments": SEGMENTS,
        }
        (self.root / "config" / "versions.json").write_text(json.dumps({"us": version}))

    def describe(self, more=None):
        """Compile once to learn the sizes and the initialiser's name, then write symbols and table."""
        project = Project(self.root)
        units = compiler.units(project)
        compiler.compile_all(project, units)
        sizes = {}
        functions = dict(FUNCTIONS, **(more or {}))
        for unit in units:
            elf = Elf.load(unit.obj)
            for y in elf.symbols():
                if y["type"] == STT_FUNC and y["shndx"] and y["size"]:
                    name = y["name"]
                    if name.startswith("__sti___"):
                        functions[name] = functions.pop("sti")
                    sizes[name] = elf.sections[y["shndx"]]["size"]
        self.sti = next(a for n, a in functions.items() if n.startswith("__sti___"))
        functions["_Z8externali"] = functions["_Z4taili"] + sizes["_Z4taili"]
        self.functions = functions
        write_csv(
            self.root / "symbols" / "functions.csv",
            "vaddr,name,mangled",
            ["%08x,%s," % (a, n) for n, a in functions.items()],
        )
        write_csv(self.root / "symbols" / "data.csv", "vaddr,name,unit", ["%08x,%s," % (a, n) for n, a in DATA.items()])
        write_csv(
            self.root / "config" / "us" / "functions.csv",
            "address,size,code,thumb,kind",
            sorted("%08x,%d,%d,0,func" % (a, sizes.get(n, 16), sizes.get(n, 16)) for n, a in functions.items()),
        )

    def run(self, compile_module, *extra):
        args = compile_module.argparse.Namespace(
            root=self.root, table=None, objects=False, no_check="--no-check" in extra, jobs=2
        )
        compile_module.build(args)
        return self.root / "build" / "us" / "code.bin"

    def make_original(self, compile_module):
        """Link against zeros, add the initialiser's table entry and take the result as the original."""
        image = bytearray(IMAGE_SIZE)
        struct.pack_into("<I", image, INIT_ENTRY - 0x100000, (self.sti - INIT_ENTRY) & 0xFFFFFFFF)
        self.set_original(bytes(image))
        # Twice: the linker inlines one() only once its instructions are in the original.
        for _ in range(2):
            built = self.run(compile_module, "--no-check").read_bytes()
            self.set_original(built)
        return built

    def edit(self, rel, old, new):
        path = self.root / rel
        text = path.read_text()
        assert old in text
        path.write_text(text.replace(old, new))


@pytest.fixture(scope="module")
def compile_module():
    import importlib.util

    spec = importlib.util.spec_from_file_location("compile_entry", ROOT / "compile.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


@pytest.fixture
def game(tmp_path, compile_module):
    g = Game(tmp_path)
    g.original = g.make_original(compile_module)
    return g


def word(data, address):
    return struct.unpack_from("<I", data, address - 0x100000)[0]


@needs_compiler
def test_matching_build(game, compile_module):
    built = game.run(compile_module).read_bytes()
    assert built == game.original
    report = json.loads((game.root / "build" / "us" / "report.json").read_text())
    placed = {int(f["address"], 16) for f in report["functions"]}
    assert game.functions["_Z6calleri"] in placed
    assert game.functions["_Z10unfinishedi"] not in placed  # context only
    words = [w for (w,) in struct.iter_unpack("<I", built)]
    assert 0xE1A00000 in words  # the branch to the next function
    assert 0xE3A00001 in words  # one() inlined by the linker
    assert matched_kept.main(["--root", str(game.root), "--write"]) == 0


@pytest.mark.parametrize("branch", [0xEAFFFFFF, 0x1AFFFFFF], ids=["unconditional", "conditional"])
def test_branch_to_next(branch):
    image = bytearray(struct.pack("<2I", branch, branch - 1))  # the second goes one word further back
    armlink.apply(image, [(0, armlink.R_ARM_JUMP24, None), (4, armlink.R_ARM_JUMP24, None)])
    assert struct.unpack("<2I", image) == (0xE1A00000, branch - 1)


@needs_compiler
def test_call_to_empty_destructor(game, compile_module):
    built = game.run(compile_module).read_bytes()
    start = game.functions["_ZN6HolderD0Ev"]
    body = [word(built, start + 4 * i) for i in range(4)]
    assert 0xE1A00000 in body  # mov r0, r0 where the object has bl ~Empty()
    assert not any(w >> 24 == 0xEB for w in body)


@needs_compiler
@pytest.mark.parametrize(
    "old, new, message",
    [
        ("external(a) +", "external(a) -", "bytes differ"),
        ("+ gShared", "", "size"),
        ("external(a) +", "other(a) +", "bytes differ; first difference.*bl to 00102000"),
        ("+ gShared", "+ gUnrelated", "bytes differ"),
    ],
    ids=["wrong-bytes", "shorter", "wrong-call", "wrong-data"],
)
def test_rejected(game, compile_module, old, new, message):
    game.edit("src/game/first.cpp", old, new)
    with pytest.raises(BuildError, match="(?s)" + message):
        game.run(compile_module)
    assert not (game.root / "build" / "us" / "report.json").exists()


@needs_compiler
def test_vtable_slots(game, compile_module):
    data = bytearray(game.original)
    slot = DATA["_ZTV4Base"] - 0x100000 + 16  # get(), after two words and the two destructors
    for target, message in ((game.functions["_ZN4Base3getEv"], None), (0x102000, "the original has 00102000")):
        struct.pack_into("<I", data, slot, target)
        game.set_original(bytes(data))
        if message:
            with pytest.raises(BuildError, match=message):
                game.run(compile_module)
        else:
            game.run(compile_module)


@needs_compiler
def test_vtable_length(game, compile_module):
    """A declared virtual function that overrides nothing adds a slot, which the original's table does not have."""
    data = bytearray(game.original)
    table = DATA["_ZTV4Base"]
    following = table + 8 + 3 * 4  # the next table's two zero words; code or data holds its first slot's address
    for slot, name in enumerate(("_ZN4BaseD1Ev", "_ZN4BaseD0Ev", "_ZN4Base3getEv")):
        struct.pack_into("<I", data, table - 0x100000 + 8 + 4 * slot, game.functions[name])
    struct.pack_into("<I", data, 0x106800 - 0x100000, following + 8)
    game.set_original(bytes(data))
    game.run(compile_module)
    game.edit("include/types.h", "    virtual int get();\n", "    virtual int get();\n    virtual void extra();\n")
    with pytest.raises(BuildError, match="_ZTV4Base has 4 slots; the original has 3"):
        game.run(compile_module)


@needs_compiler
def test_string_table(game, compile_module):
    table = 'extern const char* const gNames[2] = { "one name", "another name" };\n'
    game.edit("src/game/second.cpp", "int again() {", table + "int again() {")
    with open(game.root / "symbols" / "data.csv", "a") as f:
        f.write("00104100,gNames,\n")
    data = bytearray(game.original)
    for i, (address, name) in enumerate(((0x105000, b"one name\0"), (0x105020, b"another name\0"))):
        data[address - 0x100000 : address - 0x100000 + len(name)] = name
        struct.pack_into("<I", data, 0x4100 + 4 * i, address)
    game.set_original(bytes(data))
    assert game.run(compile_module).read_bytes() == bytes(data)
    data[0x5020] = ord("A")
    game.set_original(bytes(data))
    with pytest.raises(BuildError, match="no 'another name' there"):
        game.run(compile_module)


@needs_compiler
def test_unused(game, compile_module):
    config = game.root / "config" / "us" / "libraries.json"
    game.edit(
        "src/game/second.cpp",
        "int again() {",
        "int absent();\nint dropped() {\n    return absent() + 9;\n}\nint again() {",
    )
    with pytest.raises(BuildError, match="_Z7droppedv has no address and nothing calls it"):
        game.run(compile_module)
    for names, message in (
        (["_Z7droppedv"], None),
        (["_Z7droppedv", "_Z6calleri"], "_Z6calleri is listed as unused but has an address"),
        (["_Z7droppedv", "_Z4gonev"], "_Z4gonev is listed as unused but no source defines it"),
    ):
        data = json.loads(config.read_text())
        data["libraries"]["game"]["unused"] = names
        config.write_text(json.dumps(data))
        if message:
            with pytest.raises(BuildError, match=message):
                game.run(compile_module)
        else:
            assert game.run(compile_module).read_bytes() == game.original


@needs_compiler
def test_class_sizes(game):
    (game.root / "include").mkdir(exist_ok=True)
    (game.root / "include" / "sized.h").write_text(
        "namespace app {\nclass cSized { char unk00[0x24]; };\n"
        "struct Tag;\ntemplate <class T> class cOf { char unk00[0x18]; };\n}\n"
    )
    project = Project(game.root)
    # A template's argument is looked up from its namespace.
    wanted = [("app::cSized", ["app"], "cSized"), ("app::cOf<Tag>", ["app"], "cOf<Tag>")]
    sizes = registrations.measure(project, ["include/sized.h"], wanted)
    assert sizes == {"app::cSized": 0x24, "app::cOf<Tag>": 0x18}


WIDGET = """struct Widget {
    __declspec(noinline) int get() {
#ifdef ODD
        return gShared;
#else
        return gValue;
#endif
    }
};
"""
GET = "_ZN6Widget3getEv"


class Copies:
    """The made-up game with an inline function that four more files each have a copy of."""

    FILES = {"engine/zzz": "zzz", "game/aaa": "aaa", "game/bbb": "bbb", "game/Widget": "named"}

    def __init__(self, game, compile_module):
        self.game, self.compile_module = game, compile_module
        self.sources = {}
        (game.root / "src" / "engine").mkdir()
        (game.root / "include" / "widget.h").write_text(WIDGET)
        for unit, function in self.FILES.items():
            self.sources[unit] = (
                '#include "types.h"\n#include "widget.h"\nint %s(Widget& w) {\n    return w.get() + %d;\n}\n'
                % (function, len(function))
            )
        self.keep(*self.FILES)
        addresses = {GET: 0x101000}
        for i, function in enumerate(self.FILES.values()):
            addresses["_Z%d%sR6Widget" % (len(function), function)] = 0x101100 + 0x100 * i
        game.describe(addresses)
        self.owner("game")
        game.make_original(compile_module)

    def keep(self, *units):
        for unit, source in self.sources.items():
            path = self.game.root / "src" / (unit + ".cpp")
            path.unlink(missing_ok=True)
            if unit in units:
                path.write_text(source)

    def owner(self, library):
        path = self.game.root / "config" / "us" / "libraries.json"
        config = json.loads(path.read_text())
        for name, settings in config["libraries"].items():
            settings["ranges"] = [["0x101000", "0x101100"]] if name == library else []
            settings.pop("unused", None)
        path.write_text(json.dumps(config))

    def unit(self):
        """The unit the inline function is counted in."""
        self.game.run(self.compile_module)
        report = json.loads((self.game.root / "build" / "us" / "report.json").read_text())
        return next(f["unit"] for f in report["functions"] if f["name"] == GET).removeprefix("src/")


@pytest.fixture
def copies(game, compile_module):
    return Copies(game, compile_module)


@needs_compiler
def test_copy_of_the_owner(copies):
    copies.keep("engine/zzz", "game/bbb")
    assert copies.unit() == "game/bbb"  # the game's address, though the engine's copy is first
    copies.owner("engine")
    assert copies.unit() == "engine/zzz"


@needs_compiler
def test_copy_stays(copies):
    matched = ["--root", str(copies.game.root), "--write"]
    copies.keep("game/bbb")
    assert copies.unit() == "game/bbb"
    assert matched_kept.main(matched) == 0
    copies.keep("game/aaa", "game/bbb")
    assert copies.unit() == "game/bbb"  # as listed
    (copies.game.root / "config" / "us" / "matched.csv").unlink()
    assert copies.unit() == "game/aaa"  # the first
    assert matched_kept.main(matched) == 0
    copies.keep("game/aaa", "game/bbb", "game/Widget")
    assert copies.unit() == "game/Widget"  # named after the class


@needs_compiler
def test_copy_in_context(copies):
    """The linked copy is the first, even if only NON_MATCHING code uses it there."""
    start = "int aaa("
    copies.sources["game/aaa"] = copies.sources["game/aaa"].replace(start, "#ifdef NON_MATCHING\n" + start) + "#endif\n"
    copies.keep("game/aaa", "game/bbb")
    assert copies.unit() == "game/bbb"


@needs_compiler
def test_copies_differ(copies):
    copies.sources["game/bbb"] = "#define ODD\n" + copies.sources["game/bbb"]
    copies.keep("game/aaa", "game/bbb")
    with pytest.raises(BuildError, match="%s differs between src/game/aaa and src/game/bbb" % GET):
        copies.unit()


# A constructor that loads a null member pointer from its file's constants, and one global. The constructors' constants
# are laid out in the order they are declared in, so a file that uses other ones too loads from another offset.
TAGGED = """#ifndef READ
#define READ gValue
#define FLAG 2
#define NULLS f(0)
#endif
struct Tagged {
    void (Tagged::*f)();
    const void* p;
    int tag;
    int read;
    void method();
    __declspec(noinline) Tagged(const char* q) : f(0), p(q), tag(FLAG), read(0) {
    }
    __declspec(noinline) Tagged(const short* q) : f(0), p(q), tag(FLAG), read(1) {
    }
    __declspec(noinline) Tagged(const int* q) : NULLS, p(q), tag(FLAG), read(READ) {
#ifdef LONGER
        gShared = tag;
#endif
    }
};
void take(const Tagged&);
"""
ORIGIN = """#include "types.h"
#include "tagged.h"
void origin(const char* c, const short* s, const int* i) {
    take(Tagged(c));
    take(Tagged(s));
    take(Tagged(i));
}
"""
USER = """#include "types.h"
#include "tagged.h"
void user(const char* c, const int* i) {
    take(Tagged(c));
    take(Tagged(i));
}
"""
ELSEWHERE = "_ZN6TaggedC1EPKi"


class Elsewhere:
    """The made-up game with inline constructors that the original has from a file we do not build."""

    def __init__(self, game, compile_module):
        self.game, self.compile_module = game, compile_module
        (game.root / "include" / "tagged.h").write_text(TAGGED)
        origin, user = (game.root / "src" / "game" / name for name in ("origin.cpp", "user.cpp"))
        origin.write_text(ORIGIN)
        user.write_text(USER)
        game.describe(
            {
                ELSEWHERE: 0x101000,
                "_ZN6TaggedC1EPKc": 0x101100,
                "_ZN6TaggedC1EPKs": 0x101200,
                "_Z6originPKcPKsPKi": 0x101300,
                "_Z4userPKcPKi": 0x101400,
                "_Z4takeRK6Tagged": 0x101500,
            }
        )
        with open(game.root / "symbols" / "data.csv", "a") as f:
            f.write("00104200,.constdata,src/game/origin\n")
        # The original takes the constructors and their table from origin.cpp, which is then taken away.
        user.unlink()
        built = game.make_original(compile_module)
        game.set_original(built)
        origin.unlink()
        user.write_text(USER)
        game.edit("symbols/data.csv", "00104200,.constdata,src/game/origin\n", "")
        self.list(ELSEWHERE, "_ZN6TaggedC1EPKc")
        self.original = game.run(compile_module, "--no-check").read_bytes()
        game.set_original(self.original)

    def list(self, *names):
        path = self.game.root / "config" / "us" / "libraries.json"
        config = json.loads(path.read_text())
        config["elsewhere"] = list(names)
        path.write_text(json.dumps(config))

    def build(self):
        return self.game.run(self.compile_module).read_bytes()


@pytest.fixture
def elsewhere_game(game, compile_module):
    return Elsewhere(game, compile_module)


@needs_compiler
def test_elsewhere(elsewhere_game):
    assert elsewhere_game.build() == elsewhere_game.original
    report = json.loads((elsewhere_game.game.root / "build" / "us" / "report.json").read_text())
    placed = {f["name"] for f in report["functions"]}
    assert "_Z4userPKcPKi" in placed
    assert ELSEWHERE not in placed
    elsewhere_game.list()
    with pytest.raises(BuildError, match="refers to .constdata, which has no address"):
        elsewhere_game.build()


@needs_compiler
@pytest.mark.parametrize(
    "defines, message",
    [
        ("#define READ gValue\n#define FLAG 4\n#define NULLS f(0)\n", "the original"),
        ("#define READ gShared\n#define FLAG 2\n#define NULLS f(0)\n", "refers to gShared"),
        ("#define READ gValue\n#define FLAG 2\n#define NULLS f(0)\n#define LONGER\n", "size"),
        ("#define READ gValue\n#define FLAG 2\n#define NULLS f(&Tagged::method)\n", "loads an address|loads .* from"),
    ],
    ids=["changed-instruction", "wrong-reference", "changed-size", "wrong-constant"],
)
def test_elsewhere_rejected(elsewhere_game, defines, message):
    elsewhere_game.game.edit("src/game/user.cpp", '#include "tagged.h"', defines + '#include "tagged.h"')
    with pytest.raises(BuildError, match="(?s)" + message):
        elsewhere_game.build()


@needs_compiler
def test_elsewhere_every_copy(elsewhere_game):
    """A later file's copy, which the linker discards, is compared with the original too."""
    root = elsewhere_game.game.root
    source = USER.replace("user(", "second(")
    defines = "#define READ gValue\n#define FLAG 4\n#define NULLS f(0)\n"
    (root / "src" / "game" / "zzz.cpp").write_text(
        source.replace('#include "tagged.h"', defines + '#include "tagged.h"')
    )
    with open(root / "symbols" / "functions.csv", "a") as f:
        f.write("00101600,_Z6secondPKcPKi,\n")
    with open(root / "config" / "us" / "functions.csv", "a") as f:
        f.write("00101600,52,52,0,func\n")
    with pytest.raises(BuildError, match="src/game/zzz"):
        elsewhere_game.build()


@needs_compiler
def test_elsewhere_undefined(elsewhere_game):
    elsewhere_game.list(ELSEWHERE, "_ZN6TaggedC1EPKc", "_ZN6TaggedC1EPKf")
    with pytest.raises(BuildError, match="_ZN6TaggedC1EPKf is listed as elsewhere but no file defines it"):
        elsewhere_game.build()


# Constructors before Tagged whose constants push its own past the offset an ldrd reaches. They are only there for
# the context function, so no other build needs their addresses.
FAR = (
    "#ifdef NON_MATCHING\n"
    + "".join(
        "struct P%d { void (P%d::*f)(); int a; __declspec(noinline) P%d() : f(0), a(%d) {} };\n" % (i, i, i, i)
        for i in range(40)
    )
    + "void pad(const void*);\n"
    + "void pads() {\n"
    + "".join("    P%d p%d;\n    pad(&p%d);\n" % (i, i, i) for i in range(40))
    + "}\n#endif\n"
)


def add_second(game):
    """A second file with the same function as user.cpp, built into the original too."""
    path = game.game.root / "src" / "game" / "zzz.cpp"
    path.write_text(USER.replace("user(", "second("))
    with open(game.game.root / "symbols" / "functions.csv", "a") as f:
        f.write("00101600,_Z6secondPKcPKi,\n")
    with open(game.game.root / "config" / "us" / "functions.csv", "a") as f:
        f.write("00101600,52,52,0,func\n")
    game.original = game.game.run(game.compile_module, "--no-check").read_bytes()
    game.game.set_original(game.original)


def make_far(game, unit, defines=""):
    game.game.edit("src/game/%s.cpp" % unit, '#include "tagged.h"', FAR + defines + '#include "tagged.h"')


@needs_compiler
@pytest.mark.parametrize("unit", ["user", "zzz"], ids=["linked-copy", "discarded-copy"])
def test_elsewhere_far_copy(elsewhere_game, unit, capsys):
    """A file with a long table loads with two ldr what the original loads with an ldrd."""
    add_second(elsewhere_game)
    make_far(elsewhere_game, unit)
    capsys.readouterr()
    assert elsewhere_game.build() == elsewhere_game.original
    assert "elsewhere: 2 copies accepted with two ldr" in capsys.readouterr().out


@needs_compiler
def test_elsewhere_far_other_reference(elsewhere_game):
    add_second(elsewhere_game)
    make_far(elsewhere_game, "zzz", "#define READ gShared\n#define FLAG 2\n#define NULLS f(0)\n")
    with pytest.raises(BuildError, match=r"src/game/zzz.*refers to gShared"):
        elsewhere_game.build()


@needs_compiler
def test_elsewhere_only_far_copies(elsewhere_game):
    make_far(elsewhere_game, "user")
    with pytest.raises(BuildError, match="no copy of .* passes the full comparison"):
        elsewhere_game.build()


def made_up_copy(unit, offset, loads, table, ends=()):
    """A function that loads from its file's constants: `ldr r1, [pc, #...]`, the loads, bx lr, the address."""
    words = [0xE59F1000 | 4 * len(loads), *loads, *(ends or (BX_LR,)), offset]
    body = struct.pack("<%dI" % len(words), *words)
    section = SimpleNamespace(name=".constdata", size=len(table), index=2)
    obj = SimpleNamespace(
        elf=SimpleNamespace(data=lambda index: body if index == 1 else table),
        relocations={1: [(len(body) - 4, elsewhere.R_ARM_ABS32, 0)]},
        symbols=[{"shndx": 2, "bind": 0, "value": 0, "name": ".constdata"}],
        all={2: section},
        unit=SimpleNamespace(name=unit),
    )
    section.obj = obj
    return SimpleNamespace(obj=obj, index=1), body


def ldr_pair(offset, first=2, second=3, base=1, step=4):
    """ldr first, [base, #offset]; ldr second, [base, #offset + step]"""
    return [0xE5900000 | base << 16 | first << 12 | offset, 0xE5900000 | base << 16 | second << 12 | offset + step]


CONSTANT = bytes(range(1, 9))
LDRD = 0xE1C120D8  # ldrd r2, [r1, #8]


def check_made_up(loads, offset=0x140, constant=CONSTANT, alone=False, ends=()):
    """Check a copy with these loads at offset, beside one that is the original."""
    near, body = made_up_copy("near", 0, [LDRD], bytes(8) + CONSTANT)
    other, _ = made_up_copy("other", 0, loads, bytes(offset) + constant, ends)
    original = bytearray(0x2000)
    original[: len(body)] = body[:-4] + struct.pack("<I", 0x101000)
    original[0x1008:0x1010] = CONSTANT
    project = SimpleNamespace(base=0x100000, segments={".rodata": (0x101000, 0x102000)})
    copies = [other] if alone else [near, other]
    size = len(body)
    return elsewhere.check_all("made-up", copies, 0x100000, size, size - 4, bytes(original), project, lambda *a: None)


def test_elsewhere_far_pc_relative():
    """An instruction relative to pc reaches over one word more in the far copy."""
    adr = 0xE28F0000  # add r0, pc, #...
    assert elsewhere._same_reach(adr | 8, 0, adr | 4, lambda at: at - 4 * (at > 8))
    assert not elsewhere._same_reach(adr | 8, 0, adr | 8, lambda at: at - 4 * (at > 8))


def test_elsewhere_far_offset():
    assert check_made_up(ldr_pair(0x140)) == 1
    assert check_made_up(ldr_pair(0x144, 3, 2, step=-4)) == 1  # the higher word first
    with pytest.raises(BuildError, match="no copy of made-up passes"):
        check_made_up(ldr_pair(0x140), alone=True)


@pytest.mark.parametrize(
    "loads, offset, constant, ends, message",
    [
        (ldr_pair(0x40), 0x40, CONSTANT, (), "size 20 bytes"),
        (ldr_pair(0x140), 0x140, CONSTANT[::-1], (), "loads .* from its file's constants"),
        (ldr_pair(0x140, 2, 4), 0x140, CONSTANT, (), "size 20 bytes"),
        (ldr_pair(0x140, step=8), 0x140, CONSTANT + bytes(8), (), "size 20 bytes"),
        (ldr_pair(0x140) + [0xE3A00001], 0x140, CONSTANT, (), "size 24 bytes"),
        (ldr_pair(0x140), 0x140, CONSTANT, (0xE1A0F00E,), "the original e12fff1e"),
    ],
    ids=["near-offset", "other-constant", "other-register", "not-neighbours", "one-more", "other-instruction"],
)
def test_elsewhere_far_rejected(loads, offset, constant, ends, message):
    with pytest.raises(BuildError, match=message):
        check_made_up(loads, offset, constant, ends=ends)


def check_returning(*code):
    """Run the check on hand-made code that begins with `ldr r0, [pc, #...]` of its file's constants."""
    ldr = 0xE59F0000 | (4 * len(code) - 4)  # the word after the code holds the address
    body = struct.pack("<%dI" % (len(code) + 2), ldr, *code, 0)
    table = SimpleNamespace(name=".constdata", size=8, index=2)
    symbol = {"shndx": 2, "bind": 0, "value": 0, "name": ".constdata"}
    obj = SimpleNamespace(
        elf=SimpleNamespace(data=lambda index: body if index == 1 else bytes(8)),
        relocations={1: [(len(body) - 4, elsewhere.R_ARM_ABS32, 0)]},
        symbols=[symbol],
        all={2: table},
        unit=SimpleNamespace(name="made-up"),
    )
    table.obj = obj
    original = bytearray(0x2000)
    original[: len(body)] = body[:-4] + struct.pack("<I", 0x101000)
    project = SimpleNamespace(base=0x100000, segments={".rodata": (0x101000, 0x102000)})
    copy = SimpleNamespace(obj=obj, index=1)
    elsewhere.check("made-up", copy, 0x100000, len(body), len(body) - 4, bytes(original), project, lambda *a: None)


def test_registration_tables():
    original = bytearray(0x200)
    constructor = 0x100100
    # bl constructor; ldr r1, [pc]; b past the pool; pool; str r1, [r0]
    code = (0xEB00003E, 0xE59F1000, 0xEA000000, 0x101008, 0xE5801000)
    struct.pack_into("<%dI" % len(code), original, 0, *code)
    segments = {".text": (0x100000, 0x100200)}
    assert vtables.registration_tables(bytes(original), 0x100000, segments, constructor) == {0x101000}


@pytest.mark.parametrize(
    "names, message",
    [
        ({0x10: ["_ZN4Base5MyDTID1Ev"], 0x20: ["_ZNK4Base5MyDTI11newInstanceEv"]}, None),
        ({0x10: ["_ZN4Base12FUN_00000010Ev"]}, "it is the destructor"),
        ({0x30: ["_ZN4Base5MyDTID1Ev"]}, "not the first slot"),
        ({0x10: ["_ZN5Other5MyDTID1Ev"], 0x20: ["_ZNK4Base5MyDTI11newInstanceEv"]}, "is in the vtable of"),
    ],
    ids=["right", "misnamed", "elsewhere", "other-class"],
)
def test_registration_names(names, message):
    table = SimpleNamespace(word={0x1008: 0x10, 0x1010: 0x20}.get)
    if message:
        with pytest.raises(BuildError, match=message):
            vtables.check_registrations(table, {0x1000}, names)
    else:
        assert vtables.check_registrations(table, {0x1000}, names) == 1


@needs_compiler
def test_registration_destructor(game, compile_module):
    """The build looks for registrations in the original and checks the names of the placed functions."""
    constructor, initialiser, pool = 0x103100, 0x103000, 0x103010
    data = bytearray(game.original)
    base = DATA["_ZTV4Base"]
    table = base + 8 + 3 * 4  # the registration's table follows Base's, whose slots are set as compiled
    for slot, name in enumerate(("_ZN4BaseD1Ev", "_ZN4BaseD0Ev", "_ZN4Base3getEv")):
        struct.pack_into("<I", data, base - 0x100000 + 8 + 4 * slot, game.functions[name])
    code = (0xEB000000 | (constructor - initialiser - 8) // 4, 0xE59F1004, 0xE5801000)
    struct.pack_into("<3I", data, initialiser - 0x100000, *code)
    struct.pack_into("<I", data, pool - 0x100000, table + 8)
    struct.pack_into("<I", data, table - 0x100000 + 8, game.functions["_Z6calleri"])
    game.set_original(bytes(data))
    with open(game.root / "symbols" / "functions.csv", "a") as f:
        f.write("%08x,MtDTI::MtDTI,%s\n" % (constructor, vtables.CONSTRUCTOR))
    with pytest.raises(BuildError, match="_Z6calleri.*it is the destructor"):
        game.run(compile_module)


BX_LR, LOAD_R0 = 0xE12FFF1E, 0xE5900000  # bx lr; ldr r0, [r0]


@pytest.mark.parametrize(
    "code",
    [(BX_LR,), (0xE8BD8010,), (0xE8BD8000 | 0x400E,), (0xE1A0F00E,), (0xE49DF004,)],
    ids=["bx-lr", "pop", "pop-other-registers", "mov-pc-lr", "ldr-pc"],
)
def test_elsewhere_returned_address(code):
    with pytest.raises(BuildError, match="returns the address"):
        check_returning(*code)
    check_returning(LOAD_R0, *code)  # r0 holds what was loaded by then


def test_elsewhere_restored_register():
    check_returning(0xE8BD8001)  # pop {r0, pc}


@needs_compiler
def test_elsewhere_inline_only(game, compile_module):
    path = game.root / "config" / "us" / "libraries.json"
    config = json.loads(path.read_text())
    config["elsewhere"] = ["_Z6calleri"]
    path.write_text(json.dumps(config))
    with pytest.raises(BuildError, match="_Z6calleri is listed as elsewhere but is not an inline function"):
        game.run(compile_module)


@needs_compiler
def test_lost_match(game, compile_module):
    game.run(compile_module)
    assert matched_kept.main(["--root", str(game.root), "--write"]) == 0
    game.edit("src/game/second.cpp", "int again() {\n    return counter() * 3;\n}\n", "")
    game.run(compile_module)  # the image still matches, from the original's bytes
    assert matched_kept.main(["--root", str(game.root)]) == 1


@needs_compiler
def test_refuses_wrong_inputs(game, compile_module):
    path = game.root / "orig" / "us" / "code.bin"
    path.write_bytes(b"\1" + game.original[1:])
    with pytest.raises(BuildError, match="not the supported executable"):
        game.run(compile_module)
    path.write_bytes(game.original)
    config = game.root / "config" / "us" / "libraries.json"
    data = json.loads(config.read_text())
    data["compilers"][data["default"]["compiler"]] = "0" * 64
    config.write_text(json.dumps(data))
    with pytest.raises(BuildError, match="sha256"):
        game.run(compile_module)


# Two files whose array new needs a default constructor that only a default argument gives: armcc generates <Func1>.
HELPER = """struct %(name)s {
    explicit %(name)s(int* p = 0) : p(p) {}
    int* p;
};
%(name)s* %(function)s(int n) {
    return new %(name)s[n];
}
"""


@needs_compiler
def test_generated_helper(game, compile_module):
    """Each file has its own <Func1>; a row names the file, and the number is the one without NON_MATCHING code."""
    for name, function in (("Left", "lefts"), ("Right", "rights")):
        source = HELPER % {"name": name, "function": function}
        if name == "Right":  # NON_MATCHING code before it: the compiler numbers the helpers anew with it
            extra = HELPER % {"name": "Extra", "function": "extras"}
            source = "#ifdef NON_MATCHING\n" + extra + "#endif\n" + source
        (game.root / "src" / "game" / (function + ".cpp")).write_text(source)
    functions = {"_Z5leftsi": 0x100800, "_Z6rightsi": 0x100900, "__aeabi_vec_new_nocookie": 0x102600}
    game.describe(dict(functions, _Znaj=0x102700))
    table = game.root / "symbols" / "functions.csv"
    rows = [r for r in table.read_text().splitlines() if "<Func1>" not in r]
    rows += ["00100a00,Left::<Func1>,<Func1>@src/game/lefts", "00100a40,Right::<Func1>,<Func1>@src/game/rights"]
    write_csv(table, rows[0], rows[1:])
    with open(game.root / "config" / "us" / "functions.csv", "a") as f:
        f.write("00100a00,12,12,0,func\n00100a40,12,12,0,func\n")
    game.original = game.make_original(compile_module)
    for address in (0x100A00, 0x100A40):
        assert word(game.original, address) == 0xE3A01000  # mov r1, #0
    game.run(compile_module)
    report = json.loads((game.root / "build" / "us" / "report.json").read_text())
    placed = {f["address"]: (f["name"], f["unit"]) for f in report["functions"]}
    assert placed["00100a00"] == ("<Func1>", "src/game/lefts")
    assert placed["00100a40"] == ("<Func1>", "src/game/rights")
    game.edit("symbols/functions.csv", "<Func1>@src/game/rights", "<Func2>@src/game/rights")
    with pytest.raises(BuildError, match="<Func2>@src/game/rights: src/game/rights has no such function"):
        game.run(compile_module)


def absent(game, compile_module):
    """The findings of absent_functions.py for a build of the made-up game, as (symbol, kind) with their number."""
    game.run(compile_module)
    return collections.Counter((f.symbol, f.kind) for f in absent_functions.find(game.root))


def new_findings(game, compile_module, before):
    return dict(absent(game, compile_module) - before)


def base_table(game, slots):
    """Put a vtable into the original: two zero words, then these slots, then a word that ends it."""
    data = bytearray(game.original)
    table = DATA["_ZTV4Base"] - 0x100000
    struct.pack_into("<%dI" % (len(slots) + 3), data, table, 0, 0, *slots, 1)
    game.set_original(bytes(data))


@needs_compiler
def test_body_of_a_pure_virtual(game, compile_module):
    pure = 0x102600
    game.describe({"__cxa_pure_virtual": pure})
    game.make_original(compile_module)
    game.original = (game.root / "orig" / "us" / "code.bin").read_bytes()
    base_table(game, [game.functions["_ZN4BaseD1Ev"], game.functions["_ZN4BaseD0Ev"], 0, pure, pure])
    old = "    virtual int get();\n"
    bodies = "    virtual const char* name() const {\n        return 0;\n    }\n"
    bodies += "    virtual int number() const {\n        return 0;\n    }\n"
    game.edit("include/types.h", old, old + bodies)
    found = absent(game, compile_module)
    assert found["Base::name", "pure-slot"] == found["Base::number", "pure-slot"] == 1
    game.edit(
        "include/types.h", bodies, "    virtual const char* name() const = 0;\n    virtual int number() const = 0;\n"
    )
    assert not any(kind == "pure-slot" for _, kind in absent(game, compile_module))


@needs_compiler
def test_invented_function(game, compile_module):
    before = absent(game, compile_module)
    game.edit("src/game/second.cpp", "int again() {", "int invented() {\n    return 3;\n}\nint again() {")
    with pytest.raises(BuildError, match="_Z8inventedv has no address and nothing calls it"):
        game.run(compile_module)
    game.edit("src/game/second.cpp", "int invented() {", "#ifdef NON_MATCHING\nint invented() {")
    game.edit("src/game/second.cpp", "int again() {", "#endif\nint again() {")
    assert new_findings(game, compile_module, before) == {("invented", "nonmatching-address"): 1}
    address = "// %08x.\n#ifdef NON_MATCHING\n" % game.functions["_Z5againv"]
    game.edit("src/game/second.cpp", "#ifdef NON_MATCHING\n", address)
    assert new_findings(game, compile_module, before) == {}


@needs_compiler
@pytest.mark.parametrize("namespace", ["", "mercs", "app", "nothing"])
def test_invented_function_of_no_class(game, compile_module, namespace):
    """A free function, in a namespace or in none, is named with its file and line."""
    body = "int invented() {\n    return 3;\n}\n"
    if namespace:
        body = "namespace %s {\n%s} // namespace %s\n" % (namespace, body, namespace)
    game.edit("src/game/second.cpp", "int again() {", "#ifdef NON_MATCHING\n%s#endif\nint again() {" % body)
    game.run(compile_module)
    name = namespace + "::invented" if namespace else "invented"
    (finding,) = [f for f in absent_functions.find(game.root) if f.symbol == name]
    source = (game.root / "src" / "game" / "second.cpp").read_text().splitlines()
    assert (finding.file, source[finding.line - 1]) == ("src/game/second.cpp", "int invented() {")
    assert absent_functions.main(["--root", str(game.root)]) == 1


@pytest.mark.parametrize(
    "printed, name, parts",
    [
        ("invented(int)", "invented", ("", "invented")),
        ("(anonymous namespace)::f(int)", "(anonymous namespace)::f", ("(anonymous namespace)", "f")),
        ("A::operator<(A const&)", "A::operator<", ("A", "operator<")),
        ("A::operator()(int)", "A::operator()", ("A", "operator()")),
        ("B<a::C>::operator->() const", "B<a::C>::operator->", ("B<a::C>", "operator->")),
        ("void n::f<int>(int)", "n::f<int>", ("n", "f<int>")),
        ("A::operator unsigned int()", "A::operator unsigned int", ("A", "operator unsigned int")),
    ],
)
def test_names_from_the_demangler(printed, name, parts):
    assert absent_functions._without_parameters(printed) == name
    assert absent_functions.split(name) == parts


@needs_compiler
def test_invented_inline_copy(game, compile_module):
    before = absent(game, compile_module)
    inline = "struct Extra {\n    __declspec(noinline) int invented() {\n        return gShared;\n    }\n};\n"
    game.edit("include/types.h", "extern int gUnrelated;\n", "extern int gUnrelated;\n" + inline)
    game.edit("src/game/first.cpp", "    return a * 1234;", "    return a * 1234 + Extra().invented();")
    assert new_findings(game, compile_module, before) == {("Extra::invented", "no-slot"): 1}
    assert absent_functions.main(["--root", str(game.root)]) == 1


@needs_compiler
def test_invented_virtual_in_an_unfound_table(game, compile_module):
    """One more virtual at the end of a class whose table is not found in the original."""
    loose = "struct Loose {\n    virtual ~Loose();\n    virtual void first() {}\n};\n"
    game.edit("include/types.h", "extern int gUnrelated;\n", "extern int gUnrelated;\n" + loose)
    game.edit("src/game/second.cpp", "Empty::~Empty() {}", "Empty::~Empty() {}\nLoose::~Loose() {}")
    before = absent(game, compile_module)
    assert before["Loose", "unchecked-slot-body"] == 1
    game.edit("include/types.h", "void first() {}\n", "void first() {}\n    virtual void extra() {}\n")
    assert new_findings(game, compile_module, before) == {("Loose", "unchecked-slot-body"): 1}
    assert absent_functions.main(["--root", str(game.root)]) == 1


@needs_compiler
def test_invented_virtual_in_a_removed_slot(game, compile_module):
    """The old form of a class: its table has the slot, as zero, and a body fills it."""
    data = bytearray(game.original)
    table = DATA["_ZTV4Base"]
    following = table + 8 + 4 * 4  # the next table's two zero words; data holds its first slot's address
    slots = [game.functions[name] for name in ("_ZN4BaseD1Ev", "_ZN4BaseD0Ev", "_ZN4Base3getEv")] + [0]
    struct.pack_into("<6I", data, table - 0x100000, 0, 0, *slots)
    struct.pack_into("<3I", data, following - 0x100000, 0, 0, game.functions["_ZN4BaseD1Ev"])
    struct.pack_into("<I", data, 0x106800 - 0x100000, following + 8)
    game.set_original(bytes(data))
    game.edit("include/types.h", "    virtual int get();\n", "    virtual int get();\n    virtual void extra();\n")
    before = absent(game, compile_module)
    game.edit("include/types.h", "virtual void extra();", "virtual void extra() {}")
    assert new_findings(game, compile_module, before) == {("Base", "removed-slot"): 1}
