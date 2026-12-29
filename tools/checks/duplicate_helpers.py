"""duplicate_helpers.py: one definition of each macro, constant, enum and helper function.

A helper is a function with no address in symbols/functions.csv: the game has no copy of it, so two are one too
many. Functions of the game with equal bodies are not reported. The kinds:

    macro         the same name, or the same body, defined twice
    constant      the same name and value, or one distinctive value under several names
    enumerator    one name in two enums
    enum          two enums with the same enumerators
    helper        the same body in two helpers, locals renamed, or only the member names differing
    name          two free helpers with one name and parameters
    magic         a literal for pi, the angle factors, FLT_EPSILON or FLT_MAX outside a constant's definition
    propcode      an MtProperty type or attribute written as a number
    pattern       a type test or a singleton getter written out

Constructors and destructors are not compared.

What it cannot see: copies that differ in the order of statements or in how an expression is written, bodies of
fewer than 6 tokens (12 where member names differ), a helper written out where it is used instead of called, and a
number other than those above that stands for a named constant.
"""

import collections
import csv
import hashlib
import os
import re
import sys

import cxx
from cxx import lex

CONTROL = {"if", "for", "while", "switch", "catch", "return", "sizeof", "do", "else"}
NOT_TYPE = CONTROL | {"delete", "new", "goto", "case", "break", "continue", "throw", "const_cast", "static_cast"}
# A literal that stands for something: value -> what it is. A named definition of the same value is not a finding.
MAGIC = {
    3.14159265: "pi",
    6.2831853: "2*pi",
    1.5707963: "pi/2",
    0.017453292: "degrees to radians",
    57.295779: "radians to degrees",
    1.1920929e-07: "FLT_EPSILON",
    3.4028235e38: "FLT_MAX",
}


PATTERNS = {
    "type test": re.compile(r"^return \w+ -> getDTI \( \) -> isKindOf \( (?:\w+ :: )+DTI \) ;$"),
    "singleton getter": re.compile(r"^return mpInstance ;$"),
}


def match_braces(toks):
    close, stacks = {}, {"{": [], "(": [], "[": []}
    pair = {"}": "{", ")": "(", "]": "["}
    for i, t in enumerate(toks):
        if t.text in stacks:
            stacks[t.text].append(i)
        elif t.text in pair and stacks[pair[t.text]]:
            close[stacks[pair[t.text]].pop()] = i
    return close


Func = collections.namedtuple("Func", "file line scope name qual params body inline static cls local_norm loose")


def no_attribute(h):
    """A statement's head without __attribute__((...)) and __declspec(...), which would look like parameters."""
    out, depth, skip = [], 0, False
    for t in h:
        if t.text in ("__attribute__", "__declspec"):
            skip = True
        elif skip:
            depth += {"(": 1, ")": -1}.get(t.text, 0)
            skip = depth > 0
        else:
            out.append(t)
    return out


def macro_calls(h):
    """How many tokens of a statement's head are macro uses without a semicolon, as MT_NEW_INSTANCE(T) or
    MT_ARRAY_NEW."""
    k = 0
    while k + 1 < len(h) and re.match(r"[A-Z][A-Z0-9]*_[A-Z0-9_]+$", h[k].text):
        depth, n = 0, k + 1
        while h[k + 1].text == "(" and n < len(h):
            depth += {"(": 1, ")": -1}.get(h[n].text, 0)
            n += 1
            if not depth:
                break
        k = n
    return k


def split_top(toks, sep=","):
    out, cur, depth = [], [], 0
    for t in toks:
        if t.text in "([{<":
            depth += 1
        elif t.text in ")]}>":
            depth -= 1
        if t.text == sep and depth == 0:
            out.append(cur)
            cur = []
        else:
            cur.append(t)
    if cur:
        out.append(cur)
    return out


def local_names(body):
    """Names that the body declares: an identifier after a type-like token and before = ; [ ( : , )."""
    names = []
    for i in range(1, len(body) - 1):
        a, b, c = body[i - 1], body[i], body[i + 1]
        if b.kind != "id" or c.text not in ("=", ";", "[", "(", ":", ","):
            continue
        if a.kind == "id" and a.text not in NOT_TYPE:
            if c.text != "(" or (i >= 2 and body[i - 2].text in (";", "{", "}", "const")):
                names.append(b.text)
        elif a.text in ("*", "&", ">") and i >= 2 and (body[i - 2].kind == "id" or body[i - 2].text in ("*", ">")):
            j = i - 2
            while j > 0 and body[j].text not in (";", "{", "}", "("):
                j -= 1
            head = [t.text for t in body[j + 1 : i]]
            if not set(head) & {"=", "+", "-", ".", "->", "return", "?"}:
                names.append(b.text)
    return names


def normalise(params, body):
    """(with params and locals renamed by position, the same with member names renamed too)."""
    rename = {}
    ptypes = []
    for p in split_top(params):
        for k, t in enumerate(p):
            if t.text == "=":
                p = p[:k]
                break
        if len(p) >= 2 and p[-1].kind == "id":
            rename[p[-1].text] = "p%d" % len(rename)
            ptypes.append(" ".join(t.text for t in p[:-1]))
        elif p:
            ptypes.append(" ".join(t.text for t in p))
    for n in local_names(body):
        rename.setdefault(n, "l%d" % len(rename))
    out, loose, members = [], [], {}
    for i, t in enumerate(body):
        prev = body[i - 1].text if i else ""
        s = t.text
        if s == "this" and i + 1 < len(body) and body[i + 1].text == "->":
            continue
        if s == "->" and prev == "this":
            continue
        if t.kind == "id" and s in rename and prev not in (".", "->", "::"):
            s = rename[s]
        out.append(s)
        if t.kind == "id" and re.match(r"(unk[0-9A-F]+|m[A-Z]\w*)$", t.text) and s == t.text:
            s = members.setdefault(s, "f%d" % len(members))
        loose.append(s)
    sig = "(" + ",".join(ptypes) + ")"
    return sig + " " + " ".join(out), sig + " " + " ".join(loose)


def parse(path, text):
    toks, macros = lex(text)
    close = match_braces(toks)
    funcs, enums, consts = [], [], []

    def walk(start, end, scope, cls):
        i = head = start
        while i < end:
            t = toks[i]
            if t.text == "(" or t.text == "[":
                i = close.get(i, i) + 1
                continue
            if t.text == ";":
                head += macro_calls(toks[head:i])
                constant(head, i, scope)
                head = i + 1
            elif t.text == ":" and i > head and toks[i - 1].text in ("public", "private", "protected"):
                head = i + 1
            elif t.text == "{":
                j = close.get(i, end)
                head += macro_calls(toks[head:i])
                h = no_attribute(toks[head:i])
                words = [x.text for x in h]
                paren = next((k for k, x in enumerate(h) if x.text == "("), None)
                if "enum" in words:
                    enum(head, i, j, scope)
                elif "namespace" in words:
                    name = words[-1] if words[-1] != "namespace" else ""
                    walk(i + 1, j, scope + [name], cls)
                elif "extern" in words and paren is None:
                    walk(i + 1, j, scope, cls)
                elif paren is None and set(words) & {"class", "struct", "union"} and "=" not in words:
                    k = next(n for n, x in enumerate(words) if x in ("class", "struct", "union"))
                    rest = []
                    for x in words[k + 1 :]:
                        if x == ":":
                            break
                        rest.append(x)
                    name = [x for x in rest if x not in ("::", "__attribute__") and re.match(r"\w+$", x)]
                    walk(i + 1, j, scope + name[-1:], scope + name[-1:])
                elif paren is not None and ("=" not in words[:paren] or "operator" in words):
                    # a constructor's initialiser list may hold braces only in C++11, which is not used here
                    function(head, paren, i, j, scope, cls)
                else:  # an initialiser
                    i = j + 1
                    continue
                i = j + 1
                head = i
                continue
            i += 1

    def function(head, paren, brace, end, scope, cls):
        h = toks[head:brace]
        words = [x.text for x in h]
        if "operator" in words:
            k = words.index("operator")
            paren = next(n for n in range(k + 2 if words[k + 1] == "(" else k + 1, len(h)) if words[n] == "(")
            name, first = "".join(words[k:paren]), k
        else:
            first = paren - 1
            name = words[first] if first >= 0 else "?"
            if first > 0 and words[first - 1] == "~":
                name, first = "~" + name, first - 1
        quals = []
        k = first - 1
        while k > 0 and words[k] == "::":
            k -= 1
            if words[k] == ">":
                depth = 1
                while depth and k > 0:
                    k -= 1
                    depth += {">": 1, "<": -1}.get(words[k], 0)
                k -= 1
            quals.insert(0, words[k])
            k -= 1
        pend = close.get(head + paren, head + paren) - head
        params = h[paren + 1 : pend]
        body = toks[brace + 1 : end]
        # an initialiser list is part of what a constructor does
        tail = words[pend + 1 :]
        if ":" in tail:
            body = h[pend + 1 + tail.index(":") :] + body
        exact, loose = normalise(params, body)
        owner = (cls or []) + quals if cls else [s for s in scope if s] + quals
        qual = "::".join([s for s in owner if s] + [name])
        funcs.append(
            Func(
                path,
                toks[head].line,
                "::".join(scope),
                name,
                qual,
                len(split_top(params)),
                len(body),
                "inline" in words or bool(cls),
                "static" in words,
                bool(cls or quals),
                exact,
                loose,
            )
        )
        # constants declared in the body
        a = brace + 1
        for n in range(brace + 1, end):
            if toks[n].text in (";", "{", "}"):
                constant(a, n, scope + [name])
                a = n + 1
            if toks[n].text == "enum" and toks[n].kind == "id":
                b = next((m for m in range(n, end) if toks[m].text == "{"), None)
                if b is not None:
                    enum(n, b, close[b], scope + [name])

    def enum(head, brace, end, scope):
        words = [x.text for x in toks[head:brace]]
        k = words.index("enum")
        name = words[k + 1] if k + 1 < len(words) else ""
        items, value = [], -1
        for part in split_top(toks[brace + 1 : end]):
            if not part:
                continue
            expr = " ".join(x.text for x in part[2:])
            if len(part) > 2:
                try:
                    value = int(eval(re.sub(r"(?<=[0-9a-fA-F])[uUlL]+\b", "", expr), {"__builtins__": {}}, {}))
                except Exception:
                    value = None
            elif value is not None:
                value += 1
            items.append((part[0].text, value if value is not None else expr, part[0].line))
        enums.append((path, toks[head].line, "::".join([s for s in scope if s] + [name]), items))

    def constant(a, b, scope):
        h = toks[a:b]
        words = [x.text for x in h]
        if "const" not in words and "constexpr" not in words:
            return
        if "=" not in words:
            return
        k = words.index("=")
        left = words[:k]
        if "(" in left or "operator" in left:
            return
        while left and left[-1] == "]":
            left = left[: len(left) - 1 - left[::-1].index("[")]
        if len(left) < 3 and left[:1] != ["const"]:
            return
        # a pointer to const that is not itself const is a variable
        if "*" in left and left[-2] != "const":
            return
        value = " ".join(words[k + 1 :])
        literal = bool(re.match(r"[-{(]*\s*(\d|\.\d|\")", value)) or (h[-1].kind in ("num", "str"))
        local = bool(scope) and "@" in scope[-1]
        consts.append((path, h[0].line, "::".join(s for s in scope if s), left[-1], value, literal, local))

    walk(0, len(toks), [], None)
    return toks, macros, funcs, enums, consts


def addresses(root):
    """The qualified names that have an address, with the game's and demo's placeholder namespaces off."""
    out = set()
    p = os.path.join(root, "symbols", "functions.csv")
    if os.path.exists(p):
        for row in csv.reader(open(p)):
            if len(row) > 1:
                out.add(row[1])
    return out


def has_address(f, known):
    q = f.qual
    for cand in (q, "mercs::" + q, "app::" + q):
        if cand in known:
            return True
    if f.name.startswith("FUN_"):
        return True
    return False


def digest(s):
    return hashlib.sha1(s.encode()).hexdigest()[:8]


def analyse(sources, known):
    """sources: {path: text}. [(kind, group name, value, [(key, place, qual, address)])]."""
    macros, funcs, enums, consts, magic, propcodes = [], [], [], [], [], []
    for path in sorted(sources):
        toks, m, f, e, c = parse(path, sources[path])
        macros += [(path,) + x for x in m]
        funcs += f
        enums += e
        consts += c
        named = {x[1] for x in c}
        for i, t in enumerate(toks):
            if t.kind == "num" and t.line not in named:
                s = t.text.rstrip("fFlLuU")
                if "." in s or "e" in s.lower() and not s.lower().startswith("0x"):
                    v = float(s)
                    for want, what in MAGIC.items():
                        if abs(v - want) <= want * 3e-6:
                            magic.append((path, t.line, what, t.text))
            if t.text == "MtProperty" and i + 1 < len(toks) and toks[i + 1].text == "(":
                close = match_braces(toks[i + 1 : i + 200])
                args = split_top(toks[i + 2 : i + 1 + close.get(0, 0)])
                # the third argument is a type, a function or the data; the attribute follows it, or the two accessors
                at = 5 if len(args) > 5 and args[3] and args[3][0].text == "&" else 3
                for k in (2, at):
                    if k < len(args) and len(args[k]) == 1 and args[k][0].kind == "num" and args[k][0].text != "0":
                        propcodes.append((path, args[k][0].line, args[k][0].text))
    groups = []

    def add(kind, name, value, rows):
        if rows:
            groups.append((kind, name, value, rows))

    def occ(kind, path, line, qual, addr=False):
        return ("%s %s %s" % (kind, path, qual), "%s:%d" % (path, line), qual, addr)

    # macros
    by_name, by_body = collections.defaultdict(list), collections.defaultdict(list)
    for path, name, params, body, line in macros:
        by_name[name].append((path, line, name, body))
        if body:
            by_body[params + " " + body].append((path, line, name, body))
    for name, v in sorted(by_name.items()):
        if len(v) > 1:
            add("macro", name, v[0][3], [occ("macro", x[0], x[1], x[2]) for x in v])
    for body, v in sorted(by_body.items()):
        if len({x[2] for x in v}) > 1:
            add("macro", "body " + digest(body), body, [occ("macro", x[0], x[1], x[2]) for x in v])
    # constants: one name twice, or one value of a distinctive literal under several names
    by_name, by_value = collections.defaultdict(list), collections.defaultdict(list)
    for c in consts:
        path, line, scope, name, value, literal, _ = c
        if literal:
            by_name[name, value].append(c)
            if re.match(r"(0x[0-9a-fA-F]{3,}|\d{3,}|\d+\.\d+[fF]?( / .*)?|.*3\.14159)", value):
                by_value[value].append(c)
    for (name, value), v in sorted(by_name.items()):
        if len(v) > 1:
            add(
                "constant", name, value, [occ("constant", x[0], x[1], "::".join(filter(None, [x[2], x[3]]))) for x in v]
            )
    for value, v in sorted(by_value.items()):
        if len({x[3] for x in v}) > 1:
            add(
                "constant",
                "value " + value,
                value,
                [occ("constant", x[0], x[1], "::".join(filter(None, [x[2], x[3]]))) for x in v],
            )
    # enums
    by_item, by_set = collections.defaultdict(list), collections.defaultdict(list)
    for path, line, name, items in enums:
        for n, v, at in items:
            by_item[n].append((path, at, name + "::" + n, v))
        if len(items) > 1:
            by_set[tuple((n, str(v)) for n, v, _ in items)].append((path, line, name))
            by_set[("names",) + tuple(sorted(n for n, _, _ in items))].append((path, line, name))
    for n, v in sorted(by_item.items()):
        if len(v) > 1:
            add("enumerator", n, "/".join(str(x[3]) for x in v), [occ("enumerator", x[0], x[1], x[2]) for x in v])
    seen = set()
    for key, v in sorted(by_set.items(), key=str):
        places = tuple(v)
        if len(v) > 1 and places not in seen:
            seen.add(places)
            add("enum", "set " + digest(str(key)), str(key), [occ("enum", *x) for x in v])
    # helpers
    by_exact, by_loose, by_sig = (collections.defaultdict(list) for _ in range(3))
    for f in funcs:
        parts = f.qual.split("::")
        if len(parts) > 1 and parts[-1].lstrip("~") == parts[-2]:
            continue  # a constructor or destructor is its own class's, whatever it holds
        exact_tokens = f.local_norm.split(") ", 1)[-1].split()
        if len(exact_tokens) >= 6:
            by_exact[f.local_norm].append(f)
        if len(exact_tokens) >= 12:
            by_loose[f.loose].append(f)
        if not f.cls:
            by_sig[f.name, f.local_norm.split(") ", 1)[0]].append(f)

    def helper(kind, name, value, v):
        rows = [occ(kind, f.file, f.line, f.qual, has_address(f, known)) for f in v]
        add(kind, name, value, rows)

    done = []
    for body, v in sorted(by_exact.items()):
        if len(v) > 1 and not all(has_address(f, known) for f in v):
            done.append({(f.file, f.line) for f in v})
            helper("helper", v[0].name, body, v)
    for body, v in sorted(by_loose.items()):
        places = {(f.file, f.line) for f in v}
        if len(v) > 1 and not all(has_address(f, known) for f in v) and not any(places <= d for d in done):
            done.append(places)
            helper("helper", v[0].name + " (members differ)", body, v)
    for body, v in sorted(by_exact.items()):
        if len(v) > 1 and all(has_address(f, known) for f in v):
            helper("original", v[0].name, body, v)
    for (name, sig), v in sorted(by_sig.items()):
        free = [f for f in v if not has_address(f, known)]
        if len(free) > 1 and not any({(f.file, f.line) for f in free} <= d for d in done):
            helper("name", name, sig, free)
    # shapes that one template or macro stands for, whatever class they name
    for what, pat in PATTERNS.items():
        v = [f for f in funcs if not has_address(f, known) and pat.search(f.local_norm.split(") ", 1)[-1])]
        if len(v) > 1:
            helper("pattern", what, pat.pattern, v)
    # literals that stand for something
    by_what = collections.defaultdict(list)
    for path, line, what, text in magic:
        by_what[what].append((path, line, what, text))
    for what, v in sorted(by_what.items()):
        add("magic", what, "/".join(sorted({x[3] for x in v})), [occ("magic", x[0], x[1], x[3]) for x in v])
    by_code = collections.defaultdict(list)
    for path, line, text in propcodes:
        by_code[text].append((path, line, text))
    for text, v in sorted(by_code.items()):
        add("propcode", text, text, [occ("propcode", x[0], x[1], x[2]) for x in v])
    return groups


def find_in(files, known=frozenset()):
    """A finding for each place of a group: {path: text}, and the names that have an address."""
    found = {}
    for kind, name, _, rows in analyse(files, known):
        if kind == "original":
            continue
        places = [r[1] for r in rows]
        for _, place, qual, _ in rows:
            path, line = place.rsplit(":", 1)
            others = ", ".join(p for p in places if p != place)
            text = "%s: %s" % (name, "also " + others if others else "written out")
            found[path, int(line), qual, kind] = cxx.Finding(path, int(line), qual, kind, text)
    return sorted(found.values())


def find(root):
    return find_in(cxx.read(root), addresses(root))


ADVICE = "Define it once, where its users can include it; see docs/style.md."

if __name__ == "__main__":
    sys.exit(cxx.main("helpers", find, ADVICE))
