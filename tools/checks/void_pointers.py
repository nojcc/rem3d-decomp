"""void_pointers.py: no void pointer where the type is known.

Reports every declaration of void*, const void* or void** (parameters, returns, fields, locals, globals) and every
static_cast that turns one of a function's or its class's void pointers into a pointer to a class. Raw memory by
definition is not reported: operator new and delete, memAlloc and memFree. Casts and sizeof are not declarations.
A parameter of a function that overrides a virtual does not choose its type and is not reported: the base that
declares the virtual is. That takes a base in scope, found by its class, with a virtual of the same name and number of
parameters whose parameter in that place is a void pointer too.

What it cannot see: a void pointer behind a typedef or a template argument (a type argument declares nothing), a
cast of a call's result, and a cast of a void pointer member that another file's class declares. It takes a function
for an override without comparing the other parameters' types, and reports one whose base is named by a typedef.
"""

import collections
import re
import sys

import cxx
import type_layout
from duplicate_types import DIRECTIVE, blank, spaces

VOID = re.compile(r"\bvoid\b(?:\s*\bconst\b)?\s*\*(?:\s*(?:\bconst\b\s*)?\*)*")
RAW_MEMORY = re.compile(r"(?:^|::)(?:operator\s*(?:new|delete)(?:\s*\[\s*\])?|memAlloc|memFree)$")
CAST = re.compile(r"\bstatic_cast\s*<\s*(?:const\s+)?((?:\w+::)*[A-Za-z_]\w*)\s*\*\s*>\s*\(\s*(\w+)\s*\)")
NUMBERS = {"char", "u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64", "u64", "s64", "bool", "void"}

# scope: the classes and the function it is in. place: a parameter's (index, number of parameters), else None.
Decl = collections.namedtuple("Decl", "line role scope name place")


def open_parens(head):
    """The offsets in head of the '(' that are not closed, the outer ones first."""
    stack = []
    for i, c in enumerate(head):
        if c == "(":
            stack.append(i)
        elif c == ")" and stack:
            stack.pop()
    return stack


def declaration(code, m, start, stack):
    """(role, scope, name, place) of the void pointer matched at m, or None when it declares nothing."""
    head = code[start : m.start()]
    before = re.sub(r"\bconst$", "", head.rstrip()).rstrip()
    after = code[m.end() :]
    if before.endswith("<") and re.search(r"_cast\s*<$", before):
        return None
    if before.endswith("(") and re.match(r"\s*(?:const\s*)?\)", after):
        word = re.search(r"(\w+)\s*$", before[:-1])
        if not word or word.group(1) == "return":
            return None  # a C cast; after a name it is an unnamed parameter
    if re.search(r"\bsizeof\s*\($", before):
        return None
    parens = open_parens(head)
    outer = [s.name for s in stack if s.kind != "namespace" and s.name]
    kind = stack[-1].kind if stack else "namespace"
    following = re.match(
        r"\s*(?:const\b\s*)?((?:[A-Za-z_]\w*::)*(?:operator\s*(?:new|delete)(?:\s*\[\s*\])?|[A-Za-z_]\w*))?\s*(.?)",
        after,
    )
    ident, nxt = following.group(1), following.group(2)
    if parens and cxx.function_name(head) is None and re.search(r"\bfor\s*\($", head[: parens[0] + 1]):
        parens = []
    if parens:
        named = cxx.FUNCTION_NAME.search(head[: parens[0]])
        function = re.sub(r"\s+", " ", named.group(1)) if named else "?"
        index = head[parens[-1] + 1 :].count(",")
        name = ident or "#%d" % index
        if len(parens) > 1:  # a parameter of a function type that is itself a parameter
            via = re.findall(r"\*\s*(\w+)\s*\)", head[parens[0] :])
            name = "%s#%d" % (via[-1] if via else "fn", index)
        typedef = re.search(r"\btypedef\b[^;]*::\s*\*\s*(\w+)\s*\)", head)
        if typedef:
            function = typedef.group(1)
        place = (index, len(cxx.arguments(code, start + parens[0]))) if len(parens) == 1 else None
        return "param", "::".join([*outer, function]), name, place
    if ident and nxt == "(":
        return "return", "::".join([*outer, ident]), ident, None
    if not ident:
        return None  # a type argument or a conversion
    return {"class": "field", "function": "local"}.get(kind, "global"), "::".join(outer), ident, None


def declarations(code):
    """Every declaration of a void pointer in code that is blanked."""
    marks = cxx.scopes(code)
    found = []
    at = 0
    for m in VOID.finditer(code):
        while at + 1 < len(marks) and marks[at + 1][0] <= m.start():
            at += 1
        got = declaration(code, m, *marks[at])
        if got:
            found.append(Decl(code.count("\n", 0, m.start()) + 1, *got))
    return found


def names_of(t):
    """The names a class can be written by: its full name, with or without the outer scopes."""
    parts = t.full.split("::")
    return {"::".join(parts[i:]) for i in range(len(parts))}


class Classes:
    """The class tree of the files, to tell which function overrides which."""

    def __init__(self, files):
        index = type_layout.index(files)
        self.layout = type_layout.Layout(index)
        self.named = collections.defaultdict(list)
        for t in index.order:
            for name in names_of(t):
                self.named[name].append(t)

    def ancestors(self, t):
        seen, stack = [], [t]
        while stack:
            child = stack.pop()
            for words in child.bases:
                base = self.layout.find(words, child, bases=False) or self.layout.find(words, child)
                if base is not None and base not in seen:
                    seen.append(base)
                    stack.append(base)
        return seen

    def overrides(self, decl, declared):
        """Whether the parameter's type is a base's choice. declared: {(scope, place)} of all void parameters."""
        if decl.place is None:
            return False
        owner, _, function = decl.scope.rpartition("::")
        wanted = (function, decl.place[1])

        def declares(t, virtual):
            return any((m[0], m[4]) == wanted and (m[1] or not virtual) for m in t.methods)

        found = [t for t in self.named.get(owner, []) if declares(t, False)]
        return bool(found) and all(
            any(
                declares(base, True)
                and any(("%s::%s" % (name, function), decl.place) in declared for name in names_of(base))
                for base in self.ancestors(t)
            )
            for t in found
        )


def declared_in(text):
    """(the blanked code of a file, its declarations)."""
    code = DIRECTIVE.sub(lambda m: m.group() if "#define" in m.group() else spaces(m), blank(text))
    code = re.sub(r"\\$", " ", code, flags=re.M)
    return code, declarations(code)


def file_findings(path, text, code, decls, classes, declared):
    found = [
        cxx.Finding(path, d.line, "%s %s" % (d.scope, d.name) if d.scope else d.name, d.role, "a void pointer")
        for d in decls
        if not RAW_MEMORY.search(d.scope) and not classes.overrides(d, declared)
    ]
    names = cxx.line_symbols(text)
    for m in CAST.finditer(code):
        target, source = m.groups()
        if target.split("::")[-1] in NUMBERS:
            continue
        line = code.count("\n", 0, m.start()) + 1
        function = names[line - 1]
        owner = function.rsplit("::", 1)[0]
        if any(
            d.name == source and (d.scope == function and d.role in ("param", "local") or d.scope == owner != "")
            for d in decls
        ):
            symbol = "%s %s" % (function, source)
            found.append(cxx.Finding(path, line, symbol, "void-cast", "static_cast of a void pointer to %s" % target))
    return found


def find_in(files):
    parsed = {path: declared_in(text) for path, text in files.items()}
    declared = {(d.scope, d.place) for _, decls in parsed.values() for d in decls if d.place}
    classes = Classes(files)
    return [f for path in sorted(files) for f in file_findings(path, files[path], *parsed[path], classes, declared)]


def find(root):
    return find_in(cxx.read(root))


ADVICE = "Declare the pointer with its type; see docs/style.md."

if __name__ == "__main__":
    sys.exit(cxx.main("void-pointers", find, ADVICE))
