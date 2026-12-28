"""Tests of tools/groups.py on a small hand-assembled image of two programs."""

import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import groups  # noqa: E402
import ownership  # noqa: E402

BASE = 0x100000
RODATA = 0x101000
BSS = 0x102000
RET = 0xE12FFF1E  # bx lr
STORE_VTABLE = 0xE5801000  # str r1, [r0]
MOV_TAG = 0xE3A0C000  # mov ip, #n
STORE_TAG = 0xE58DC00C  # str ip, [sp, #12]


def branch(at, to, link=False):
    return (0xEB if link else 0xEA) << 24 | (to - (at + 8)) // 4 & 0xFFFFFF


def ldr(at, register, to):
    return 0xE59F0000 | register << 12 | to - (at + 8)


class Program:
    """Functions laid out one after another in .text, and the words of .rodata."""

    def __init__(self):
        self.text, self.rodata, self.rows = [], [], []

    def here(self):
        return BASE + 4 * len(self.text)

    def function(self, words, pool=()):
        address = self.here()
        self.text += [*words, *pool]
        self.rows.append([address, 4 * (len(words) + len(pool)), 4 * len(words), 0, "func"])
        return address

    def data(self, words):
        address = RODATA + 4 * len(self.rodata)
        self.rodata += words
        return address

    def calling(self, *targets):
        at = self.here()
        return self.function([*(branch(at + 4 * i, to, link=True) for i, to in enumerate(targets)), RET])

    def registering(self, register, registration, name, vtable, tag):
        """A static initialiser that registers one class and stores its vtable."""
        at = self.here()
        pool = at + 4 * 8
        words = [ldr(at, 0, pool), ldr(at + 4, 1, pool + 4), MOV_TAG | tag, STORE_TAG]
        words += [branch(at + 16, register, link=True), ldr(at + 20, 1, pool + 8), STORE_VTABLE, RET]
        return self.function(words, [registration, name, vtable])


def build(monkeypatch, listed=()):
    """A game class and a demo class, each with one virtual function, and the groups of everything."""
    p, at = Program(), {}
    entry_size = 2
    p.text, p.rows = [0] * entry_size, []
    for name in (
        "register",
        "game method",
        "demo method",
        "startup helper",
        "named",
        "engine helper",
        "library",
        "guess",
        "unused",
    ):
        at[name] = p.function([RET])
    class_name = p.data([0x41])
    game_vtable = p.data([at["game method"], 0, 0])
    demo_vtable = p.data([at["demo method"], 0, 0])
    at["game initialiser"] = p.registering(at["register"], BSS, class_name, game_vtable, 1)
    start = p.here()
    at["demo initialiser"] = p.registering(at["register"], BSS + 0x24, class_name, demo_vtable, 2)
    p.rows[-1][1:3] = [p.here() - start, 32]
    start = p.here()
    words = [ldr(start, 0, start + 8), branch(start + 4, at["engine helper"])]
    at["plain initialiser"] = p.function(words, [at["named"]])
    p.text[:entry_size] = [branch(BASE, at["library"], link=True), branch(BASE + 4, at["guess"], link=True)]
    p.rows.insert(0, [BASE, 4 * entry_size, 4 * entry_size, 0, "func"])

    table = p.here()
    initialisers = ["game initialiser", "demo initialiser", "plain initialiser"]
    p.text += [(at[n] - (table + 4 * i)) & 0xFFFFFFFF for i, n in enumerate(initialisers)]
    p.rows.append([table, 12, 0, 0, "data"])
    monkeypatch.setattr(ownership, "INIT_TABLE", (table, table + 12))
    monkeypatch.setattr(ownership, "REGISTER", at["register"])

    words = p.text + [0] * ((RODATA - BASE) // 4 - len(p.text)) + p.rodata
    end = RODATA + 4 * len(p.rodata)
    segments = {".text": [BASE, p.here()], ".rodata": [RODATA, end], ".data": [end, end], ".bss": [BSS, BSS + 0x100]}
    one = lambda name, *rest: [hex(at[name]), hex(at[name] + 4), *rest]  # noqa: E731
    config = {
        "libraries": {
            "ranges": [one("library", "sdk", "likely", "r"), one("guess", "nex", "guess", "r")],
            "c_ranges": [],
            "by_referrers": [],
            "thunks": {"range": ["0x0", "0x0"]},
            "replaced_operators": {"range": ["0x0", "0x0"]},
        },
        "programs": {
            "demo_app": {"registration": "0x0"},
            "initialisers": [{"address": hex(at[n]), "program": "demo"} for n in listed],
            "cuts": [],
            "numbers": [],
            "numeric_tables": [],
        },
        "doubtful": [],
    }
    libraries = {"engine": {"ranges": [one("engine helper")]}}
    found = groups.classify(struct.pack("<%dI" % len(words), *words), segments, p.rows, libraries, config)
    at["entry"] = BASE
    return {name: found[a] for name, a in at.items()}


def test_each_program_gets_what_only_it_reaches(monkeypatch):
    found = build(monkeypatch)
    assert found["entry"] == found["game method"] == found["game initialiser"] == "main"
    assert found["demo method"] == "demo"
    assert found["demo initialiser"] == "demo_init"
    assert found["unused"] == "uncertain"


def test_a_library_that_is_only_a_guess_is_uncertain(monkeypatch):
    found = build(monkeypatch)
    assert (found["library"], found["guess"]) == ("sdk", "uncertain")


def test_an_initialiser_that_registers_nothing_is_the_demo_s_only_if_listed(monkeypatch):
    assert build(monkeypatch)["plain initialiser"] == "main"
    found = build(monkeypatch, listed=["plain initialiser"])
    # the demo's initialisers run while the game starts, so what one names is not main's
    assert (found["plain initialiser"], found["named"]) == ("demo_init", "demo")


@pytest.mark.parametrize(
    "owner, guess, verdict, group",
    [
        ("sdk", False, "demo", "sdk"),
        ("sdk", True, "demo", "demo"),
        ("sdk", True, "main", "uncertain"),
        ("unknown", True, "startup", "startup"),
        ("engine", False, "main", "main"),
        (None, False, "uncertain", "uncertain"),
    ],
)
def test_a_library_and_a_program_make_one_group(owner, guess, verdict, group):
    assert groups.combine(owner, guess, verdict) == group


def test_the_narrowest_range_holds_an_address():
    ranges = [(0, 100, "a"), (10, 20, "b")]
    assert [groups.narrowest(ranges, a)[2] for a in (5, 10, 20)] == ["a", "b", "a"]
    assert groups.narrowest(ranges, 100) is None


def test_search_does_not_follow_a_removed_edge():
    edges = {1: {2: "call"}, 2: {3: "call"}}
    assert set(groups.search(edges, [1])) == {1, 2, 3}
    assert set(groups.search(edges, [1], {2: {3}})) == {1, 2}
