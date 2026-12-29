"""The reading of C++ source as text that the source checks share: the files, tokens, scopes and exceptions.

A check looks at the project's own code (IN_SCOPE) and reports findings, each with a file, a symbol and a kind.
config/us/exceptions.json lists the findings that are allowed, with a reason each; a finding beyond what is listed
fails, and so does an entry that allows more than there is.
"""

import argparse
import bisect
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import repo_files  # noqa: E402
from duplicate_types import C_SUFFIXES, DIRECTIVE, blank, spaces  # noqa: E402

IN_SCOPE = ("src/engine", "src/game", "include/engine", "include/game", "include/sdk", "include/nex",
            "include/types.h")  # fmt: skip
EXCEPTIONS = "config/us/exceptions.json"

Finding = collections.namedtuple("Finding", "file line symbol kind text")


def read(root, paths=IN_SCOPE):
    """{path: text} of the C and C++ files under the paths."""
    return {
        p: (Path(root) / p).read_text(errors="replace")
        for p in sorted(repo_files.files(*paths, root=root))
        if p.endswith(C_SUFFIXES)
    }


# --- tokens ------------------------------------------------------------------

TOKEN = re.compile(
    r"(?P<ws>\s+)|(?P<com>//[^\n]*|/\*.*?\*/)|(?P<str>\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*')"
    r"|(?P<pp>(?m:^)[ \t]*\#(?:[^\n]*\\\n)*[^\n]*)"
    r"|(?P<num>(?:0[xX][0-9a-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)[uUlLfF]*)"
    r"|(?P<id>[A-Za-z_]\w*)"
    r"|(?P<op>::|->\*|->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|\.\.\.|.)",
    re.S,
)
Tok = collections.namedtuple("Tok", "kind text line")


def lex(text):
    """(tokens, [(name, parameters, body, line)] of the macros), without comments, directives and include guards."""
    toks, macros, line = [], [], 1
    for m in TOKEN.finditer(text):
        kind, s = m.lastgroup, m.group()
        if kind == "pp":
            d = re.match(r"\s*#\s*define\s+(\w+)(\([^)]*\))?(.*)", s.replace("\\\n", " "), re.S)
            if d:
                body = " ".join(re.sub(r"//.*|/\*.*?\*/", "", d.group(3)).split())
                if not (re.search(r"_H(PP)?_?$", d.group(1)) and not body):
                    macros.append((d.group(1), d.group(2) or "", body, line))
        elif kind not in ("ws", "com"):
            toks.append(Tok(kind, s, line))
        line += s.count("\n")
    return toks, macros


def arguments(text, i):
    """The arguments, or parameters, between the ( at i and its )."""
    out, depth, start = [], 0, i + 1
    for j in range(i, len(text)):
        if text[j] in "([{<":
            depth += 1
        elif text[j] in ")]}>" and text[j - 1 : j + 1] != "->":
            depth -= 1
            if not depth:
                return [*out, text[start:j].strip()]
        elif text[j] == "," and depth == 1:
            out.append(text[start:j].strip())
            start = j + 1
    return []


# --- scopes ------------------------------------------------------------------

ATTRIBUTE = re.compile(r"\b(?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|__declspec\s*\([^()]*\))")
ACCESS = re.compile(r"\b(?:public|private|protected)\s*:(?!:)")
# MT_CLASS(x), MT_ARRAY_NEW and other macro uses on a line of their own
MACRO_LINE = re.compile(r"^[ \t]*[A-Z][A-Z0-9]*_[A-Z0-9_]+(?:\([^\n]*\))?[ \t]*;?[ \t]*$", re.M)
CLASS_HEAD = re.compile(r"\b(?:class|struct|union)\s+([A-Za-z_]\w*(?:::\w+)*)\s*(?::(?!:)[^;{()]*)?$")
NAMESPACE_HEAD = re.compile(r"\b(?:namespace(?:\s+\w+)?|extern)\s*$")
FUNCTION_NAME = re.compile(
    r"((?:[A-Za-z_]\w*::)*(?:operator\s*(?:(?:new|delete)\s*(?:\[\s*\])?|\[\]|\(\)|[^\s\w(]+)|~?[A-Za-z_]\w*))\s*$"
)
NOT_FUNCTIONS = {"if", "for", "while", "switch", "return", "sizeof", "catch"}

Scope = collections.namedtuple("Scope", "kind name start")  # kind: class, namespace or function; start: its head


def function_name(head):
    """The name before the first '(' of a head that names a function, or None."""
    head = MACRO_LINE.sub("", head)
    for m in re.finditer(r"\(", head):
        name = FUNCTION_NAME.search(head[: m.start()])
        if name and name.group(1) not in NOT_FUNCTIONS:
            return re.sub(r"\s+", " ", name.group(1))
    return None


def scopes(code):
    """[(offset, stack of Scope)]: the braces around the text from each offset on. A statement or a head begins at
    every offset. The code must be blanked of comments, literals and directives."""
    stack = []
    marks = [(0, ())]
    depth = 0  # parentheses: a ';' inside them ends nothing
    last = 0
    for m in re.finditer(r"[(){};]", code):
        c = m.group()
        if c == "(":
            depth += 1
        elif c == ")":
            depth = max(0, depth - 1)
        elif c == "{":
            raw = code[last : m.start()]
            head = ACCESS.sub("", ATTRIBUTE.sub("", raw))
            start = last + len(raw) - len(raw.lstrip())
            cls = CLASS_HEAD.search(head)
            if cls:
                stack.append(Scope("class", cls.group(1), start))
            elif NAMESPACE_HEAD.search(head):
                stack.append(Scope("namespace", None, start))
            else:
                inside = any(s.kind == "function" for s in stack)
                stack.append(Scope("function", None if inside else function_name(head), start))
            depth = 0
            last = m.end()
            marks.append((last, tuple(stack)))
        elif c == "}":
            if stack:
                stack.pop()
            last = m.end()
            marks.append((last, tuple(stack)))
        elif depth == 0:
            last = m.end()
            marks.append((last, tuple(stack)))
    return marks


def qualified(stack):
    """The name of the classes and the function around a place, namespaces left out."""
    return "::".join(s.name for s in stack if s.kind != "namespace" and s.name)


def line_symbols(text):
    """For each line of a file, the function or macro it is in ("" outside any)."""
    code = blank(text)
    macros = {}
    for m in DIRECTIVE.finditer(code):
        define = re.match(r"\s*#\s*define\s+(\w+)", m.group())
        if define:
            first = code.count("\n", 0, m.start())
            for i in range(first, first + m.group().count("\n") + 1):
                macros[i] = define.group(1)
    code = DIRECTIVE.sub(spaces, code)
    lines = code.split("\n")
    marks = scopes(code)
    starts = [offset for offset, _ in marks]
    names = [""] * len(lines)
    offset = 0
    for i, line in enumerate(lines):
        # the innermost scope open anywhere on the line that lies in a function
        for k in range(
            max(bisect.bisect_right(starts, offset) - 1, 0), bisect.bisect_right(starts, offset + len(line))
        ):
            if any(s.kind == "function" for s in marks[k][1]):
                names[i] = qualified(marks[k][1])
        offset += len(line) + 1
    # a head on lines of its own belongs to the function too
    for offset, stack in marks:
        if stack and stack[-1].kind == "function":
            for i in range(code.count("\n", 0, stack[-1].start), code.count("\n", 0, offset) + 1):
                names[i] = names[i] or qualified(stack)
    for i, name in macros.items():
        names[i] = name
    return names


# --- exceptions --------------------------------------------------------------


def load_exceptions(root, check):
    """{(file, symbol, kind): (count, reason)} of one check."""
    path = Path(root) / EXCEPTIONS
    data = json.loads(path.read_text()) if path.exists() else {}
    out = {}
    for e in data.get(check, []):
        key = (e["file"], e["symbol"], e["kind"])
        if not e.get("reason", "").strip():
            raise SystemExit("%s: no reason: %s" % (EXCEPTIONS, json.dumps(e)))
        if key in out:
            raise SystemExit("%s: listed twice: %s" % (EXCEPTIONS, json.dumps(e)))
        out[key] = (e.get("count", 1), e["reason"])
    return out


def compare(findings, exceptions):
    """(findings that no entry covers, [(entry key, how many it allows too many)])."""
    left = {key: count for key, (count, _) in exceptions.items()}
    new = []
    for f in findings:
        key = (f.file, f.symbol, f.kind)
        if left.get(key, 0):
            left[key] -= 1
        else:
            new.append(f)
    return new, sorted((key, n) for key, n in left.items() if n)


def main(check, find, advice, argv=None):
    """The command line of a check. find(root) returns its findings."""
    ap = argparse.ArgumentParser(description="%s: see the module's docstring." % check)
    ap.add_argument("--root", default=str(repo_files.ROOT))
    ap.add_argument("--all", action="store_true", help="print every finding, listed or not")
    args = ap.parse_args(argv)
    exceptions = load_exceptions(args.root, check)
    findings = find(args.root)
    new, stale = compare(findings, exceptions)
    for f in findings if args.all else new:
        print("%s:%d: %s [%s] %s" % (f.file, f.line, f.symbol or "(file)", f.kind, f.text))
    for (path, symbol, kind), n in stale:
        print(
            "%s: %s [%s] of %s allows %d more than there are: lower or remove it" % (path, symbol, kind, EXCEPTIONS, n)
        )
    if new:
        print(advice)
    print("%s: %d findings, %d not listed, %d listed in vain" % (check, len(findings), len(new), len(stale)))
    return 1 if new or stale else 0
