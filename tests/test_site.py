"""tools/site: the figures of the site and the badges come from the committed tables."""

import json
import re
import subprocess

import call_graph
import export
import function_table
import pytest
from project import BuildError, Project

HEAD = "address,size,code,thumb,kind,group\n"
TABLE = (
    HEAD
    + """00100000,16,12,0,func,main
00100010,3000,3000,0,func,uncertain
00100bc8,8,0,0,data,
00100bd0,4,0,0,pad,
00100c00,16,16,0,func,startup
00100c10,16,16,0,func,demo
00100c20,16,16,0,func,sdk
"""
)
NAMES = """vaddr,name,mangled
00100000,uTool::vf10,_ZN5uTool4vf10Ev
00100010,cPlain::vf10,_ZN6cPlain4vf10Ev
"""
SOURCE = """class cUnit { public: virtual ~cUnit(); };
class uBase : public cUnit {};
class uTool : public uBase {};
class cPlain {};
"""
CALLS = "address,calls\n00100000,00100010 00100c20\n00100010,00100000\n00100c00,00100000\n"


def rows(*addresses):
    return "address,name,unit\n" + "".join("%s,_ZN5uTool4vf10Ev,src/game/a\n" % a for a in addresses)


def git(root, *args, date="2026-01-01T00:00:00+00:00"):
    identity = ["-c", "user.name=a", "-c", "user.email=a@example.com", "-c", "commit.gpgsign=false"]
    env = {"GIT_COMMITTER_DATE": date, "GIT_AUTHOR_DATE": date, "PATH": "/usr/bin:/bin:/usr/local/bin"}
    subprocess.run(["git", *identity, *args], cwd=root, check=True, capture_output=True, env=env)


def project(root, matched=("00100000",), unmatched=()):
    config = root / "config" / "us"
    for folder in (config, root / "symbols", root / "src" / "game" / "game"):
        folder.mkdir(parents=True)
    version = {"code_bin": {"size": "0x1000"}, "segments": {".text": ["0x100000", "0x101000"]}}
    (root / "config" / "versions.json").write_text(json.dumps({"us": version}))
    libraries = {"game": {"ranges": [["0x100000", "0x100c00"]]}}
    (config / "libraries.json").write_text(json.dumps({"libraries": libraries}))
    (config / "functions.csv").write_text(TABLE)
    (config / "matched.csv").write_text(rows(*matched))
    (config / "unmatched.csv").write_text(rows(*unmatched))
    (config / "call_graph.csv").write_text(CALLS)
    (root / "symbols" / "functions.csv").write_text(NAMES)
    (root / "src" / "game" / "a.cpp").write_text(SOURCE)
    git(root, "init", "-q")
    return root


def exported(root):
    out = root / "site"
    assert export.main(["--root", str(root), "--out", str(out)]) == 0
    return {p.name: p.read_text() for p in out.rglob("*") if p.is_file()}


def title(svg):
    return re.search(r"<title[^>]*>(.*)</title>", svg).group(1)


def test_the_headline_counts_only_what_is_in_scope(tmp_path):
    # the demo's match and the SDK's function count in neither number; the data and padding rows are no functions
    files = exported(project(tmp_path, matched=("00100000", "00100c00", "00100c10")))
    head = json.loads(files["site.json"])["headline"]
    assert (head["matched_code"], head["total_code"]) == (28, 3028)
    assert (head["matched_functions"], head["total_functions"], head["source_files"]) == (2, 3, 1)
    assert head["apart"] == [
        {"name": "Revelations demo", "total_code": 16},
        {"name": "Nintendo's SDK", "total_code": 16},
    ]
    assert title(files["code.svg"]) == "Code - 0.92%"
    assert title(files["functions.svg"]) == "Functions - 2 / 3"


def test_the_functions_columns(tmp_path):
    files = exported(project(tmp_path, unmatched=("00100010",)))
    data = json.loads(files["functions.json"])
    assert data["name"] == ["uTool::vf10", "cPlain::vf10", None, None, None]
    assert data["status"] == [0, 1, 2, 2, 2]
    assert [data["groups"][g] for g in data["group"]] == ["game-units", "game-other", "unplaced", "demo", "libraries"]
    assert [data["files"][f] for f in data["file"]][:3] == [
        "game/a",
        "game/a",
        "program not known/no class yet/0x100000",
    ]
    calls = json.loads(files["calls.json"])
    # the first two call each other, so they stand at one height
    assert calls == {"height": [1, 1, 2, 0, 0], "count": [2, 1, 1, 0, 0], "callee": [1, 3, 0, 0]}


def test_the_history_is_the_list_at_each_commit(tmp_path):
    root = project(tmp_path, matched=("00100000", "00100c10"))
    git(root, "add", ".")
    git(root, "commit", "-qm", "Match one")
    (root / "config" / "us" / "matched.csv").write_text(rows("00100000", "00100c00"))
    git(root, "commit", "-qam", "Match another", date="2026-01-02T00:00:00+00:00")
    points = json.loads(exported(root)["site.json"])["history"]
    assert [(p["subject"], p["matched_code"], p["matched_functions"]) for p in points] == [
        ("Match one", 12, 1),
        ("Match another", 28, 2),
    ]


@pytest.mark.parametrize(
    "value, text",
    [(0, "0%"), (0.0712, "0.07%"), (1.25001, "1.3%"), (12.0, "12%"), (12.46, "12.5%"), (100.0, "100%")],
)
def test_percentages(value, text):
    assert export.pct(value) == text


def test_unknown_function_refused(tmp_path):
    with pytest.raises(BuildError):
        function_table.FunctionTable(Project(project(tmp_path, matched=("00100bc8",))))  # a data row


def test_the_call_graph_lists_calls_and_not_references():
    edges = {
        0x10: {0x20: "call", 0x30: "branch", 0x40: "reference", 0x10: "call"},
        0x20: {0x50: "call"},  # no function of the table
        0x30: {0x10: "fall-through"},
    }
    text = call_graph.table(edges, {0x10, 0x20, 0x30, 0x40})
    assert text == "address,calls\n00000010,00000020 00000030\n00000030,00000010\n"
