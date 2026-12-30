#!/usr/bin/env python3
"""registrations.py: every registered class is declared as the executable registers it.

A class of include/ or src/ that has a registration (MT_CLASS, or a DTI of its own) must be one the executable
registers for its program (no namespace: the engine; mercs: the game; app: the demo), with the registered size and
parent. A class the executable registers must be declared that way, so that nothing derives from an incomplete
declaration or takes its size. The sizes are the compiler's; the registrations are read from code.bin.

A class whose code shows another C++ base than the registered parent is listed in OTHER_BASES, and must derive from
exactly the base listed there. An entry that no longer applies is an error.

A class template declared with MT_CLASS is registered once for each of its arguments, under Name<Argument>. Each
of those registrations is measured and compared as a class is, with the argument spelled as the registration spells
it and looked up from the template's namespace, so the argument must be declared (incomplete will do) in include/.

MtSingleton<T> is a layer the registrations do not mention: a class T that derives from MtSingleton<T> counts as
deriving from MtSingleton's own base. Deriving from the MtSingleton of another class is an error. Any other class
template without a registration is a layer in the same way, one step deep: its base is a plain class.

Exit codes: 0 pass, 1 a class is wrong.
"""

import collections
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent), str(HERE)]
import duplicate_types  # noqa: E402
import ownership  # noqa: E402
import repo_files  # noqa: E402
from elf import Elf  # noqa: E402
from project import BuildError, Project  # noqa: E402

PROGRAMS = {"mercs": 1, "app": 2}  # the namespace of a program's classes; the engine's have neither
NAMES = {0: "the engine", 1: "the game", 2: "the demo"}

# The classes whose C++ base is not the registered parent: full C++ name -> (the base, why).
OTHER_BASES = {
    "mercs::cNeckControl": ("uModel::Constraint", "its vtable holds uModel::Constraint's functions in two slots"),
    "app::cNeckControl": ("uModel::Constraint", "its vtable holds uModel::Constraint's functions in two slots"),
    "rAI::TaskPerformanceInfo": ("cAIResource", "its factory calls cAIResource's constructor"),
    "rAI::TaskPerformanceInfo::LOD": ("cAIResource", "its factory calls cAIResource's constructor"),
    "uActorModel::Constraint": (
        "uModel::Constraint",
        "its vtable has the shape of uConstraint::cConstraint's, which is registered with that parent",
    ),
    "cAIFSM::Core": ("MtObject", "its constructor, destructors and vf10 call nothing of cAIObject's"),
    "mercs::cMerceGatlinggunState": (
        "mercs::cMerceState",
        "the vtables of its subclasses use cMerceState's functions, and they call 0x4f435c, linked among them",
    ),
    "mercs::cMerceChickenState": (
        "mercs::cMerceState",
        "the vtables of its subclasses use the four empty functions cMerceState's other subclasses share",
    ),
    "mercs::rScopeCamera": (
        "mercs::rCameraBase",
        "its factory and destructor call rCameraBase's constructor and destructor",
    ),
    "mercs::uFade": (
        "uImagePlaneFilter",
        "its factory and destructor call uImagePlaneFilter's constructor and destructor",
    ),
}

# The template between a system with one instance and its registered parent.
SINGLETON = "MtSingleton"

# A class's head, before its brace: the name, the first base and that base's first template argument.
HEAD = re.compile(
    r"\b(?:class|struct|union)\s+(?:__attribute__\s*\(\([^{}]*?\)\)\s*)?([A-Za-z_]\w*)\s*"
    r"(?::(?!:)\s*(?:(?:public|protected|private|virtual)\s+)*([\w:]+)(?:\s*<\s*([\w:]+))?[^;{()]*)?$"
)
TEMPLATE = re.compile(r"\btemplate\s*<")
NAMESPACE = duplicate_types.NAMESPACE
MARK = re.compile(r"\bMT_CLASS\s*\(\s*(\w+)\s*\)|\bstatic\s+MyDTI\s+DTI\s*;")


def declarations(paths, root):
    """The classes the files define, and a line for each registration mark that is in none of them."""
    found, stray = [], []
    for path in sorted(paths):
        text = duplicate_types.blank((Path(root) / path).read_text(errors="replace"))
        text = duplicate_types.DIRECTIVE.sub(duplicate_types.spaces, text)
        stack, marked, last = [], [], 0
        for m in re.finditer(r"[{};]|" + MARK.pattern, text):
            if m.group() not in "{};":
                cls = stack[-1] if stack else None
                if cls is None or cls["kind"] != "class" or m.group(1) not in (None, cls["name"]):
                    stray.append("%s:%d: %s is not in the body of its class" % (path, line(text, m), m.group()))
                else:
                    cls["registered"] = True
                last = m.end()
                continue
            head, last = text[last : m.start()], m.end()
            if m.group() == "{":
                space, cls = NAMESPACE.search(head), HEAD.search(head)
                if space:
                    stack.append({"kind": "namespace", "name": space.group(1)})
                elif cls and not re.search(r"\benum\s+(?:class|struct)\b", head):
                    scope = [s["name"] for s in stack if s["kind"] != "block"]
                    spaces = [s["name"] for s in stack if s["kind"] == "namespace"]
                    entry = {"kind": "class", "name": cls.group(1), "base": cls.group(2), "argument": cls.group(3),
                             "registered": False, "scope": scope, "place": "%s:%d" % (path, line(text, m)),
                             "namespaces": spaces, "template": bool(TEMPLATE.search(head))}  # fmt: skip
                    stack.append(entry)
                    marked.append(entry)
                else:
                    stack.append({"kind": "block", "name": None})
            elif m.group() == "}" and stack:
                stack.pop()
        found += marked
    return found, stray


def line(text, match):
    return text.count("\n", 0, match.start()) + 1


def identity(qualified):
    """A C++ name as the registrations have it: (name without the program's namespace, program)."""
    parts = qualified.split("::")
    program = PROGRAMS.get(parts[0], 0)
    return "::".join(parts[1:] if program else parts), program


def base_of(decl, known):
    """The base's full name, looked up as C++ does: from the class outwards, in each enclosing class and its bases."""
    if not decl["base"]:
        return None
    if decl["base"].startswith("::"):
        return decl["base"][2:]
    for depth in range(len(decl["scope"]), -1, -1):
        outer, seen = "::".join(decl["scope"][:depth]), set()
        while outer not in seen:
            seen.add(outer)
            name = "::".join(filter(None, [outer, decl["base"]]))
            if name in known and name != full_name(decl):
                return name
            if outer not in known or not known[outer]["base"]:
                break
            outer = base_of(known[outer], known)
    return decl["base"]


def registered_classes(image):
    """(name, program) -> [(size, parent as (name, program) or None)] from the image's registrations."""
    found = ownership.registrations(image)
    by_object = {r["object"]: (r["name"], r["tag"]) for r in found}
    out = collections.defaultdict(list)
    for r in found:
        out[r["name"], r["tag"]].append((r["size"], by_object.get(r["parent"])))
    return out


def full_name(decl):
    return "::".join([*decl["scope"], decl["name"]])


def one_argument_list(text):
    """Whether text is <...> and nothing after it."""
    depth = 0
    for i, c in enumerate(text):
        depth += {"<": 1, ">": -1}.get(c, 0)
        if depth == 0:
            return i == len(text) - 1 and c == ">"
    return False


def instances(decl, registry):
    """(full name with arguments, registry key) for each registration of the class template decl declares."""
    full = full_name(decl)
    name, program = identity(full)
    return [
        (full + other[len(name) :], (other, p))
        for other, p in sorted(registry)
        if p == program and other.startswith(name + "<") and one_argument_list(other[len(name) :])
    ]


def measured(decls, registry):
    """(name, namespaces, the name as written inside them) of each class whose size is needed."""
    out = []
    for d in decls:
        if not d["registered"]:
            continue
        full = full_name(d)
        names = [name for name, _ in instances(d, registry)] if d["template"] else [full]
        for name in names:
            spaces = d["namespaces"]
            prefix = "".join(s + "::" for s in spaces)
            out.append((name, spaces, name[len(prefix) :]))
    return out


def describe(key):
    return "nothing" if key is None else "%s of %s" % (key[0], NAMES[key[1]])


def problems(decls, registry, sizes, other_bases):
    """A line for each declaration that disagrees with the registry. sizes: full name -> sizeof; other_bases: as
    OTHER_BASES."""
    known = {full_name(d): d for d in decls}
    names = collections.defaultdict(set)
    for name, program in registry:
        names[name].add(program)
    out = []
    for d in decls:
        full = full_name(d)
        key = identity(full)
        where = "%s: %s" % (d["place"], full)
        base = base_of(d, known)
        if base == SINGLETON and SINGLETON in known:
            argument = d["argument"]
            if argument is None or not ("::" + full).endswith("::" + argument):
                out.append("%s derives from %s<%s>, not from its own" % (where, SINGLETON, argument))
            base = base_of(known[SINGLETON], known)
        elif base in known and known[base]["template"] and not known[base]["registered"]:
            base = base_of(known[base], known)
        base = identity(base) if base else None
        targets = [(full, key)] if key in registry else []
        if d["registered"] and d["template"]:
            targets = instances(d, registry)
        if not d["registered"]:
            if key in registry:
                out.append("%s is registered, and declared without MT_CLASS" % where)
            continue
        if not targets:
            if names.get(key[0]):
                registered = ", ".join(NAMES[p] for p in sorted(names[key[0]]))
                out.append("%s is declared for %s and registered for %s" % (where, NAMES[key[1]], registered))
            else:
                out.append("%s has no registration" % where)
            continue
        for name, target in targets:
            where = "%s: %s" % (d["place"], name)
            rows = registry[target]
            if sizes[name] not in {size for size, _ in rows}:
                out.append("%s has size 0x%x; registered 0x%x" % (where, sizes[name], rows[0][0]))
            parents = [parent for _, parent in rows]
            if full not in other_bases:
                if base not in parents:
                    out.append("%s derives from %s; registered %s" % (where, describe(base), describe(parents[0])))
                continue
            listed = identity(other_bases[full][0])
            if base in parents:
                out.append("%s derives from its registered parent: remove it from OTHER_BASES" % where)
            elif base != listed:
                out.append("%s derives from %s; OTHER_BASES says %s" % (where, describe(base), describe(listed)))
    declared = {full_name(d) for d in decls if d["registered"] and identity(full_name(d)) in registry}
    out += ["OTHER_BASES: %s is not declared" % name for name in sorted(set(other_bases) - declared)]
    return out


def size_of(i, spaces, written):
    """An array as large as the class, written inside its namespaces so that a template's argument is found."""
    text = 'extern "C" char size_%d[sizeof(%s)];\nchar size_%d[sizeof(%s)];\n' % (i, written, i, written)
    for space in reversed(spaces):
        text = "namespace %s {\n%s}\n" % (space, text)
    return text


def measure(project, headers, names):
    """name -> sizeof, from an object the default compiler builds of every header. names: as measured() gives."""
    out = project.build / "registrations"
    out.mkdir(parents=True, exist_ok=True)
    source = out / "sizes.cpp"
    source.write_text(
        "".join('#include "%s"\n' % Path(h).relative_to("include").as_posix() for h in sorted(headers))
        + "".join(size_of(i, spaces, written) for i, (_, spaces, written) in enumerate(names))
    )
    settings = project.config["default"]
    compiler = "tools_cache/armcc/%s" % settings["compiler"]
    obj = source.with_suffix(".o")
    cmd = ["wibo", compiler + "/bin/armcc.exe", "-J" + compiler + "/include", "-c", *settings["flags"], "-Iinclude"]
    cmd += [source.relative_to(project.root).as_posix(), "-o", obj.relative_to(project.root).as_posix()]
    r = subprocess.run(cmd, cwd=project.root, capture_output=True, text=True)
    if r.returncode != 0:
        raise BuildError("measuring the classes:\n%s" % (r.stdout + r.stderr).strip())
    sizes = {y["name"]: y["size"] for y in Elf.load(obj).symbols()}
    return {name: sizes["size_%d" % i] for i, (name, _, _) in enumerate(names)}


def main():
    project = Project(repo_files.ROOT)
    paths = [p for p in repo_files.files("src", "include") if p.endswith((".cpp", ".h", ".hpp"))]
    decls, bad = declarations(paths, project.root)
    bad += [
        "%s: %s: a registered class is declared in include/" % (d["place"], full_name(d))
        for d in decls
        if d["registered"] and not d["place"].startswith("include/")
    ]
    headers = [p for p in paths if p.startswith("include/")]
    decls = [d for d in decls if not d["registered"] or d["place"].startswith("include/")]
    registry = registered_classes(ownership.Image(project))
    wanted = measured(decls, registry)
    bad += problems(decls, registry, measure(project, headers, wanted), OTHER_BASES)
    if bad:
        print("\n".join(bad))
        return 1
    print("registrations: %d classes agree" % len(wanted))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        sys.exit("error: %s" % e)
