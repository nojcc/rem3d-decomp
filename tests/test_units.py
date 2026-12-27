"""The parts of the build and the checks that need neither a compiler nor the game."""

import json
import struct

import armlink
import duplicate_types
import game_data
import matched_kept
import progress
import symbol_tables
import words_off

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

    def built(*addresses):
        rows = [{"address": "%08x" % a, "name": "f", "unit": "src/a"} for a in addresses]
        report.write_text(json.dumps({"functions": rows}))

    def check(*args):
        return matched_kept.main(["--root", str(tmp_path), *args])

    built(0x100000, 0x100010)
    assert check() == 1  # not listed yet
    assert check("--write") == 0 and check() == 0
    built(0x100000)
    assert check() == 1 and check("--write") == 1
    assert "00100010" in capsys.readouterr().out
    assert check("--write", "--allow-lost", "0x100010") == 0


def test_progress_counts_bytes():
    functions = {0x100000: {"code": 8}, 0x200000: {"code": 100}}
    report = {"functions": [{"library": "game", "code": 8}]}
    matched, total, rows = progress.summarize(
        report, functions, {"game": {}, "sdk": {"ranges": [["0x200000", "0x300000"]]}}
    )
    assert (matched, total) == (8, 108)
    assert rows == [("game", 8, None, 1), ("sdk", 0, 100, 0)]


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
