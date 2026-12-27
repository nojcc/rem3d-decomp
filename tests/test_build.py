"""The whole build on a made-up game: a small program compiled by the real compiler is the "original".

No game data is used. Needs wibo (run in the build image) and the compiler in tools_cache/.
"""

import hashlib
import json
import shutil
import struct
from pathlib import Path

import compiler
import matched_kept
import pytest
import registrations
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
        shutil.copy(ROOT / "config" / "us" / "libraries.json", root / "config" / "us")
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
    (game.root / "include" / "sized.h").write_text("namespace app {\nclass cSized { char unk00[0x24]; };\n}\n")
    project = Project(game.root)
    assert registrations.measure(project, ["include/sized.h"], ["app::cSized"]) == {"app::cSized": 0x24}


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
