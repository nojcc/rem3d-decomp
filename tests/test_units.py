"""The parts of the build and the checks that need neither a compiler nor the game."""

import json
import shutil
import struct
import subprocess
from types import SimpleNamespace

import armlink
import duplicate_types
import game_data
import layout
import matched_kept
import progress
import pytest
import registrations
import symbol_names
import symbol_tables
import vtables
import words_off
from layout import R_ARM_ABS32
from project import BuildError

import symbols

BX_LR = 0xE12FFF1E


def words(*values):
    return struct.pack("<%dI" % len(values), *values)


def test_one_instruction_functions():
    assert armlink.leaf_instruction(words(BX_LR)) == 0xE1A00000  # mov r0, r0
    assert armlink.leaf_instruction(words(0xE5900054, BX_LR)) == 0xE5900054  # ldr r0, [r0, #0x54]
    assert armlink.leaf_instruction(words(0xE3A00001, BX_LR)) == 0xE3A00001  # mov r0, #1
    assert armlink.leaf_instruction(words(0xE59F0000, BX_LR)) is None  # pc-relative
    assert armlink.leaf_instruction(words(0xE1A00000, BX_LR)) is None  # a removed tail call
    assert armlink.leaf_instruction(words(0x03A00001, BX_LR)) is None  # conditional
    assert armlink.leaf_instruction(words(0xEF000023, BX_LR)) == 0xEF000023  # svc 0x23
    assert armlink.leaf_instruction(words(0xE1A0F00E)) == 0xE1A00000  # a lone mov pc, lr
    assert armlink.leaf_instruction(words(0xE3A00001, 0xE1A0F00E)) is None  # but after an instruction it is called
    assert armlink.leaf_instruction(words(0xE59F0000, BX_LR, 0x100000)) is None  # with its literal pool
    assert armlink.leaf_instruction(words(0xE3A00001, 0xE3A00002, BX_LR)) is None


def test_linker_rewrites():
    image = bytearray(words(0xEB000010, 0xEAFFFFFF, 0xEA000010, 0x1B000010))
    calls = [(0, 28, 0xE3A00001), (4, 29, None), (8, 29, 0xE3A00001), (12, 29, 0xE3A00001)]
    assert armlink.apply(image, calls) == 1
    # the BL is inlined and the branch to the next instruction removed; tail and conditional calls stay
    assert bytes(image) == words(0xE3A00001, armlink.MOV_R0_R0, 0xEA000010, 0x1B000010)


def test_names(tmp_path):
    (tmp_path / "symbols").mkdir()
    (tmp_path / "symbols" / "functions.csv").write_text("vaddr,name,mangled\n00100000,Base::Base,_ZN4BaseC1Ev\n")
    (tmp_path / "symbols" / "data.csv").write_text("vaddr,name,unit\n00200000,s_a,\n00200004,s_b,src/x\n")
    names = symbols.Names(tmp_path)
    assert names.lookup("_ZN4BaseC2Ev") == 0x100000
    assert names.lookup("s_b", "src/x") == 0x200004 and names.lookup("s_b", "src/y") is None
    for mangled in ("FUN_00123456", "_Z12FUN_00123456i", "_ZNK3Foo12FUN_00123456Ev", "DAT_00123456"):
        assert names.lookup(mangled) == 0x123456
    assert names.lookup("_ZN12FUN_00123456C1Ev") is None  # a class's name is not the function's
    assert symbols.alias("_ZN3FooD0Ev") is None


def test_vtables():
    segments = {".text": (0x1000, 0x2000), ".rodata": (0x2000, 0x3000), ".data": (0x3000, 0x3100)}
    image = bytearray(0x2100)

    def put(address, *values):
        struct.pack_into("<%dI" % len(values), image, address - 0x1000, *values)

    put(0x2000, 0, 0, 0x1100, 0x1104, 0)  # three slots, the last removed
    put(0x2014, 0, 0, 0x1200, 0)  # two slots, then a word that is no function
    put(0x2024, 0x12345678)
    put(0x2028, 0, 0, 0x1300)  # one slot, then nothing is known
    put(0x2040, 0, 0, 0, 0)  # zeros that something points at are no table
    put(0x300C, 0x2048)
    put(0x3000, 0x2008, 0x201C, 0x2030)  # their addresses, as constructors load them
    found = vtables.Vtables(bytes(image), 0x1000, segments)
    assert found.starts == {0x2000, 0x2014, 0x2028, 0x2040}
    assert found.slot_count(0x2000) == 3
    assert found.slot_count(0x2014) is None  # the zero before the other word could be either's
    assert found.slot_count(0x2028) is None
    assert found.find({0: 0x1100}) == 0x2000 and found.find({1: 0x1104, 2: 0x1108}) == 0x2000
    assert found.find({0: 0x1100, 1: 0x1200}) is None
    # a table that has a row of its own is another class's, though it may hold the functions looked for
    assert vtables.Vtables(bytes(image), 0x1000, segments, [0x2000]).find({0: 0x1100}) is None
    put(0x2020, 0x1204)
    assert vtables.Vtables(bytes(image), 0x1000, segments).slot_count(0x2014) == 2
    # other data that has a row ends the table before it, but zeros before that row could be either's
    assert vtables.Vtables(bytes(image), 0x1000, segments, others=[0x2010]).slot_count(0x2000) == 2
    assert vtables.Vtables(bytes(image), 0x1000, segments, others=[0x204C]).slot_count(0x2040) is None
    assert vtables.own_functions("_ZTVN5mercs4cFooE") >= {"_ZN5mercs4cFooD1Ev", "_ZNK5mercs4cFoo6getDTIEv"}


def test_names_of_generated_helpers(tmp_path):
    (tmp_path / "symbols").mkdir()
    table = tmp_path / "symbols" / "functions.csv"
    table.write_text("vaddr,name,mangled\n00100000,a,<Func1>@src/a\n00100010,b,<Func1>@src/b\n")
    names = symbols.Names(tmp_path)
    assert names.lookup("<Func1>", "src/a") == 0x100000 and names.lookup("<Func1>", "src/b") == 0x100010
    assert names.lookup("<Func1>", "src/c") is None and names.lookup("<Func1>") is None
    table.write_text("vaddr,name,mangled\n00100000,a,<Func1>\n")
    with pytest.raises(BuildError, match="needs its file"):
        symbols.Names(tmp_path)


def test_words_off():
    assert (
        words_off.count(words_off.tokens(words(0xEB000000, 1, 2), {0}), words_off.tokens(words(0xEB000100, 1), {0}))
        == 1
    )


def test_duplicate_types(tmp_path):
    (tmp_path / "a.h").write_text("struct A { int x; };\nextern int gX;\nvoid f(int);\n")
    (tmp_path / "b.cpp").write_text("struct A { int y; };\nextern float gX;\nvoid f(int) {}\n")
    found = duplicate_types.duplicates(["a.h", "b.cpp"], tmp_path)
    assert [line.split()[:2] for line in found] == [["global", "gX"], ["type", "A"]]


def test_duplicate_types_by_scope(tmp_path):
    (tmp_path / "a.h").write_text("namespace one {\nstruct A { struct In {}; };\nvoid f(int);\n}\n")
    (tmp_path / "b.h").write_text("namespace two {\nstruct A { struct In {}; };\nvoid f(int);\n}\n")
    assert duplicate_types.duplicates(["a.h", "b.h"], tmp_path) == []
    (tmp_path / "c.h").write_text("namespace one {\nclass A {};\nvoid f(int);\n}\n")
    found = duplicate_types.duplicates(["a.h", "c.h"], tmp_path)
    assert [line.split()[:2] for line in found] == [["function", "one::f"], ["type", "one::A"]]


REGISTRY = {
    ("cRoot", 0): [(4, None)],
    ("cTool", 1): [(8, ("cRoot", 0))],
    ("cTool", 2): [(12, ("cRoot", 0))],
    ("cOuter", 0): [(4, ("cRoot", 0))],
    ("cOuter::cNode", 0): [(8, ("cRoot", 0))],
    ("cChild", 0): [(8, ("cOuter", 0))],
    ("cChild::cLink", 0): [(8, ("cOuter::cNode", 0))],
}

DECLARED = """
class cRoot { MT_CLASS(cRoot) };
class cOuter : public cRoot { MT_CLASS(cOuter)
    class cNode : public cRoot { MT_CLASS(cNode) };
};
class cChild : public cOuter { MT_CLASS(cChild)
    class cLink : public cNode { MT_CLASS(cLink) }; // a member type of the outer class's base
};
namespace mercs {
class cTool : public cRoot { MT_CLASS(cTool) };
}
namespace app {
class __attribute__((aligned(8))) cTool : public cRoot { static MyDTI DTI; };
}
struct Helper { int x; };
"""

SIZES = {"cRoot": 4, "cOuter": 4, "cOuter::cNode": 8, "cChild": 8, "cChild::cLink": 8}
SIZES.update({"mercs::cTool": 8, "app::cTool": 12})


def registration_problems(tmp_path, text, sizes=SIZES, other_bases=None):
    (tmp_path / "a.h").write_text(text)
    decls, stray = registrations.declarations(["a.h"], tmp_path)
    return stray + registrations.problems(decls, REGISTRY, sizes, other_bases or {})


def test_registrations_agree(tmp_path):
    assert registration_problems(tmp_path, DECLARED) == []


@pytest.mark.parametrize(
    "added, sizes, message",
    [
        ("class cNobody : public cRoot { MT_CLASS(cNobody) };", {"cNobody": 4}, "has no registration"),
        ("", {"app::cTool": 8}, "has size 0x8; registered 0xc"),
        ("class cChild2 : public cRoot { MT_CLASS(cChild2) };", {"cChild2": 4}, "has no registration"),
        ("namespace mercs { class cOuter { MT_CLASS(cOuter) }; }", {"mercs::cOuter": 4}, "registered for the engine"),
        ("class cTool : public cRoot { MT_CLASS(cTool) };", {"cTool": 8}, "registered for the game, the demo"),
        ("namespace app { class cRoot; class cOuter {}; }", {}, None),
        ("class cOuter;\nclass cOther { MT_CLASS(cRoot) };", {}, "is not in the body of its class"),
        ("MT_CLASS(cRoot)", {}, "is not in the body of its class"),
    ],
)
def test_registration_problems(tmp_path, added, sizes, message):
    found = registration_problems(tmp_path, DECLARED + added, dict(SIZES, **sizes))
    if message is None:
        assert found == []
    else:
        assert len(found) == 1 and message in found[0]


def test_registration_parent_and_completeness(tmp_path):
    wrong = DECLARED.replace("class cChild : public cOuter {", "class cChild : public cRoot {")
    found = registration_problems(tmp_path, wrong.replace("cLink : public cNode", "cLink : public cOuter::cNode"))
    assert len(found) == 1 and "derives from cRoot of the engine; registered cOuter of the engine" in found[0]
    bare = DECLARED.replace("class cRoot { MT_CLASS(cRoot) };", "class cRoot {};")
    assert "declared without MT_CLASS" in registration_problems(tmp_path, bare)[0]


def test_registration_templates(tmp_path):
    registry = dict(REGISTRY)
    registry[("cFlags<System>", 1)] = [(8, ("cRoot", 0))]
    registry[("cFlags< Way::Front >", 1)] = [(8, ("cRoot", 0))]
    registry[("cFlags<System>::cNode", 1)] = [(4, ("cRoot", 0))]  # a member, not an instantiation
    declared = "class cRoot { MT_CLASS(cRoot) };\nnamespace mercs {\n"
    declared += "template <class T> class cFlags : public cRoot { MT_CLASS(cFlags) };\n}\n"
    (tmp_path / "a.h").write_text(declared)
    decls, stray = registrations.declarations(["a.h"], tmp_path)
    assert stray == []
    assert registrations.measured(decls, registry) == [
        ("cRoot", [], "cRoot"),
        ("mercs::cFlags< Way::Front >", ["mercs"], "cFlags< Way::Front >"),
        ("mercs::cFlags<System>", ["mercs"], "cFlags<System>"),
    ]
    assert registrations.size_of(0, ["mercs"], "cFlags<System>").startswith("namespace mercs {\n")

    def found(**sizes):
        all_sizes = {"cRoot": 4, "mercs::cFlags< Way::Front >": 8, "mercs::cFlags<System>": 8}
        all_sizes.update({"mercs::cFlags<System>": sizes.get("system", 8)})
        return registrations.problems(decls, registry, all_sizes, {})

    assert [line for line in found() if "cFlags" in line] == []
    wrong = [line for line in found(system=12) if "cFlags" in line]
    assert len(wrong) == 1 and "mercs::cFlags<System> has size 0xc; registered 0x8" in wrong[0]

    # A template that no registration names is as wrong as such a class.
    bare = {key: rows for key, rows in registry.items() if not key[0].startswith("cFlags")}
    assert any("cFlags has no registration" in line for line in registrations.problems(decls, bare, {"cRoot": 4}, {}))


def test_registration_other_base(tmp_path):
    moved = DECLARED.replace("class cChild : public cOuter {", "class cChild : public cRoot {")
    moved = moved.replace("cLink : public cNode", "cLink : public cOuter::cNode")

    def found(text, **other_bases):
        entries = {name: (base, "why") for name, base in other_bases.items()}
        return registration_problems(tmp_path, text, other_bases=entries)

    assert found(moved, cChild="cRoot") == []
    wrong = found(moved, cChild="cOuter::cNode")
    assert len(wrong) == 1 and "derives from cRoot of the engine; OTHER_BASES says cOuter::cNode" in wrong[0]
    stale = found(DECLARED, cChild="cRoot")
    assert len(stale) == 1 and "remove it from OTHER_BASES" in stale[0]
    assert found(DECLARED, cGone="cRoot") == ["OTHER_BASES: cGone is not declared"]


SINGLETON = "template <class T, unsigned N = 1> class MtSingleton : public cRoot {};\n"


def test_registration_template_base(tmp_path):
    layer = "template <class T> class Layer : public cOuter { T value; };\n"
    through = DECLARED.replace("class cChild : public cOuter {", "class cChild : public Layer<int> {")
    assert registration_problems(tmp_path, layer + through) == []

    def found(template):
        return registration_problems(tmp_path, template + through)

    registered = found(layer.replace("T value;", "MT_CLASS(Layer) T value;"))
    assert any("derives from Layer of the engine; registered cOuter of the engine" in f for f in registered)
    wrong = found(layer.replace("public cOuter", "public cRoot"))
    assert "cChild derives from cRoot of the engine; registered cOuter of the engine" in wrong[0]
    nested = through.replace("public Layer<int> {", "public Upper<int> {")
    upper = layer + "template <class T> class Upper : public Layer<T> {};\n"
    stopped = registration_problems(tmp_path, upper + nested)
    assert len(stopped) == 1 and "derives from Layer of the engine; registered cOuter of the engine" in stopped[0]


def test_registration_singleton_layer(tmp_path):
    own = SINGLETON + DECLARED.replace("class cTool : public cRoot {", "class cTool : public MtSingleton<cTool> {")
    assert registration_problems(tmp_path, own) == []
    moved = own.replace("class MtSingleton : public cRoot", "class MtSingleton : public cOuter")
    found = registration_problems(tmp_path, moved)
    assert len(found) == 1 and "derives from cOuter of the engine; registered cRoot of the engine" in found[0]


@pytest.mark.parametrize("head", ["public MtSingleton<cOuter>", "public MtSingleton<app::cTool>"])
def test_registration_singleton_of_another_class(tmp_path, head):
    other = SINGLETON + DECLARED.replace("class cTool : public cRoot {", "class cTool : %s {" % head)
    found = registration_problems(tmp_path, other)
    assert len(found) == 1 and "mercs::cTool derives from MtSingleton<" in found[0] and "not from its own" in found[0]


def test_duplicate_types_leaves_out_third_party(tmp_path):
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    for rel in ("src/game/a.h", "src/zlib/1.2.1/zlib.h", "src/zlib/1.2.3/zlib.h"):
        (tmp_path / rel).parent.mkdir(parents=True, exist_ok=True)
        (tmp_path / rel).write_text("struct A { int x; };\n")
    assert duplicate_types.sources(str(tmp_path)) == ["src/game/a.h"]


def test_game_data():
    assert game_data.problems("src/a.cpp", b"int f() {\n    return 0x12345678;\n}\n") == []
    assert game_data.problems("orig/us/code.bin", b"x")
    assert game_data.problems("docs/a.md", b"\x7fELF\x00")
    assert game_data.problems("include/a.h", ("0x12, " * 40).encode())
    assert game_data.problems("docs/a.md", ("see /" + "Users/someone/file").encode())


def test_lost_match(tmp_path, capsys):
    (tmp_path / "build" / "us").mkdir(parents=True)
    (tmp_path / "config" / "us").mkdir(parents=True)
    report = tmp_path / "build" / "us" / "report.json"

    def rows(addresses):
        return [{"address": "%08x" % a, "name": "f", "unit": "src/a"} for a in addresses]

    def built(*addresses, unmatched=()):
        report.write_text(json.dumps({"functions": rows(addresses), "unmatched": rows(unmatched)}))

    def check(*args):
        return matched_kept.main(["--root", str(tmp_path), *args])

    built(0x100000, 0x100010)
    assert check() == 1  # not listed yet
    assert check("--write") == 0 and check() == 0
    built(0x100000)
    assert check() == 1 and check("--write") == 1
    assert "00100010" in capsys.readouterr().out
    assert check("--write", "--allow-lost", "0x100010") == 0
    built(0x100000, unmatched=[0x100020])
    assert check() == 1  # the other list is out of date
    assert check("--write") == 0 and check() == 0
    assert (tmp_path / "config" / "us" / "unmatched.csv").read_text() == "address,name,unit\n00100020,f,src/a\n"


def test_progress_counts_bytes():
    functions = {0x100000: {"code": 8}, 0x200000: {"code": 100}}
    libraries = {"game": {}, "sdk": {"ranges": [["0x200000", "0x300000"]]}}
    report = {"functions": [{"address": "00100000", "library": "game", "code": 8}]}
    matched, total, rows = progress.summarize(report, functions, libraries)
    assert (matched, total) == (8, 108)
    assert rows == [("game", 8, None, 1), ("sdk", 0, 100, 0)]
    # A game unit's function in the SDK's range is the SDK's.
    report["functions"].append({"address": "00200000", "library": "game", "code": 100})
    assert progress.summarize(report, functions, libraries)[2] == [("game", 8, None, 1), ("sdk", 100, 100, 1)]


@pytest.mark.parametrize(
    "symbol, names",
    [
        ("_ZN8MtObject4vf0CEv", ["MtObject"]),
        ("_ZN9MtVector3C1Ev", ["MtVector3"]),
        ("_ZNK8MtObject5MyDTI11newInstanceEv", ["MtObject", "MyDTI"]),
        ("_ZN7MtArrayIiE3addEv", ["MtArray"]),
        ("_Z6calleri", []),
        ("memcpy", []),
    ],
)
def test_scopes(symbol, names):
    assert symbols.scopes(symbol) == names


def test_symbol_tables(tmp_path):
    (tmp_path / "symbols").mkdir()
    table = tmp_path / "symbols" / "functions.csv"
    table.write_text("vaddr,name,mangled\n00100010,b,\n00100000,a,\n00100000,a,\n")
    assert symbol_tables.main(["--root", str(tmp_path)]) == 1
    assert symbol_tables.main(["--root", str(tmp_path), "--fix"]) == 0
    assert table.read_text() == "vaddr,name,mangled\n00100000,a,\n00100010,b,\n"
    for extra, problem in (("00100010,c,", "00100010 is also"), ("00100020,a,", "a is also")):
        table.write_text("vaddr,name,mangled\n00100000,a,\n00100010,b,\n%s\n" % extra)
        found = symbol_tables.problems(table, "symbols/functions.csv")
        assert len(found) == 1 and problem in found[0]


def _referring(symbols, word, target=None, shndx=1):
    """The contents of a section with one address word, which refers to symbols[1] with this addend."""
    data = {1: struct.pack("<I", word), 2: b"text\0"}
    obj = SimpleNamespace(symbols=symbols, relocations={1: [(0, R_ARM_ABS32, 1)]}, all={})
    obj.elf = SimpleNamespace(data=data.get)
    if target:
        obj.all[shndx] = target(obj)
    return layout._contents(SimpleNamespace(obj=obj, index=1))


def _symbol(name, shndx, value=0, size=0, bind=1):
    return {"name": name, "shndx": shndx, "value": value, "size": size, "bind": bind}


def test_copies_refer_to_one_object_by_its_name_or_its_section():
    def section(address=None, strings=False, name=".bss"):
        return lambda obj: SimpleNamespace(obj=obj, index=2, name=name, address=address, strings=strings)

    none, base = _symbol("", 0, bind=0), _symbol(".bss", 2, bind=0)
    objects = [_symbol("first", 2, 0, 16), _symbol("second", 2, 16, 16), _symbol("local", 2, 32, 16, bind=0)]

    def by_section(word, **kind):
        return _referring([none, base, *objects], word, section(**kind), shndx=2)

    def by_name(name, addend=0):
        return _referring([none, _symbol(name, 0)], addend)

    # The file that defines the object refers to it through its section, placed or not; another by its name.
    for address in (None, 0x1000):
        assert by_section(16, address=address) == by_name("second")
        assert by_section(20, address=address) == by_name("second", 4)
    assert by_section(0) != by_name("second")  # the neighbour
    assert by_section(20) != by_name("second")  # another offset
    # No global symbol holds the offset: a local's, or past the last object.
    for offset in (32, 48):
        assert by_section(offset) != by_name("local") and by_section(offset) != by_name("second", offset - 16)
        assert by_section(offset)[1] == [(0, R_ARM_ABS32, (".bss", offset))]
        assert by_section(offset, address=0x1000)[1] == [(0, R_ARM_ABS32, ("address", 0x1000 + offset))]
    assert by_section(0, strings=True)[1] == [(0, R_ARM_ABS32, ("string", b"text\0"))]


@pytest.mark.parametrize(
    "symbol,name",
    [
        ("_ZN5mercs5cUnit7getNameEv", "mercs::cUnit::getName"),
        ("_ZNK3app5cUnit5MyDTI11newInstanceEv", "app::cUnit::MyDTI::newInstance"),
        ("_ZN5cUnitC1Ev", "cUnit::cUnit"),
        ("_ZN5cUnitD0Ev", "cUnit::~cUnit"),
        ("_Z12FUN_00100000v", "FUN_00100000"),
        ("_ZN5cUnitaSERKS_", None),
        ("memcpy", None),
    ],
)
def test_qualified_names(symbol, name):
    assert symbol_names.qualified(symbol) == name


@pytest.mark.skipif(not shutil.which(symbol_names.CXXFILT), reason="no " + symbol_names.CXXFILT)
def test_misspelled_names():
    rows = [
        ("1", "a::C::set", "_ZN1a1C3setEf"),
        ("2", "a::C::~C", "_ZN1a1CD1Ev"),
        ("3", "a::C::f<1>", "_ZN1a1C1fILj1EEEvf"),  # with a return type and an unsigned argument
        ("4", "floorf", "__hardfp_floorf"),
        ("5", "a::<Func1>", "<Func1>@src/a"),
        ("6", "a::C::x", ""),
    ]
    data = [("7", "_ZTVN1a1CE"), ("8", "__sti___9_a_cpp"), ("9", "_ZGVN1a1C3setE")]

    def check(rows, data):
        return symbol_names.misspelled(rows, data, symbol_names.demangle([r[-1] for r in rows + data if r[-1]]))

    assert check(rows, data) == []
    for row in (
        ("10", "a::C::unwritten", "_ZN1a1C10unwrittenEv"),  # a wrong length, and nothing defines it
        ("11", "a::C::set", "_ZN1a1D3setEf"),  # another class
        ("12", "a::C::se", "_ZN1a1C3setEf"),  # only the start of the name
    ):
        found = check([row], [])
        assert len(found) == 1 and row[2] in found[0]
    found = check([], [("13", "_ZTVN2a1CE")])
    assert len(found) == 1 and "does not demangle" in found[0]


def test_symbol_names():
    defined, referred = {"_ZN1a1C3setEf", "_ZN1a4freeEv"}, {"_ZN1a1C5otherEv"}
    agreeing = [("1", "a::C::set", "_ZN1a1C3setEf"), ("2", "a::C::other", "_ZN1a1C5otherEv")]
    elsewhere = [("3", "a::D::set", "_ZN1a1D3setEf"), ("4", "a::unwritten", "_ZN1a9unwrittenEv"), ("5", "a::C::x", "")]
    assert symbol_names.problems(agreeing + elsewhere, defined, referred, {"a"}) == []
    for row in (
        ("6", "a::C::set", "_ZN1a1C3setEj"),  # another signature
        ("7", "a::C::set", "_ZN2a1C3setEf"),  # a wrong length
        ("8", "a::C::get", "_ZN1a1C3getEv"),  # no such member
    ):
        found = symbol_names.problems([row], defined, referred, {"a"})
        assert len(found) == 1 and row[2] in found[0]
