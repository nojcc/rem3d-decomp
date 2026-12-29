"""raw_offsets.py: no field or element reached by an offset from a pointer; give the type a member instead.

Reads the in-scope files as text with comments and literals blanked. Macros are kept, so a cast inside one is found
at its definition. The kinds:

    reinterpret-cast          any, except the retypings that reach nothing (a member function pointer, an accessor
                              registered with MtProperty, the address of a pointer member seen as its base)
    c-cast-pointer            (T*) and (T&) casts
    static-cast-scalar-arith  static_cast to a number or void pointer, then an index or arithmetic
    static-cast-via-void      static_cast<T*>(static_cast<void*>(p)), a reinterpret_cast in two steps
    address-to-integer        (u32)this, (u32)&x
    address-indexed           (&v.x)[i]
    address-plus              &c->unk10 + 2
    member-address-as-array   f32* v = &c->pos.x
    negative-index            p[-1]
    block-op-over-members     memset(&first, 0, sizeof(T) - sizeof(Base))
    offsetof                  any
    byte-pointer-plus         a byte pointer and a fixed number
    offset-helper-call        a macro or inline helper that adds its argument to a cast pointer, given a number
    view-type                 a plain struct of a filler array and then fields that is cast to: another class's fields

A cast of "base + p->offset", where the member's name says it is an offset, reads a place that the data itself
gives and is not reported.

What it cannot see: an index past the end of an array or of one number; a member's address passed on as if it were
the whole struct (f(&rect.l)); arithmetic on a pointer made elsewhere with no cast or literal on the line; casts to
a typedef or a template parameter; a static_cast down or across the class tree to a class that is only a view; a view
struct without a filler at its start, or one whose name another type also has; a helper that takes its offset from
another helper.
"""

import collections
import re
import sys

import cxx
import type_layout
from duplicate_types import DIRECTIVE, blank

SCALAR = r"(?:const\s+)?(?:unsigned\s+)?(?:char|u8|s8|u16|s16|u32|s32|f32|void)\s*\*+"
CHAIN = r"[A-Za-z_]\w*(?:(?:\.|->)\w+)*"

SAFE_TARGET = re.compile(r"(?:::(?:Func|GetResource|SetResource)|\(\s*\w*(?:::\w+)*::\*\s*\).*|^Func)$")
BASE_POINTER = re.compile(r"^(?:MtObject|cResource)\s*\*\*$")
C_CAST = (
    r"(?<![\w>\]])(?<!sizeof)\(\s*(?:const\s+)?(?:unsigned\s+)?(?:struct\s+)?[A-Za-z_][\w:]*(?:\s*<[^<>()]*>)?"
    r"\s*(?<!:)\*+\s*(?:const\s*)?\)\s*(?=[\w(&*])(?!const\b|override\b)"
)
PATTERNS = [
    (kind, re.compile(regex))
    for kind, regex in (
        ("static-cast-scalar-arith",
         r"\bstatic_cast<\s*%s\s*>\s*\((?:[^()]|\([^()]*\))*\)\s*(?:\[|[-+](?!>))" % SCALAR),
        ("static-cast-via-void", r"\bstatic_cast<[^<>]*\*\s*>\s*\(\s*static_cast<\s*(?:const\s+)?void\s*\*"),
        ("c-cast-pointer", C_CAST),
        ("c-cast-reference",
         r"(?<![\w>\]])\(\s*(?:const\s+)?[A-Za-z_][\w:]*\s*&\s*\)\s*(?=[\w(*])(?!const\b)"),
        ("address-to-integer",
         r"(?:\((?:u32|s32|int|uintptr_t|size_t|unsigned(?:\s+int|\s+long)?)\)\s*|\bu32\()(?:this\b|&)"),
        ("address-indexed", r"\(\s*&\s*%s\s*\)\s*(?:\[|[-+](?!>))" % CHAIN),
        ("address-plus", r"(?:^|[=(,{?:;]|\breturn)\s*&\s*%s\s*[-+](?!>)\s*[\w(]" % CHAIN),
        ("member-address-as-array",
         r"\b%s\s*[A-Za-z_]\w*\s*=\s*&\s*(?:[A-Za-z_]\w*(?:\.|->))*[xyzwlrtb]\s*;" % SCALAR),
        ("negative-index", r"[\w\])]\s*\[\s*-\s*(?:0x)?\d"),
        ("block-op-over-members",
         r"\b(?:memset|memcpy|memmove|MtMemclr|MtMemcpy)\s*\(.*\bsizeof\b[^;]*?-\s*sizeof\b"),
        ("offsetof", r"\boffsetof\b"),
    )
]  # fmt: skip
CAST_KINDS = {"reinterpret-cast", "c-cast-pointer", "c-cast-reference"}
NUMBER = r"(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*"
BYTE_LOCAL = re.compile(r"\b(?:char|u8|s8)\s*\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?==|;|\)|,)")
# "+ header->mDataOffset", "+ mOffset": a member named as an offset, not a constant of ours
STORED_OFFSET = re.compile(r"\+\s*(?:(?:\w+(?:->|\.))+\w*(?:[Oo]ffset|Ofs)|m\w*(?:Offset|Ofs))\w*(?![\w(])")
FIXED_PLUS = re.compile(r"[\w\])]\s*\+\s*%s\b" % NUMBER)


def angle(line, i):
    """The text between the < at i and its >."""
    depth = 0
    for j in range(i, len(line)):
        depth += {"<": 1, ">": -1}.get(line[j], 0)
        if depth == 0:
            return line[i + 1 : j]
    return line[i + 1 :]


def cast_kinds(line):
    for m in re.finditer(r"\breinterpret_cast\s*<", line):
        target = angle(line, m.end() - 1).strip()
        rest = line[m.end() + len(target) :]
        if SAFE_TARGET.search(target):
            continue
        # the address of one member, nothing added
        if BASE_POINTER.match(target) and re.match(r"\s*>\s*\(\s*&?\s*%s\s*\)" % CHAIN, rest):
            continue
        yield "reinterpret-cast"


def adds_to_cast(body, name):
    """Whether the body casts a pointer and adds the named parameter to one, or indexes by it."""
    casts = re.search(r"\breinterpret_cast\s*<[^;]*\*|%s" % C_CAST, body)
    return bool(casts and re.search(r"(?:\+\s*\(*|\[\s*\(*)%s\b" % name, body))


def offset_helpers(files):
    """{name: indexes of the parameters that are offsets} of the macros and short functions that add one."""
    found = collections.defaultdict(set)
    macro = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^)]*)\)(.*)", re.S)
    function = re.compile(r"\b(\w+)\s*\(([^()]*)\)\s*(?:const\s*)?\{([^{}]*)\}")
    for text in files.values():
        code = blank(text)
        for d in DIRECTIVE.finditer(code):
            m = macro.match(d.group().replace("\\\n", " "))
            if m:
                for i, p in enumerate(m.group(2).split(",")):
                    if adds_to_cast(m.group(3), p.strip()):
                        found[m.group(1)].add(i)
        for m in function.finditer(DIRECTIVE.sub("", code)):
            if m.group(1) in cxx.NOT_FUNCTIONS:
                continue
            for i, p in enumerate(m.group(2).split(",")):
                n = re.match(r"\s*(?:const\s+)?(?:u16|s16|u32|s32|int|size_t)\s+(\w+)", p)
                if n and adds_to_cast(m.group(3), n.group(1)):
                    found[m.group(1)].add(i)
    return found


def file_findings(path, text, helpers):
    code = blank(text)
    names = cxx.line_symbols(text)
    lines = code.split("\n")
    byte_names = collections.defaultdict(set)  # function -> byte pointer locals and parameters
    for i, line in enumerate(lines):
        byte_names[names[i]].update(BYTE_LOCAL.findall(line))
    found = []
    for i, line in enumerate(lines):
        kinds = list(cast_kinds(line))
        for kind, pattern in PATTERNS:
            kinds += [kind] * len(pattern.findall(line))
        if names[i]:
            for name in sorted(byte_names[names[i]]):
                plus = r"(?<![\w.>])%s\s*\+\s*(?:%s|\(\w+->\w+\s*<<)" % (name, NUMBER)
                kinds += ["byte-pointer-plus"] * len(re.findall(plus, line))
        if STORED_OFFSET.search(line) and not FIXED_PLUS.search(line):
            kinds = [k for k in kinds if k not in CAST_KINDS]
        found += [cxx.Finding(path, i + 1, names[i], kind, line.strip()) for kind in kinds]
    if helpers:
        call = re.compile(r"\b(%s)\s*(?:<[^<>()]*>\s*)?(\()" % "|".join(sorted(helpers)))
        whole = DIRECTIVE.sub(lambda m: m.group() if "#define" not in m.group() else " " * len(m.group()), code)
        for m in call.finditer(whole):
            args = cxx.arguments(whole, m.start(2))
            if any(i < len(args) and re.fullmatch(NUMBER, args[i]) for i in helpers[m.group(1)]):
                i = whole.count("\n", 0, m.start())
                found.append(cxx.Finding(path, i + 1, names[i], "offset-helper-call", lines[i].strip()))
    return found


FILLER = {"u8", "s8", "char", "u16", "s16", "u32", "s32"}
FILLER_NAME = re.compile(r"(?i)unk0*$|_?pad|dummy|filler|_")


def view_types(files):
    """A finding for each plain struct of a filler array and then fields that some cast names."""
    index = type_layout.index(files)
    names = collections.Counter(t.name for t in index.order)
    casts = set()
    for text in files.values():
        code = blank(text)
        casts.update(re.findall(r"\b(?:reinterpret_cast|static_cast)\s*<\s*(?:const\s+)?(?:\w+::)*(\w+)\s*\*", code))
        casts.update(re.findall(r"\(\s*(?:const\s+)?(?:\w+::)*(\w+)\s*\*\s*\)\s*[\w(&]", code))
    found = []
    for t in index.order:
        plain = t.kind != "enum" and not (t.bases or t.registered or t.virtuals)
        # a name that two types share does not say which one a cast means
        if not plain or len(t.members) < 2 or t.name not in casts or names[t.name] > 1:
            continue
        first = t.members[0]
        if first["dims"] and FILLER & set(first["type"]) and FILLER_NAME.match(first["name"]):
            found.append(cxx.Finding(t.path, t.line, t.full, "view-type", "starts with a filler and is cast to"))
    return found


def find_in(files):
    helpers = offset_helpers(files)
    found = [f for path in sorted(files) for f in file_findings(path, files[path], helpers)]
    return found + view_types(files)


def find(root):
    return find_in(cxx.read(root))


ADVICE = "Declare the field and use it; see docs/style.md."

if __name__ == "__main__":
    sys.exit(cxx.main("offsets", find, ADVICE))
