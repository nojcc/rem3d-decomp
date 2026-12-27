"""link_order: which names of symbols/functions.csv can stand in this order."""

import struct

import link_order

LIBRARIES = {"engine": {"ranges": [["0x1000", "0x2000"]]}, "runtime": {"ranges": [["0x2000", "0x3000"]]}}


def rows(*symbols):
    """Rows of these symbols at rising addresses."""
    return [link_order.read_name(i, s, s) for i, s in enumerate(symbols)]


def fits(*symbols):
    return not link_order.problems(rows(*symbols))


def test_names_rise_with_the_address():
    assert fits("_ZN3Foo3barEv", "_ZN3Foo3bazEv")
    assert not fits("_ZN3Foo3bazEv", "_ZN3Foo3barEv")
    # The whole name is compared, the length's digits first: "8getFrame" sorts after "6getDTI" and "11getMotionNo".
    assert not fits("_ZNK6Motion8getFrameEv", "_ZNK6Motion6getDTIEv")
    assert fits("_ZNK6Motion11getMotionNoEv", "_ZNK6Motion6getDTIEv")
    # Constructors and destructors come after the members; the parameters count too.
    assert fits("_ZN3Foo3barEv", "_ZN3FooC1Ejfff", "_ZN3FooC1Ev", "_ZN3FooD0Ev", "_ZN3FooD1Ev")
    # Of two classes as well, and const members after all the others.
    assert not fits("_ZN19uGrassWindDirectionC1Ev", "_ZN10uGrassWindC1Ev")
    assert not fits("_ZNK5cUnit3getEv", "_ZN5cUnit3setEv")


def test_templates_and_c_names():
    assert fits("_ZN3Foo3barEP7MtArrayI3BarE", "_ZNK3Foo3barEv", "strlen", "_ZN6MtListI3FooE3barEv")
    assert not fits("_ZN6MtListI3FooE3barEv", "_ZN3Foo3barEv")
    assert not fits("zcfree", "_ZN3Foo3barEv")
    assert fits("_Z3barIiEvT_")
    assert rows("_Z3barIiEvT_")[0].section.startswith("t.")


def test_placeholders():
    for symbol in ("FUN_00001000", "_ZN11Unk00001000C1Ev"):
        assert rows(symbol) == [None]
    assert rows("_ZN3Foo11Unk00001000C1Ev", "_ZN5mercs11Unk00001000D1Ev") == [None, None]
    # One disagreement is one line, however many names it is with.
    lines = link_order.problems(rows("_ZN3Foo3zzzEv", "_ZN3Foo3barEv", "_ZN3Foo3bazEv"))
    assert len(lines) == 1 and "3zzz" in lines[0] and "and 1 more" in lines[0]


def test_what_a_placeholder_says():
    """Whether it is free, a member or a const member, and whether it is a template's."""
    free, member, const = "_Z12FUN_00001000v", "_ZN3Foo4vf1CEv", "_ZNK3Foo12FUN_00001000Ev"
    assert [r.section for r in rows(free, member, const)] == ["i._Z#", "i._ZN#", "i._ZNK"]
    assert fits(free, "_Z3barv", member, "_ZN3Aaa3barEv", member, const, "_ZNK3Aaa3barEv", const, "memcpy")
    assert not fits(const, member)
    assert not fits(const, "_ZN5cWind3barEv")
    assert not fits("_ZNK3Foo3barEv", member)
    assert not fits("_ZN3Foo3barEv", free)
    assert not fits("memcpy", member)
    # Nothing of the class or of the name: any two of a kind fit, and so does a longer length of either.
    assert fits("_ZN9zzzzzzzzz3barEv", member, "_ZN9zzzzzzzzz3bazEv")
    assert fits("_ZN3Zzz3barEv", member) and fits(member, "_ZN2nn3barEv")
    assert fits("unk_inflate", member)  # our own name says nothing
    assert rows("_ZNK3Foo12FUN_00001000ILj1EEEvv")[0].section == "t._ZNK"
    assert not fits("_ZN3FooIiE3barEv", const)


def test_names_that_are_ours():
    # The length of a program's outermost name is known, so it sorts against the engine's names.
    assert not fits("_ZN3app3FooC1Ev", "_ZN10MtProperty3barEv")
    assert fits("_ZN10MtProperty3barEv", "_ZN3app3FooC1Ev", "_ZN5mercs3FooC1Ev")
    # Its letters and the namespaces below it are not: only one class's names compare whole.
    assert fits("_ZN5mercs4cZzz3barEv", "_ZN5mercs4cAaa3barEv", "_ZN5cWind3barEv")
    assert not fits("_ZN5mercs4cZzz3bazEv", "_ZN5mercs4cZzz3barEv")
    assert fits("unk_inflate", "adler32")
    assert not fits("unk_inflate", "unk_adler32")


def test_rows_that_are_compared():
    original = bytearray(0x2000)
    struct.pack_into("<I", original, 0x100C - 0x1000, link_order.MOV_R0_R0)  # 0x1008 made a tail call
    functions = {a: {"size": 8, "thumb": False} for a in (0x1000, 0x1008, 0x1010, 0x1018, 0x2000, 0x3000)}
    table = [
        (0x1000, "memcpy", ""),  # a C name before any C++ name
        (0x1008, "Foo::zzz", "_ZN3Foo3zzzEv"),  # moved by the linker
        (0x1010, "Foo::bar", "_ZN3Foo3barEv"),
        (0x1018, "__helper", ""),
        (0x2000, "strlen", ""),  # prebuilt
        (0x3000, "_ZN3Foo3aaaEv", "_ZN3Foo3aaaEv"),  # unassigned code
        (0x1800, "Foo::data", "_ZN3Foo4dataE"),  # not a function
    ]
    found = link_order.compared_rows(table, functions, LIBRARIES, bytes(original), 0x1000)
    assert [r.address for r in found] == [0x1010]


def test_generated_helpers():
    # Their section is i.<Func1>, without the file, and '<' sorts before '_'; "<Func10>" before "<Func1>".
    functions = {a: {"size": 8, "thumb": False} for a in (0x1000, 0x1008, 0x1010)}
    table = [
        (0x1000, "Foo::<Func10>", "<Func10>@src/game/b"),
        (0x1008, "Foo::<Func1>", "<Func1>@src/game/a"),
        (0x1010, "Foo::bar", "_ZN3Foo3barEv"),
    ]
    found = link_order.compared_rows(table, functions, LIBRARIES, bytes(0x2000), 0x1000)
    assert [r.section for r in found] == ["i.<Func10>", "i.<Func1>", "i._ZN3Foo3barEv"]
    assert not link_order.problems(found)
    late = [(0x1000, "Foo::bar", "_ZN3Foo3barEv"), (0x1008, "Foo::<Func1>", "<Func1>@src/game/a")]
    assert link_order.problems(link_order.compared_rows(late, functions, LIBRARIES, bytes(0x2000), 0x1000))


def test_static_initialisers():
    """By the length of the file's name, as a number, and then by the name; the two programs' files are equals."""

    def fits(*files):
        rows = [(i, "__sti___%d_%s_cpp" % (len(f) + 4, f), "src/" + f) for i, f in enumerate(files)]
        return not link_order.problems(link_order.initialiser_rows(rows))

    assert fits("cArea", "cUnit", "uCoord", "uCoord", "uLtFilter", "cGameObjects")
    assert not fits("uCoord", "cArea")
    assert not fits("cResource", "uFilter", "cKillCount")
    assert fits("cResource", "uLtFilter", "cKillCount")
    assert link_order.initialiser_rows([(0, "gShared", "src/a")]) == []
