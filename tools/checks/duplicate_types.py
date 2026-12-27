#!/usr/bin/env python3
"""duplicate_types.py: each type defined once, and each global and function declared once.

Reads src/ and include/ as text and fails on a struct, class, union or enum name with more than one definition,
and on a global or function declared in more than one place or with more than one type. A function's definition
does not count. Names are told apart by the namespaces, and for types the classes, that they are in.
"""

import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import repo_files  # noqa: E402

C_SUFFIXES = (".c", ".cpp", ".h", ".hpp")
# Sources of other projects, kept as they are; two versions of one repeat every name.
THIRD_PARTY = ("src/zlib",)
KEYWORDS = {"struct", "class", "union", "enum"}
# The fixed-width types' two spellings are one type.
SAME = {
    "uint8_t": "u8", "int8_t": "s8", "uint16_t": "u16", "int16_t": "s16", "uint32_t": "u32", "int32_t": "s32",
    "uint64_t": "u64", "int64_t": "s64", "int": "s32", "float": "f32", "double": "f64",
}  # fmt: skip

COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
DEFINITION = re.compile(r"\b(?:struct|class|union|enum)\s+([A-Za-z_]\w*)\s*(?::(?!:)[^;{()]*)?\{")
TYPEDEF = re.compile(r"\btypedef\s+(?:struct|union|enum)\s*([A-Za-z_]\w*)?\s*\{")
# A prototype without its semicolon: what comes before the name, the name and the parameters.
PROTOTYPE = re.compile(r"([^()=]*[\s*&])([A-Za-z_]\w*)\s*\((.*)\)\s*", re.S)
NOT_A_TYPE = {"return", "typedef", "static", "using", "else", "goto", "delete", "new", "friend"}
EXTERN = re.compile(r"\bextern\s+(?!\")([^;{}()=]*?[\s*&])([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*);")


def blank(text):
    """The text with comments and literals replaced by spaces, so that offsets and lines stay."""
    return COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), text)


def closing(text, i):
    """The index after the brace that closes the one at i."""
    depth = 0
    for m in re.compile(r"[{}]").finditer(text, i):
        depth += 1 if m.group() == "{" else -1
        if depth == 0:
            return m.end()
    return len(text)


# What a brace opens, from the text before it.
NAMESPACE = re.compile(r"\bnamespace\s+([A-Za-z_]\w*)\s*$")
CLASS = re.compile(r"\b(?:struct|class|union)\s+([A-Za-z_]\w*(?:::\w+)*)\s*(?::(?!:)[^;{()]*)?$")
DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)


def spaces(m):
    return re.sub(r"[^\n]", " ", m.group())


def scopes(text):
    """[(start, end, name, is a namespace)] of each namespace and class body, the outer ones first."""
    found, stack = [], []
    last = 0
    for m in re.finditer(r"[{};]", text):
        head = text[last : m.start()]
        last = m.end()
        if m.group() == "{":
            space, cls = NAMESPACE.search(head), CLASS.search(head)
            named = space or cls
            stack.append((m.end(), named.group(1) if named else None, bool(space)))
        elif m.group() == "}" and stack:
            start, name, space = stack.pop()
            if name:
                found.append((start, m.start(), name, space))
    return sorted(found)


def qualified(name, offset, found, namespaces_only=False):
    outer = [n for start, end, n, space in found if start <= offset < end and (space or not namespaces_only)]
    return "::".join([*outer, name])


def definitions(text):
    """(name, offset) of each named type the text defines; a typedef that repeats its tag counts once."""
    text = DIRECTIVE.sub(spaces, text)
    found = []
    typedefs = {}
    for m in TYPEDEF.finditer(text):
        end = closing(text, m.end() - 1)
        alias = re.match(r"\s*([A-Za-z_]\w*)\s*;", text[end:])
        typedefs[m.end()] = (m.group(1), alias.group(1) if alias else None)
    for m in DEFINITION.finditer(text):
        found.append((m.group(1), m.start()))
    for end, (tag, alias) in typedefs.items():
        if alias and alias != tag:
            found.append((alias, end))
    return found


def top_level(text):
    """The text with preprocessor lines and what is in braces blanked, except in namespaces and extern "C"."""
    text = DIRECTIVE.sub(spaces, text)
    out = []
    linkage = []
    for part in re.split(r"([{}])", text):
        inside = not all(linkage)
        if part == "{":
            linkage.append(not inside and bool(re.search(r"\bextern\s*$", out[-1]) or NAMESPACE.search(out[-1])))
        elif part == "}":
            if linkage:
                linkage.pop()
        elif inside:
            part = re.sub(r"[^\n]", " ", part)
        out.append(part)
    return "".join(out)


def prototypes(text):
    """(name, offset) of each function the text declares without defining it."""
    found = []
    end = 0
    for part in re.split(r"([;{}])", top_level(text)):
        start = end + len(part) - len(part.lstrip())
        end += len(part)
        proto = PROTOTYPE.fullmatch(part.strip())
        if not proto or text[end : end + 1] != ";":
            continue
        words = re.findall(r"\w+", proto.group(1))
        # void (*D_1[])(int); is a global that holds functions
        if NOT_A_TYPE & set(words) or "::" in proto.group(1) or proto.group(3).startswith("*"):
            continue
        found.append((proto.group(2), start + proto.start(2)))
    return found


def type_of(words, dims):
    """A declared type in one spelling: no struct keyword, one name per fixed-width type, no first array size."""
    names = [SAME.get(w, w) for w in re.findall(r"\w+|[*&]", words) if w not in KEYWORDS and w != "const"]
    sizes = [re.sub(r"\s", "", d) for d in re.findall(r"\[([^\]]*)\]", dims)]
    return " ".join(names) + ("[]" + "".join("[%s]" % d for d in sizes[1:]) if sizes else "")


def duplicates(paths, root):
    """A line for each type, global or function that is in the files more than once."""
    found = collections.defaultdict(list)  # (kind, name) -> [(place, type)]
    for path in sorted(paths):
        text = blank((Path(root) / path).read_text(errors="replace"))

        def place(i, text=text, path=path):
            return "%s:%d" % (path, text.count("\n", 0, i) + 1)

        inside = scopes(DIRECTIVE.sub(spaces, text))
        for name, i in definitions(text):
            found["type", qualified(name, i, inside)].append((place(i), ""))
        for m in EXTERN.finditer(text):
            found["global", qualified(m.group(2), m.start(), inside, True)].append(
                (place(m.start()), type_of(m.group(1), m.group(3)))
            )
        for name, i in prototypes(text):
            found["function", qualified(name, i, inside, True)].append((place(i), ""))
    return [
        "%s %s is %s %d times: %s"
        % (kind, name, "defined" if kind == "type" else "declared", len(v), ", ".join(p for p, _ in v))
        for (kind, name), v in sorted(found.items())
        if len(v) > 1
    ]


def sources(root):
    """The project's own C and C++ files."""
    excluded = [":(exclude)%s" % d for d in THIRD_PARTY]
    return [p for p in repo_files.files("src", "include", *excluded, root=root) if p.endswith(C_SUFFIXES)]


def main():
    problems = duplicates(sources(repo_files.ROOT), repo_files.ROOT)
    if problems:
        print("\n".join(problems))
        print("Define a type once, in the header that owns it; declare a function or global once, in a header.")
        return 1
    print("duplicate_types: none")
    return 0


if __name__ == "__main__":
    sys.exit(main())
