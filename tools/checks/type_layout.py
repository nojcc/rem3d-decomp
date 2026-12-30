"""The layout of every class, struct, union and enum the source declares, worked out from the text.

It follows the ARM C++ ABI as far as the project's code needs: armcc variable-size enums, AAPCS bit fields, the
vtable pointer at 0, __attribute__((aligned(n))). A template is laid out with its default arguments only.
"""

import re

import cxx

PRIM = {
    "void": 0,
    "bool": 1,
    "char": 1,
    "signed char": 1,
    "unsigned char": 1,
    "u8": 1,
    "s8": 1,
    "short": 2,
    "unsigned short": 2,
    "signed short": 2,
    "u16": 2,
    "s16": 2,
    "wchar_t": 2,
    "int": 4,
    "unsigned": 4,
    "unsigned int": 4,
    "signed int": 4,
    "signed": 4,
    "long": 4,
    "unsigned long": 4,
    "u32": 4,
    "s32": 4,
    "float": 4,
    "f32": 4,
    "double": 8,
    "f64": 8,
    "long long": 8,
    "unsigned long long": 8,
    "signed long long": 8,
    "u64": 8,
    "s64": 8,
    "size_t": 4,
    "uint8_t": 1,
    "int8_t": 1,
    "uint16_t": 2,
    "int16_t": 2,
    "uint32_t": 4,
    "int32_t": 4,
    "uint64_t": 8,
    "int64_t": 8,
    "uintptr_t": 4,
    "__int64": 8,
}
SAME = {
    "unsigned char": "u8",
    "signed char": "s8",
    "unsigned short": "u16",
    "short": "s16",
    "signed short": "s16",
    "unsigned": "u32",
    "unsigned int": "u32",
    "int": "s32",
    "signed int": "s32",
    "signed": "s32",
    "long": "s32",
    "unsigned long": "u32",
    "float": "f32",
    "double": "f64",
    "unsigned long long": "u64",
    "long long": "s64",
    "signed long long": "s64",
    "uint8_t": "u8",
    "uint16_t": "u16",
    "uint32_t": "u32",
    "int8_t": "s8",
    "int16_t": "s16",
    "int32_t": "s32",
    "size_t": "u32",
}

QUALIFIERS = {
    "const",
    "volatile",
    "mutable",
    "inline",
    "__inline",
    "__forceinline",
    "explicit",
    "register",
    "__packed",
    "typename",
}


def tokens(text):
    """[(token, line)] with comments and preprocessor lines removed."""
    out = []
    for t in cxx.lex(text)[0]:
        # ">>" closes two template argument lists
        out += [(">", t.line)] * 2 if t.text == ">>" else [(t.text, t.line)]
    return out


# The macros whose use in a class registers it, and the token that says so in the expanded text.
REGISTERS = {"MT_CLASS", "MT_CLASS_COMMON"}
REGISTERED = "@registered"


def definitions(files):
    """{name: (parameters or None, body tokens)} of the macros named in capitals, but not those that paste or quote."""
    found = {}
    for text in files.values():
        for name, params, body, _ in cxx.lex(text)[1]:
            if name.isupper() and "#" not in body:
                names = [p.strip() for p in params[1:-1].split(",")] if params else None
                found[name] = (names, tokens(body))
    return found


def expand(toks, macros, inside=frozenset()):
    """The tokens with each use of a macro replaced by its definition, so that a class has the members its macros
    declare, with or without arguments."""
    out, i = [], 0
    while i < len(toks):
        name, line = toks[i]
        params, body = macros.get(name, (None, None))
        called = params is not None and i + 1 < len(toks) and toks[i + 1][0] == "("
        if body is None or name in inside or (params is not None and not called):
            out.append(toks[i])
            i += 1
            continue
        args = {}
        if called:
            close = match(toks, i + 1)
            args = dict(zip(params, split_top(toks[i + 2 : close])))
            i = close
        i += 1
        if name in REGISTERS:
            out.append((REGISTERED, line))
        replaced = [(t, line) for word, _ in body for t, _ in args.get(word, [(word, line)])]
        out += expand(replaced, macros, inside | {name})
    return out


OPEN = {"(": ")", "[": "]", "{": "}"}


def match(toks, i):
    """Index of the token that closes the bracket at i."""
    want, depth = OPEN[toks[i][0]], 0
    for j in range(i, len(toks)):
        if toks[j][0] == toks[i][0]:
            depth += 1
        elif toks[j][0] == want:
            depth -= 1
            if not depth:
                return j
    return len(toks) - 1


def angle(toks, i):
    """Index of the > that closes the < at i, or None."""
    depth = 0
    for j in range(i, len(toks)):
        t = toks[j][0]
        if t == "<":
            depth += 1
        elif t == ">":
            depth -= 1
            if not depth:
                return j
        elif t in ";{}":
            return None
    return None


class Type:
    def __init__(self, kind, name, scope, path, line):
        self.kind, self.name, self.scope, self.path, self.line = kind, name, scope, path, line
        self.bases, self.members, self.virtuals, self.methods = [], [], [], []
        self.align_attr = 0
        self.consts = {}
        self.typedefs = {}
        self.registered = False
        self.template = None  # [(kind, name, default)]
        self.enumerators = []
        self.layout_cache = None

    @property
    def full(self):
        return "::".join([*self.scope, self.name])


class Index:
    def __init__(self):
        self.types = {}  # full name -> Type
        self.order = []
        self.consts = {}
        self.typedefs = {}
        self.errors = []

    def add(self, t):
        key = t.full
        if key in self.types:
            old = self.types[key]
            if old.members or not t.members:
                key = "%s@%s:%d" % (key, t.path, t.line)
        self.types[key] = t
        self.order.append(t)


# --- parsing ---------------------------------------------------------------


def statements(toks, i, end):
    """Split toks[i:end] into (statement tokens, body range or None)."""
    start = i
    while i < end:
        t = toks[i][0]
        if i == start and t in ("public", "private", "protected") and i + 1 < end and toks[i + 1][0] == ":":
            i += 2
            start = i
        elif i == start and t == REGISTERED:
            i += 1
            yield toks[start:i], None
            start = i
        elif t == ";":
            yield toks[start:i], None
            i += 1
            start = i
        elif t in "([":
            i = match(toks, i) + 1
        elif t == "{":
            j = match(toks, i)
            head = [x[0] for x in toks[start:i]]
            h = strip_template(head)
            if (
                h
                and (
                    h[0] in ("class", "struct", "union", "enum", "namespace")
                    or h[0] == "typedef"
                    or (h[0] == "extern" and len(h) == 2)
                    or (h[0] in ("static", "const") and len(h) > 1 and h[1] in ("class", "struct", "union", "enum"))
                )
                and not function_like(h)
            ):
                # declarators may follow the body
                k = j + 1
                while k < end and toks[k][0] != ";" and h[0] not in ("namespace", "extern"):
                    k += 1
                yield toks[start:i], (i + 1, j, toks[j + 1 : k])
                i = k + 1 if h[0] not in ("namespace", "extern") else j + 1
                start = i
            elif "=" in head and "operator" not in head:
                i = j + 1  # an initialiser
            else:
                # a function body, or a constructor's brace
                yield toks[start:i], (i + 1, j, None)
                i = j + 1
                if i < end and toks[i][0] == ";":
                    i += 1
                start = i
        else:
            i += 1
    if start < end:
        yield toks[start:end], None


def strip_template(head):
    if head[:1] == ["template"] and len(head) > 1 and head[1] == "<":
        depth = 0
        for j in range(1, len(head)):
            depth += {"<": 1, ">": -1}.get(head[j], 0)
            if not depth:
                return head[j + 1 :]
    return head


def function_like(h):
    """A head with a parameter list that is not an attribute."""
    i = 0
    while i < len(h):
        if h[i] in ("__attribute__", "__declspec", "__align"):
            depth, i = 0, i + 1
            while i < len(h):
                depth += {"(": 1, ")": -1}.get(h[i], 0)
                i += 1
                if not depth:
                    break
            continue
        if h[i] == "(":
            return True
        i += 1
    return False


def split_top(toks, sep=","):
    out, cur, depth = [], [], 0
    for t in toks:
        if t[0] in "([{<":
            depth += 1
        elif t[0] in ")]}>":
            depth -= 1
        if t[0] == sep and depth <= 0:
            out.append(cur)
            cur = []
        else:
            cur.append(t)
    out.append(cur)
    return out


def parse(index, toks, i, end, path, scope, cls):
    for stmt, body in statements(toks, i, end):
        parse_statement(index, toks, stmt, body, path, scope, cls)


def parse_statement(index, toks, stmt, body, path, scope, cls):
    while len(stmt) >= 2 and stmt[0][0] in ("public", "private", "protected") and stmt[1][0] == ":":
        stmt = stmt[2:]
    if not stmt:
        if body and body[2] is None:
            return
        return
    words = [t[0] for t in stmt]
    if words == [REGISTERED]:
        if cls is not None:
            cls.registered = True
        return
    template = None
    if words[0] == "template":
        if words[1:2] != ["<"]:
            return  # explicit instantiation
        j = angle(stmt, 1)
        template = []
        for p in split_top(stmt[2:j]):
            w = [t[0] for t in p]
            if not w:
                continue
            default = None
            if "=" in w:
                default = w[w.index("=") + 1 :]
                w = w[: w.index("=")]
            template.append((w[0], w[-1], default))
        stmt = stmt[j + 1 :]
        words = [t[0] for t in stmt]
        if not words:
            return
    if words[0] == "namespace" and body:
        parse(index, toks, body[0], body[1], path, scope + ([words[1]] if len(words) > 1 else []), None)
        return
    if words[0] == "extern" and body and body[2] is not None and len(words) == 2 and words[1].startswith('"'):
        parse(index, toks, body[0], body[1], path, scope, cls)
        return
    if words[0] in ("friend", "using", "extern"):
        return
    typedef = words[0] == "typedef"
    if typedef:
        stmt, words = stmt[1:], words[1:]
    lead = 0
    while lead < len(words) and words[lead] in ("static", "const", "volatile", "mutable"):
        lead += 1
    key = words[lead] if lead < len(words) else None
    if key in ("class", "struct", "union", "enum") and body and body[2] is not None:
        parse_type(index, toks, key, stmt[lead:], body, path, scope, cls, template, typedef, "static" in words[:lead])
        return
    if key == "enum" and body is None and len(words) <= lead + 2:
        return
    if key in ("class", "struct", "union") and body is None and len(words) == lead + 2:
        return  # a forward declaration
    if typedef:
        name = typedef_name(words)
        (cls.typedefs if cls else index.typedefs)[name if cls else "::".join([*scope, name])] = stmt
        return
    if cls is None:
        if words[:2] == ["static", "const"] or words[0] == "const":
            record_const(index.consts, scope, words)
        return
    if words[0] == "static":
        record_const(cls.consts, [], words)
        return
    if is_function(words):
        record_method(cls, words, stmt)
        return
    if body is not None:
        return
    declare(cls, stmt)


def typedef_name(words):
    for i, w in enumerate(words):
        if w == "(" and words[i + 1 : i + 2] == ["*"]:
            return words[i + 2]
        if w == "::" and words[i + 1 : i + 2] == ["*"]:
            return words[i + 2]
    return [w for w in words if re.match(r"[A-Za-z_]", w)][-1]


def record_const(table, scope, words):
    if "=" in words and "const" in words:
        k = words.index("=")
        table["::".join([*scope, words[k - 1]])] = words[k + 1 :]


def is_function(words):
    i, depth = 0, 0
    while i < len(words):
        w = words[i]
        if w == "operator":
            return True
        if w in ("__attribute__", "__declspec", "__align", "sizeof"):
            d, i = 0, i + 1
            while i < len(words):
                d += {"(": 1, ")": -1}.get(words[i], 0)
                i += 1
                if not d:
                    break
            continue
        if w == "[":
            depth += 1
        elif w == "]":
            depth -= 1
        elif w == "<":
            depth += 1
        elif w == ">":
            depth -= 1
        elif w == "(" and depth <= 0:
            nxt = words[i + 1 : i + 4]
            # a pointer to a function or member: ( * name ) or ( T :: * name )
            if nxt[:1] == ["*"] or nxt[1:3] == ["::", "*"]:
                return False
            return True
        i += 1
    return False


def record_method(cls, words, stmt):
    if "operator" in words:
        name = "operator" + words[words.index("operator") + 1]
    else:
        k = words.index("(")
        name = words[k - 1]
        if k > 1 and words[k - 2] == "~":
            name = "~" + name
    args = ""
    if "(" in words:
        k = words.index("(")
        args = " ".join(words[k:])
    const = bool(re.search(r"\)\s*const\b", args))
    count = 0
    if "(" in words:
        k = words.index("(")
        params = split_top(stmt[k + 1 : match(stmt, k)])
        count = 0 if [t[0] for t in params[0]] in ([], ["void"]) else len(params)
    cls.methods.append((name, "virtual" in words, const, stmt[0][1], count))
    if "virtual" in words:
        cls.virtuals.append(name)


def parse_type(index, toks, key, stmt, body, path, scope, cls, template, typedef, static):
    words = [t[0] for t in stmt]
    line = stmt[0][1]
    i, align = 1, 0
    while i < len(words) and words[i] in ("__attribute__", "__declspec", "__packed", "__align", "class"):
        if words[i] in ("__attribute__", "__declspec", "__align"):
            j = match(stmt, i + 1)
            nums = [w for w in words[i:j] if w[0].isdigit()]
            if nums:
                align = int(nums[0], 0)
            i = j + 1
        else:
            i += 1
    name = None
    if i < len(words) and words[i] != ":":
        name = words[i]
        i += 1
        while words[i : i + 1] == ["::"]:
            name += "::" + words[i + 1]
            i += 2
    bases = []
    underlying = None
    if words[i : i + 1] == [":"]:
        for part in split_top(stmt[i + 1 :]):
            w = [t[0] for t in part if t[0] not in ("public", "private", "protected", "virtual")]
            if w:
                bases.append(w)
    tail = body[2] or []
    anonymous = name is None
    if anonymous:
        if typedef and tail:
            name = tail[-1][0]
        else:
            name = "<anon%d>" % line
    nest = [*scope]
    if cls is not None:
        nest = [*cls.scope, cls.name]
    if "::" in name:
        parts = name.split("::")
        nest, name = nest + parts[:-1], parts[-1]
    t = Type(key, name, nest, path, line)
    t.template = template
    t.align_attr = align
    if key == "enum":
        t.anonymous = anonymous
        underlying = bases
        owner = cls.consts if cls else index.consts
        for part in split_top(toks[body[0] : body[1]]):
            w = [x[0] for x in part]
            if not w:
                continue
            expr = w[2:] if w[1:2] == ["="] else None
            t.enumerators.append((w[0], expr))
        t.underlying = underlying
        index.add(t)
        previous = None
        for n, expr in t.enumerators:
            full = n if cls else "::".join([*scope, n])
            owner[full] = expr if expr is not None else ([previous, "+", "1"] if previous else ["0"])
            previous = n
    else:
        t.bases = bases
        t.anonymous = anonymous
        index.add(t)
        parse(index, toks, body[0], body[1], path, scope, t)
    # declarators after the body
    if tail and cls is not None and not typedef and not static:
        declare(cls, [("@" + t.full, line)] + tail)
    elif typedef and tail and not anonymous and tail[-1][0] != name:
        (cls.typedefs if cls else index.typedefs)[tail[-1][0] if cls else "::".join([*scope, tail[-1][0]])] = [
            ("@" + t.full, line),
            tail[-1],
        ]
    elif anonymous and cls is not None and not tail and not typedef and key != "enum":
        cls.members.append({"name": "", "type": ["@" + t.full], "dims": [], "bits": None, "line": line})


def declare(cls, stmt):
    """Add the data members that a member declaration declares."""
    parts = split_top(stmt)
    base = None
    for n, part in enumerate(parts):
        words = [t[0] for t in part]
        if not words:
            continue
        line = part[0][1]
        if "=" in words:
            words = words[: words.index("=")]
        bits = None
        for k, w in enumerate(words):
            if w == ":" and words[k - 1 : k] != [":"]:
                bits = words[k + 1 :]
                words = words[:k]
                break
        dims = []
        while words and words[-1] == "]":
            d = 0
            for k in range(len(words) - 1, -1, -1):
                d += {"]": 1, "[": -1}.get(words[k], 0)
                if not d:
                    dims.insert(0, words[k + 1 : -1])
                    words = words[:k]
                    break
        name, type_words = None, None
        k, depth = -1, 0  # a parenthesis outside template arguments
        for x, w in enumerate(words):
            depth += {"<": 1, ">": -1}.get(w, 0)
            if w == "(" and not depth:
                k = x
                break
        if k >= 0 and (words[k + 1 : k + 2] == ["*"] or "::" in words[k : k + 4]):
            member = "::" in words[k : k + 4]
            j = words.index("*", k) + 1
            while words[j] in ("const", "volatile"):
                j += 1
            name = words[j]
            type_words = ["<memfn>" if member else "<fnptr>"]
            inner = words[j + 1 : words.index(")", j)]
            while inner and inner[-1] == "]":
                k2 = len(inner) - 1 - inner[::-1].index("[")
                dims.insert(0, inner[k2 + 1 : -1])
                inner = inner[:k2]
            if member and words.count("(") < 2:
                type_words = ["<memptr>"]
        else:
            if words and re.match(r"[A-Za-z_]", words[-1]) and (n > 0 or len(words) > 1):
                name = words[-1]
                words = words[:-1]
            if n == 0:
                type_words = words
            else:
                stars = [w for w in words if w in "*&"]
                type_words = [w for w in base if w not in "*&"] + stars
        if n == 0:
            base = type_words
        cls.members.append({"name": name or "", "type": type_words, "dims": dims, "bits": bits, "line": line})


# --- layout ----------------------------------------------------------------


class Layout:
    def __init__(self, index):
        self.ix = index
        self.instances = {}

    def scopes(self, t):
        """The names a type's body can see: itself, its bases, then each enclosing scope."""
        seen = []
        parts = [*t.scope, t.name]
        for n in range(len(parts), -1, -1):
            prefix = "::".join(parts[:n])
            seen.append(prefix)
            owner = self.ix.types.get(prefix)
            hops = 0
            while owner is not None and owner.bases and hops < 20:
                base = self.find(owner.bases[0], owner, bases=False)
                if base is None:
                    break
                seen.append(base.full)
                owner = base
                hops += 1
        return seen

    def find(self, words, ctx, bases=True):
        name = []
        for w in words:
            if w == "<":
                break
            name.append(w)
        written = "".join(name)
        name = written.lstrip(":")
        if name.startswith("@"):
            return self.ix.types.get(name[1:])
        if written.startswith("::"):
            return self.ix.types.get(name)
        prefixes = self.scopes(ctx) if bases else ["::".join([*ctx.scope][:n]) for n in range(len(ctx.scope), -1, -1)]
        for p in prefixes:
            full = p + "::" + name if p else name
            if full in self.ix.types and self.ix.types[full] is not ctx:
                return self.ix.types[full]
        return None

    def typedef(self, name, ctx):
        for p in self.scopes(ctx):
            owner = self.ix.types.get(p)
            if owner and name in owner.typedefs:
                return owner.typedefs[name]
            full = p + "::" + name if p else name
            if full in self.ix.typedefs:
                return self.ix.typedefs[full]
        return None

    def const(self, words, ctx, env, depth=0):
        expr = []
        i = 0
        while i < len(words):
            w = words[i]
            if w == "sizeof":
                j = i + 1
                d, k = 0, j
                while k < len(words):
                    d += {"(": 1, ")": -1}.get(words[k], 0)
                    if not d:
                        break
                    k += 1
                expr.append(str(self.size_align(words[j + 1 : k], ctx, env)[0]))
                i = k + 1
                continue
            if re.match(r"0[xX]|\d", w):
                expr.append(str(int(w.rstrip("uUlL"), 0)))
            elif re.match(r"[A-Za-z_]", w):
                while words[i + 1 : i + 2] == ["::"]:
                    w += "::" + words[i + 2]
                    i += 2
                expr.append(str(self.lookup_const(w, ctx, env, depth)))
            elif w in "+-*/()|&<>" or w == "<<":
                expr.append("//" if w == "/" else w)
            else:
                raise ValueError("constant %r in %s" % (words, ctx.full))
            i += 1
        return eval("".join(expr), {"__builtins__": {}})

    def lookup_const(self, name, ctx, env, depth):
        if env and name in env:
            return env[name]
        if depth > 500:
            raise ValueError("constant " + name)
        for p in self.scopes(ctx):
            owner = self.ix.types.get(p)
            if owner and name in owner.consts:
                return self.const(owner.consts[name], owner, env, depth + 1)
            full = p + "::" + name if p else name
            if full in self.ix.consts:
                return self.const(self.ix.consts[full], ctx, env, depth + 1)
            if "::" in full:
                o, n = full.rsplit("::", 1)
                owner = self.ix.types.get(o)
                if owner and n in owner.consts:
                    return self.const(owner.consts[n], owner, env, depth + 1)
        # enumerators of an enum named as scope
        if "::" in name:
            return self.lookup_const(name.rsplit("::", 1)[1], ctx, env, depth + 1)
        raise ValueError("unknown constant %s in %s" % (name, ctx.full))

    def size_align(self, words, ctx, env):
        words = [w for w in words if w not in QUALIFIERS and w not in ("class", "struct", "union", "enum", "static")]
        if not words:
            raise ValueError("empty type in " + ctx.full)
        if words[-1] in ("*", "&") or "*" in words and words[-1] in ("const", "volatile"):
            return 4, 4
        if words == ["<fnptr>"] or words == ["<memptr>"]:
            return 4, 4
        if words == ["<memfn>"]:
            return 8, 4
        if "(" in words and "<" not in words:  # a function pointer as a template argument
            return (8 if "::" in words else 4), 4
        joined = " ".join(words)
        if joined in PRIM:
            return PRIM[joined], PRIM[joined]
        if env and joined in env and isinstance(env[joined], tuple):
            return self.size_align(env[joined][0], env[joined][1], env[joined][2])
        name = "".join(words[: words.index("<")]) if "<" in words else "".join(words)
        td = self.typedef(name, ctx) if not name.startswith("@") else None
        if td is not None:
            w = [x[0] for x in td]
            if "(" in w:
                return (8 if "::" in w else 4), 4
            if len(w) > 1:
                return self.size_align(w[:-1], ctx, env)
        t = self.find(words, ctx)
        if t is None:
            raise ValueError("unknown type %s in %s (%s:%d)" % (joined, ctx.full, ctx.path, ctx.line))
        args = None
        if "<" in words:
            k = words.index("<")
            depth = 0
            for j in range(k, len(words)):
                depth += {"<": 1, ">": -1}.get(words[j], 0)
                if not depth:
                    break
            args = split_top([(w, 0) for w in words[k + 1 : j]])
            args = [[x[0] for x in a] for a in args]
            if words[j + 1 : j + 2] == ["::"]:
                t = self.ix.types[t.full + "::" + words[j + 2]]
        lay = self.layout(t, self.bind(t, args, ctx, env) if t.template else env)
        return lay["size"], lay["align"]

    def bind(self, t, args, ctx, env):
        out = dict(env or {})
        args = args or []
        for n, (kind, name, default) in enumerate(t.template or []):
            a = args[n] if n < len(args) else default
            if a is None:
                continue
            if kind in ("class", "typename"):
                out[name] = (a, ctx, env)
            else:
                out[name] = self.const(a, ctx, env)
        return out

    def layout(self, t, env=None):
        key = (
            t.full,
            t.path,
            t.line,
            tuple(sorted((k, str(v[0] if isinstance(v, tuple) else v)) for k, v in (env or {}).items())),
        )
        if key in self.instances:
            return self.instances[key]
        if t.kind == "enum":
            values = []
            previous = -1
            for _, expr in t.enumerators:
                previous = self.const(expr, t, env) if expr is not None else previous + 1
                values.append(previous)
            if t.underlying:
                s = self.size_align(t.underlying[0], t, env)[0]
            else:
                lo, hi = min(values, default=0), max(values, default=0)
                s = (
                    1
                    if (lo >= 0 and hi < 256) or (lo >= -128 and hi < 128)
                    else 2
                    if (lo >= 0 and hi < 65536) or (lo >= -32768 and hi < 32768)
                    else 4
                )
            res = {"size": s, "align": s, "dsize": s, "fields": [], "vptr": False, "values": values, "empty": False}
            self.instances[key] = res
            return res
        fields, align, offset, vptr = [], 1, 0, False
        dynamic_base = False
        bases = []
        for words in t.bases:
            b = self.find(words, t, bases=False) or self.find(words, t)
            if b is None:
                td = self.typedef("".join(words), t)
                b = self.find([x[0] for x in td][:-1], t) if td else None
            if b is None:
                raise ValueError("unknown base %s of %s" % (words, t.full))
            benv = env
            if b.template:
                args = None
                if "<" in words:
                    k = words.index("<")
                    args = [[x[0] for x in a] for a in split_top([(w, 0) for w in words[k + 1 : len(words) - 1]])]
                benv = self.bind(b, args, t, env)
            bases.append((b, self.layout(b, benv)))
        if bases:
            dynamic_base = bases[0][1]["vptr"]
        if t.virtuals and not dynamic_base:
            vptr = True
            offset, align = 4, 4
            fields.append(
                {"off": 0, "size": 4, "type": "vptr", "name": "vptr", "bits": None, "from": t.full, "line": t.line}
            )
        vptr = vptr or any(lay["vptr"] for _, lay in bases)
        for _, lay in bases:
            align = max(align, lay["align"])
            if lay["empty"]:
                continue
            offset = (offset + lay["align"] - 1) // lay["align"] * lay["align"]
            for f in lay["fields"]:
                fields.append({**f, "off": f["off"] + offset})
            offset += lay["dsize"]
        union = t.kind == "union"
        bitpos = offset * 8
        high = offset
        for m in t.members:
            type_words = m["type"]
            sz, al = self.size_align(type_words, t, env)
            count = 1
            for d in m["dims"]:
                count *= self.const(d, t, env) if d else 0
            al = max(al, 1)
            if union:
                bitpos = offset * 8
            label = self.spell(type_words, t, env)
            if m["bits"] is not None:
                width = self.const(m["bits"], t, env)
                unit = sz * 8
                if width == 0 or bitpos // unit != (bitpos + width - 1) // unit:
                    bitpos = (bitpos + unit - 1) // unit * unit
                off = bitpos // unit * sz
                fields.append(
                    {
                        "off": off,
                        "size": sz,
                        "type": label,
                        "name": m["name"],
                        "bits": (bitpos - off * 8, width),
                        "from": t.full,
                        "line": m["line"],
                    }
                )
                bitpos += width
                align = max(align, al)
                high = max(high, (bitpos + 7) // 8)
                continue
            off = (bitpos + 7) // 8
            off = (off + al - 1) // al * al
            total = sz * count
            fields.append(
                {
                    "off": off,
                    "size": total,
                    "type": label
                    + "".join("[%d]" % self.const(d, t, env) for d in m["dims"] if d)
                    + ("[]" if any(not d for d in m["dims"]) else ""),
                    "name": m["name"],
                    "bits": None,
                    "from": t.full,
                    "line": m["line"],
                }
            )
            bitpos = (off + total) * 8
            align = max(align, al)
            high = max(high, off + total)
        if t.align_attr:
            align = max(align, t.align_attr)
        dsize = high
        empty = dsize == 0
        size = (max(dsize, 1) + align - 1) // align * align
        # ARM C++ ABI: a base that is plain data keeps its tail padding
        pod = not vptr and not bases and not any(n.startswith(("~", t.name)) or n == "operator=" for n, *_ in t.methods)
        res = {
            "size": size,
            "align": align,
            "dsize": size if pod else max(dsize, 0),
            "fields": fields,
            "vptr": vptr,
            "empty": empty,
            "bases": [b.full for b, _ in bases],
        }
        self.instances[key] = res
        return res

    def spell(self, words, ctx, env):
        words = [w for w in words if w not in QUALIFIERS and w not in ("class", "struct", "union", "enum")]
        stars = ""
        while words and words[-1] in ("*", "&", "const", "volatile"):
            w = words.pop()
            stars = (w if w in "*&" else "") + stars
        joined = " ".join(words)
        if joined in PRIM:
            return SAME.get(joined, joined) + stars
        if env and joined in env and isinstance(env[joined], tuple):
            return self.spell(env[joined][0], env[joined][1], env[joined][2]) + stars
        if words and words[0].startswith("@"):
            return words[0][1:] + stars
        t = self.find(words, ctx) if words and not words[0].startswith("<") else None
        if t is not None and "<" not in words:
            return t.full + stars
        return "".join(words) + stars


def index(files):
    """The types of {path: text}."""
    found = Index()
    macros = definitions(files)
    for path in sorted(files):
        toks = expand(tokens(files[path]), macros)
        parse(found, toks, 0, len(toks), path, [], None)
    return found


def computed(index):
    """[(Type, layout or None)], templates with their default arguments only."""
    lay = Layout(index)
    out = []
    for t in index.order:
        if any(
            d is None for x in (t, index.types.get("::".join(t.scope))) if x is not None for _, _, d in x.template or []
        ):
            out.append((t, None))  # a template without default arguments has no layout of its own
            continue
        try:
            env = lay.bind(t, None, t, None) if t.template else None
            outer = index.types.get("::".join(t.scope))
            if outer is not None and outer.template:
                env = lay.bind(outer, None, outer, None)
            out.append((t, lay.layout(t, env)))
        except (ValueError, KeyError, RecursionError, SyntaxError, ZeroDivisionError) as e:
            index.errors.append("%s (%s:%d): %s" % (t.full, t.path, t.line, e))
            out.append((t, None))
    return out
