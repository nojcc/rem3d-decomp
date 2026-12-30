"""The checks of typed members and single definitions, on invented source."""

import json
import subprocess

import cxx
import duplicate_helpers
import duplicate_layouts
import pytest
import raw_offsets
import void_pointers


def kinds(check, files):
    return [f.kind for f in check.find_in(files)]


OFFSETS = {
    "reinterpret-cast": "void f(Player* p) { *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 4) -= 10; }",
    "c-cast-pointer": "void f(Player* p) { *(int *)((char *)p + 0x4) -= 10; }",
    "c-cast-reference": "void g(C* c) { use((Vector&)c->x); }",
    "static-cast-scalar-arith": "u32 g(Buffer* b) { return static_cast<u8*>(b->data())[4]; }",
    "static-cast-via-void": "void g(C* c) { use(static_cast<View*>(static_cast<void*>(&c->unk10))); }",
    "address-to-integer": "u32 g() { return read((u32)this + 8); }",
    "address-indexed": "f32 g(V& v, u32 i) { return (&v.x)[i]; }",
    "address-plus": "void g(C* c) { s32* p = &c->unk10 + 2; *p = 0; }",
    "member-address-as-array": "void g(C* c) { const f32* v = &c->lanes.x; use(v[3]); }",
    "negative-index": "u32 g(u32* p) { return p[-1]; }",
    "block-op-over-members": "void g(C* c) { memset(&c->mHP, 0, sizeof(C) - sizeof(Base)); }",
    "offsetof": "u32 g() { return offsetof(C, mHP); }",
    "byte-pointer-plus": "void g() {\n    char* first = get();\n    use(first + 0xa4);\n}",
}


@pytest.mark.parametrize("kind", OFFSETS)
def test_raw_offsets(kind):
    assert kind in kinds(raw_offsets, {"a.cpp": OFFSETS[kind]})


@pytest.mark.parametrize(
    "code",
    [
        "class P { int health; void takeHit() { health -= 10; } };",
        '// *(int*)((char*)p + 4)\n/* (&v.x)[i] */\nconst char* s = "(char*)p";',
        "void f(char*) {}\nvoid g(const u8* p, u32 (*fn)(void*));\ntemplate <class T> T* h(T* (*f)());",
        "u32 n = sizeof(void*) + sizeof(char*) * 2;",
        "void g(C* c) { s32* p = &c->unk10; use(&c->rect, &list[i + 1], a & b + 1); }",
        "void g(C* c) { if (c->unk10 && b) x = c->y - 1; }",
        # accessors registered for a property, and a member pointer seen as its base
        "void g() { add(reinterpret_cast<MtProperty::Func>(&C::f), reinterpret_cast<MtObject**>(&mpParent)); }",
        # offsets the data itself holds
        "Motion* g(Header* h) { return reinterpret_cast<Motion*>(reinterpret_cast<u8*>(h) + h->mMotionOffset); }",
        "u8* g(File* f) { return reinterpret_cast<u8*>(mpBuffer) + mDataOffset; }",
        # an allocator
        "class A { virtual void* memAlloc(u32 size, u32 align); virtual void memFree(void* p); };",
        # a helper that takes no offset
        "Block* at(void* p) { return reinterpret_cast<Block*>(p); }\nvoid g() { at(q)->size = 4; }",
    ],
)
def test_raw_offsets_leaves_alone(code):
    found = raw_offsets.find_in({"a.cpp": code})
    assert [f for f in found if f.line > 1 or not code.startswith("Block*")] == []


def test_raw_offsets_stored_offset_with_a_fixed_part():
    code = "u8* g(H* h) { return reinterpret_cast<u8*>(h) + h->mOffset + 8; }"
    assert kinds(raw_offsets, {"a.cpp": code}) == ["reinterpret-cast"]
    code = "u8* g(H* h) { return reinterpret_cast<u8*>(h) + kHealthOffset; }"
    assert kinds(raw_offsets, {"a.cpp": code}) == ["reinterpret-cast"]


def test_raw_offsets_through_a_macro_or_a_helper():
    files = {
        "a.h": "#define AT(T, p, n) (*reinterpret_cast<T*>(reinterpret_cast<u8*>(p) + (n)))\n"
        "inline s32& word(void* p, u32 n) {\n    return *(s32*)((u8*)p + n);\n}\n",
        "b.cpp": "void f(C* c) {\n    AT(s32, c, 0x44) = 1;\n    word(c, 8) = 2;\n    word(c, i) = 3;\n}\n",
    }
    calls = [(f.file, f.line) for f in raw_offsets.find_in(files) if f.kind == "offset-helper-call"]
    assert calls == [("b.cpp", 2), ("b.cpp", 3)]


def test_raw_offsets_view_type():
    view = "struct View {\n    u8 unk0[0x40];\n    f32 mSpeed;\n};\n"
    use = "void g(C* c) { static_cast<View*>(c->get())->mSpeed = 0; }"
    assert "view-type" in kinds(raw_offsets, {"a.h": view, "b.cpp": use})
    # held by value and never cast to; or only a size, with no field to reach
    assert kinds(raw_offsets, {"a.h": view, "b.cpp": "View gView;"}) == []
    opaque = "struct View {\n    u32 unk0[8];\n};\n"
    assert "view-type" not in kinds(raw_offsets, {"a.h": opaque, "b.cpp": use})


def test_raw_offsets_names_the_function():
    code = "namespace mercs {\nvoid cA::f(void* p)\n{\n    ((int*)p)[1] = 0;\n}\n}\n"
    assert [(f.symbol, f.line) for f in raw_offsets.find_in({"a.cpp": code})] == [("cA::f", 4)]


def test_void_pointers():
    code = (
        "class C {\n    void* mpOwner;\n    void set(const void* data, u32 n);\n    void** table();\n};\n"
        "void C::f(void* p) {\n    static_cast<uPlayer*>(p)->hit();\n}\n"
    )
    found = [(f.symbol, f.kind) for f in void_pointers.find_in({"a.cpp": code})]
    assert found == [
        ("C mpOwner", "field"),
        ("C::set data", "param"),
        ("C::table table", "return"),
        ("C::f p", "param"),
        ("C::f p", "void-cast"),
    ]


def test_void_pointers_leaves_alone():
    code = (
        "class A {\n    void* operator new(size_t size);\n    void operator delete(void* p);\n"
        "    virtual void* memAlloc(u32 size, u32 align);\n    virtual void memFree(void* p);\n};\n"
        "// void* p\n"
        "void f(u8* p, void (*fn)(u32)) {\n    use(static_cast<void*>(p), (void*)p, sizeof(void*));\n"
        "    static_cast<Block*>(memory())->size = 0;\n}\n"
    )
    assert void_pointers.find_in({"a.cpp": code}) == []


def test_void_pointers_of_overrides():
    base = "namespace mercs {\nclass Base {\n    virtual void run(void* context, u32 n);\n};\n}\n"
    derived = (
        "namespace mercs {\nclass Middle : public Base {};\nclass Leaf : public Middle {\n"
        "    void run(void* context, u32 n);\n};\n}\n"
    )
    out_of_line = "namespace mercs {\nvoid Leaf::run(void* context, u32 n) {\n}\n}\n"
    found = void_pointers.find_in({"a.h": base, "b.h": derived, "c.cpp": out_of_line})
    assert [(f.file, f.symbol) for f in found] == [("a.h", "Base::run context")]


@pytest.mark.parametrize(
    "code",
    [
        # the base is not in the files
        "class B : public Elsewhere {\n    void run(void* context);\n};\n",
        # not virtual in the base, another number of parameters, or another type there: no override
        "class A {\n    void run(u8* p);\n};\nclass B : public A {\n    void run(void* context);\n};\n",
        "class A {\n    virtual void run(u8* p, u32 n);\n};\nclass B : public A {\n    void run(void* context);\n};\n",
        "class A {\n    virtual void run(u8* p);\n};\nclass B : public A {\n    void run(void* context);\n};\n",
    ],
)
def test_void_pointers_that_override_nothing(code):
    assert [(f.symbol, f.kind) for f in void_pointers.find_in({"a.h": code})] == [("B::run context", "param")]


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


def test_duplicate_layouts_global_base():
    # a class derived from the global class of its own name, one class in between
    code = (
        "struct S {\n    u32 a, b;\n};\nnamespace n {\nstruct Mid : ::S {\n};\nstruct S : Mid {\n};\n}\n"
        "struct Same {\n    n::S s;\n    u32 c;\n};\nstruct Other {\n    u32 a, b, c;\n};\n"
    )
    assert [f.symbol for f in duplicate_layouts.find_in({"include/engine/a.h": code})] == ["Same", "Other"]


LESSER = "static inline f32 lesser(f32 a, f32 b) {\n    return a < b ? a : b;\n}\n"
HELPERS = {
    "macro": {"a.h": "#define LIMIT 10\n", "b.cpp": "#define LIMIT 10\n"},
    "constant": {"a.h": "const u32 kMax = 100;\n", "b.cpp": "static const u32 kMax = 100;\n"},
    "enumerator": {"a.h": "enum E { A, B };\n", "b.h": "enum F { B = 4, C };\n"},
    "enum": {"a.h": "enum E { A, B };\n", "b.h": "enum F { A, B };\n"},
    "helper": {"a.cpp": LESSER, "b.cpp": "MT_NEW_INSTANCE(A)\n" + LESSER.replace("lesser", "smaller")},
    "name": {
        "a.cpp": "static inline s32 f(s32 a) {\n    return a + 1;\n}\n",
        "b.cpp": "static inline s32 f(s32 a) {\n    return a * 2;\n}\n",
    },
    "pattern": {
        "a.cpp": "static inline bool a(const O* o) {\n    return o->getDTI()->isKindOf(A::DTI);\n}\n",
        "b.cpp": "static inline bool b(const O* o) {\n    return o->getDTI()->isKindOf(B::DTI);\n}\n",
    },
    "magic": {"a.cpp": "f32 f(f32 d) {\n    return d * 0.017453292f;\n}\n"},
    "propcode": {"a.cpp": 'void f() {\n    add(MtProperty(this, "x", &x, 0x2000));\n}\n'},
}


@pytest.mark.parametrize("kind", HELPERS)
def test_duplicate_helpers(kind):
    assert kind in kinds(duplicate_helpers, HELPERS[kind])


def test_duplicate_helpers_leaves_alone():
    files = {
        "a.h": "#ifndef A_H\n#define A_H\nstatic const f32 PI = 3.14159265f;\nenum E { A, B };\n" + LESSER + "#endif\n",
        "b.cpp": "enum F { C, D, G };\nstatic inline f32 cube(f32 x) {\n    return x * x * x;\n}\n",
        # each class's own constructor and destructor
        "c.h": "struct V {\n    V() : x(0.0f), y(0.0f) {\n    }\n    ~V() {\n        release(x, y);\n    }\n};\n"
        "struct W {\n    W() : x(0.0f), y(0.0f) {\n    }\n    ~W() {\n        release(x, y);\n    }\n};\n"
        "struct __attribute__((aligned(8))) P {\n};\nstruct __attribute__((aligned(8))) Q {\n};\n",
    }
    assert duplicate_helpers.find_in(files) == []


def test_duplicate_helpers_with_addresses():
    code = (
        "s32 X::get() {\n    return unk04 + unk08 + unk0C;\n}\ns32 Y::get() {\n    return unk04 + unk08 + unk0C;\n}\n"
    )
    assert duplicate_helpers.find_in({"a.cpp": code}, {"X::get", "Y::get"}) == []
    assert kinds(duplicate_helpers, {"a.cpp": code}) == ["helper", "helper"]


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


def test_command_line(tmp_path, capsys):
    subprocess.run(["git", "init", "-q", str(tmp_path)], check=True)
    for folder in ("src/game", "src/demo", "src/zlib"):
        (tmp_path / folder).mkdir(parents=True)
        (tmp_path / folder / "a.cpp").write_text("void f(void* p);\n")
    run = ["--root", str(tmp_path)]
    assert cxx.main("void-pointers", void_pointers.find, "advice", run) == 1
    assert "src/game/a.cpp:1: f p [param]" in capsys.readouterr().out  # the demo and zlib are left out
    entry = {"file": "src/game/a.cpp", "symbol": "f p", "kind": "param", "reason": "raw bytes"}
    write_exceptions(tmp_path, {"void-pointers": [entry]})
    assert cxx.main("void-pointers", void_pointers.find, "advice", run) == 0
    (tmp_path / "src/game/a.cpp").write_text("void f(u8* p);\n")
    assert cxx.main("void-pointers", void_pointers.find, "advice", run) == 1  # the entry no longer applies
