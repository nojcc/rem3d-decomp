"""badges: the numbers come from the function table and the list of matched functions."""

import json

import badges
import pytest
from project import BuildError

TABLE = """address,size,code,thumb,kind
00100000,16,12,0,func
00100010,3000,3000,0,func
00100bc8,8,0,0,data
00100bd0,4,0,0,pad
"""


def project(root, matched=("00100000",)):
    (root / "config" / "us").mkdir(parents=True)
    version = {"code_bin": {"size": "0x1000"}, "segments": {".text": ["0x100000", "0x101000"]}}
    (root / "config" / "versions.json").write_text(json.dumps({"us": version}))
    (root / "config" / "us" / "libraries.json").write_text(json.dumps({"libraries": {"game": {}}}))
    (root / "config" / "us" / "functions.csv").write_text(TABLE)
    rows = "".join("%s,f,src/a\n" % a for a in matched)
    (root / "config" / "us" / "matched.csv").write_text("address,name,unit\n" + rows)
    return ["--root", str(root), "--out", str(root / "site")]


def messages(root):
    return [json.loads((root / "site" / "badges" / n).read_text())["message"] for n in ("code.json", "functions.json")]


def test_numbers(tmp_path):
    args = project(tmp_path)
    assert badges.main(args) == 0
    # 12 of 3012 bytes; the data and padding rows are no functions.
    assert messages(tmp_path) == ["0.40%", "1 / 2"]
    first = json.loads((tmp_path / "site" / "badges" / "code.json").read_text())
    assert first == {"schemaVersion": 1, "label": "Code", "message": "0.40%", "color": "blue", "cacheSeconds": 300}


@pytest.mark.parametrize(
    "value, text",
    [(0, "0%"), (0.0712, "0.07%"), (1.25001, "1.3%"), (12.0, "12%"), (12.46, "12.5%"), (100.0, "100%")],
)
def test_percentages(value, text):
    assert badges.pct(value) == text


def test_unknown_function_refused(tmp_path):
    with pytest.raises(BuildError):
        badges.main(project(tmp_path, matched=("00100bc8",)))  # a data row
    assert not (tmp_path / "site").exists()
