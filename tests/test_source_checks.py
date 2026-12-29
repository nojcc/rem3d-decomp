"""The checks of typed members and single definitions, on invented source."""

import json

import cxx
import duplicate_layouts
import pytest


def kinds(check, files):
    return [f.kind for f in check.find_in(files)]


# As the project's headers define them, cut down.
MACROS = (
    "#define MT_CLASS_COMMON \\\n  public: \\\n    virtual const MtDTI* getDTI() const { \\\n        return 0; \\\n    }\n"
    "#define MT_CLASS(T) \\\n    MT_CLASS_COMMON; \\\n    static MyDTI DTI;\n"
    "#define MT_ARRAY_NEW static void* operator new[](size_t size);\n"
    "#define MT_HEADER \\\n    u32 magic; \\\n    u32 version;\n"
)


def test_duplicate_layouts_reads_member_macros():
    code = (
        MACROS + "class cA {\n    MT_CLASS_COMMON;\n    MT_ARRAY_NEW\n    u32 a, b;\n};\n"
        "class cB {\n    MT_CLASS(cB)\n    MT_ARRAY_NEW\n    u32 a, b;\n};\n"
    )
    # both are registered classes, and the macro without arguments declares no member
    assert duplicate_layouts.find_in({"include/engine/a.h": code}) == []
    # members that a macro declares count
    code = MACROS + "struct A {\n    MT_HEADER\n};\nstruct B {\n    u32 a, b;\n};\n"
    assert [f.symbol for f in duplicate_layouts.find_in({"include/engine/a.h": code})] == ["A", "B"]


def test_duplicate_layouts():
    files = {
        "include/engine/a.h": "struct Vec {\n    f32 x, y, z;\n};\nstruct Box {\n    Vec min;\n    Vec max;\n};\n",
        "include/game/b.h": "struct Point {\n    float a;\n    float b;\n    float c;\n};\n"
        "struct Flat {\n    f32 v[6];\n};\n",
    }
    assert [f.symbol for f in duplicate_layouts.find_in(files)] == ["Vec", "Box", "Point", "Flat"]


def test_duplicate_layouts_leaves_alone():
    files = {
        # a type and what it holds or derives from; one field; a different layout
        "include/engine/a.h": "struct Pair {\n    u32 a;\n    u32 b;\n};\nstruct Held {\n    Pair pair;\n};\n"
        "struct Base {\n    u32 a, b, c;\n};\nstruct Derived : Base {\n};\nstruct One {\n    u32 a;\n};\nstruct Two {\n    u32 a;\n};\n"
        "struct Wide {\n    u32 a;\n    u16 b;\n};\n",
        # the two programs' classes of one name
        "include/game/b.h": "namespace mercs {\nstruct S {\n    f32 a, b, c;\n};\n}\n",
        "include/game/c.h": "namespace app {\nstruct S {\n    f32 a, b, c;\n};\n}\n",
    }
    assert duplicate_layouts.find_in(files) == []


def test_duplicate_layouts_registered_classes():
    two = "class cA {\n    MT_CLASS(cA)\n    u32 a, b;\n};\nclass cB {\n    MT_CLASS(cB)\n    u32 a, b;\n};\n"
    two = MACROS + two
    assert duplicate_layouts.find_in({"include/engine/a.h": two}) == []
    stand_in = two + "struct Unk {\n    virtual void f();\n    virtual void g();\n    s32 a, b;\n};\n"
    assert [f.symbol for f in duplicate_layouts.find_in({"include/engine/a.h": stand_in})] == ["Unk"]


def test_duplicate_layouts_unknown_type():
    code = "struct S {\n    Missing m;\n};\n"
    assert kinds(duplicate_layouts, {"include/engine/a.h": code}) == ["unknown-layout"]


def write_exceptions(root, data):
    (root / "config" / "us").mkdir(parents=True, exist_ok=True)
    (root / "config" / "us" / "exceptions.json").write_text(json.dumps(data))


def test_exceptions(tmp_path):
    entry = {"file": "a.cpp", "symbol": "f", "kind": "reinterpret-cast", "count": 3, "reason": "arena"}
    write_exceptions(tmp_path, {"offsets": [entry]})
    listed = cxx.load_exceptions(tmp_path, "offsets")
    found = [cxx.Finding("a.cpp", n, "f", "reinterpret-cast", "") for n in range(1, 5)]
    assert cxx.compare(found[:3], listed) == ([], [])
    assert cxx.compare(found, listed) == (found[3:], [])
    assert cxx.compare(found[:1], listed) == ([], [(("a.cpp", "f", "reinterpret-cast"), 2)])


def test_exceptions_need_one_entry_with_a_reason(tmp_path):
    entry = {"file": "a", "symbol": "f", "kind": "k", "reason": "arena"}
    for entries in ([dict(entry, reason=" ")], [entry, entry]):
        write_exceptions(tmp_path, {"offsets": entries})
        with pytest.raises(SystemExit):
            cxx.load_exceptions(tmp_path, "offsets")
