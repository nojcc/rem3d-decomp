"""badges: the numbers come from the function table and a current report, and are formatted and compared."""

import json
import subprocess

import badges
import pytest

TABLE = """address,size,code,thumb,kind
00100000,16,12,0,func
00100010,3000,3000,0,func
00100bc8,8,0,0,data
00100bd0,4,0,0,pad
"""


def project(root, matched=("00100000",), reported=("00100000",), codes=None):
    codes = codes or {"00100000": 12, "00100010": 3000}
    (root / "config" / "us").mkdir(parents=True, exist_ok=True)
    version = {"code_bin": {"size": "0x1000"}, "segments": {".text": ["0x100000", "0x101000"]}}
    (root / "config" / "versions.json").write_text(json.dumps({"us": version}))
    (root / "config" / "us" / "libraries.json").write_text(json.dumps({"libraries": {"game": {}}}))
    (root / "config" / "us" / "functions.csv").write_text(TABLE)
    rows = "".join("%s,f,src/a\n" % a for a in matched)
    (root / "config" / "us" / "matched.csv").write_text("address,name,unit\n" + rows)
    (root / "build" / "us").mkdir(parents=True, exist_ok=True)
    functions = [{"address": a, "name": "f", "unit": "src/a", "library": "game", "code": codes[a]} for a in reported]
    (root / "build" / "us" / "report.json").write_text(json.dumps({"functions": functions}))
    return ["--root", str(root)]


def messages(root):
    return [json.loads((root / "progress" / n).read_text())["message"] for n in ("code.json", "functions.json")]


def test_numbers(tmp_path):
    args = project(tmp_path)
    assert badges.main(args) == 0
    # 12 of 3012 bytes; the data and padding rows are no functions.
    assert messages(tmp_path) == ["0.40%", "1 / 2"]
    first = json.loads((tmp_path / "progress" / "code.json").read_text())
    assert first == {"schemaVersion": 1, "label": "Code", "message": "0.40%", "color": "blue", "cacheSeconds": 300}


def test_nothing_written_without_a_change(tmp_path, capsys):
    args = project(tmp_path)
    badges.main(args)
    badges.main(args)
    assert "0 file(s) written" in capsys.readouterr().out


@pytest.mark.parametrize(
    "value, text",
    [(0, "0%"), (0.0712, "0.07%"), (1.25001, "1.3%"), (12.0, "12%"), (12.46, "12.5%"), (100.0, "100%")],
)
def test_percentages(value, text):
    assert badges.pct(value) == text


@pytest.mark.parametrize(
    "change",
    [{"reported": ()}, {"matched": ()}, {"codes": {"00100000": 16}}],
    ids=["listed-not-built", "built-not-listed", "other-table"],
)
def test_stale_report_refused(tmp_path, change):
    assert badges.main(project(tmp_path, **change)) == 2
    assert not (tmp_path / "progress").exists()


def test_no_report(tmp_path):
    args = project(tmp_path)
    (tmp_path / "build" / "us" / "report.json").unlink()
    assert badges.main(args) == 2


def test_committed_files(tmp_path):
    args = project(tmp_path)

    def git(*command):
        identity = ["-c", "user.name=test", "-c", "user.email=test@example.invalid"]
        subprocess.run(["git", *identity, *command], cwd=tmp_path, check=True, capture_output=True)

    git("init", "-q")
    badges.main(args)
    assert badges.main([*args, "--check"]) == 1  # written, not committed
    git("add", "progress")
    git("commit", "-qm", "numbers")
    assert badges.main([*args, "--check"]) == 0
    project(tmp_path, matched=("00100000", "00100010"), reported=("00100000", "00100010"))
    assert badges.main([*args, "--check"]) == 1
