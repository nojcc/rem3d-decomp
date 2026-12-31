"""project.py: the files that describe a build: the game version, the libraries and the function table."""

import csv
import hashlib
import json
from pathlib import Path

VERSION = "us"
COUNTED = ("main", "uncertain", "startup")  # the groups of docs/executable.md that the project covers


class BuildError(Exception):
    pass


def owner(libraries, address):
    """The library whose ranges hold the address, or None."""
    for name, lib in libraries.items():
        if any(int(lo, 16) <= address < int(hi, 16) for lo, hi in lib.get("ranges", ())):
            return name
    return None


class Project:
    def __init__(self, root, table=None):
        self.root = Path(root).resolve()
        self.build = self.root / "build" / VERSION
        self.orig = self.root / "orig" / VERSION / "code.bin"
        self.table_path = Path(table).resolve() if table else self.root / "config" / VERSION / "functions.csv"
        self.version = self._json("config/versions.json")[VERSION]
        self.config = self._json("config/%s/libraries.json" % VERSION)
        self.segments = {k: (int(a, 16), int(b, 16)) for k, (a, b) in self.version["segments"].items()}
        self.base = self.segments[".text"][0]
        self.image_size = int(self.version["code_bin"]["size"], 16)

    def _json(self, rel):
        path = self.root / rel
        if not path.exists():
            raise BuildError("no %s" % rel)
        return json.loads(path.read_text(encoding="utf-8"))

    def original(self):
        """The user's code.bin, refused unless its hash is the supported version's."""
        if not self.orig.exists():
            raise BuildError(
                "no orig/%s/code.bin; extract it from your dump: python3 tools/extract_code.py <dump> orig/%s"
                % (VERSION, VERSION)
            )
        data = self.orig.read_bytes()
        got = hashlib.sha256(data).hexdigest()
        if got != self.version["code_bin"]["sha256"]:
            raise BuildError(
                "orig/%s/code.bin is not the supported executable: sha256 %s, expected %s"
                % (VERSION, got, self.version["code_bin"]["sha256"])
            )
        return data

    def matched_units(self):
        """address -> unit of each function that config/us/matched.csv lists."""
        path = self.root / "config" / VERSION / "matched.csv"
        if not path.exists():
            return {}
        with open(path) as f:
            return {int(r["address"], 16): r["unit"] for r in csv.DictReader(f)}

    def functions(self):
        """address -> {size, code, thumb, group} for every function of the table (its data rows are left out)."""
        if not self.table_path.exists():
            raise BuildError("no function table %s" % self.table_path)
        with open(self.table_path) as f:
            return {
                int(r["address"], 16): {
                    "size": int(r["size"]),
                    "code": int(r["code"]),
                    "thumb": r["thumb"] == "1",
                    "group": r.get("group") or "",
                }
                for r in csv.DictReader(f)
                if r["kind"] == "func"
            }

    def library_of(self, rel):
        """(name, settings) of the library whose folder holds the source file at this relative path."""
        for name, lib in self.config["libraries"].items():
            if Path(lib["dir"]) in Path(rel).parents:
                return name, dict(self.config["default"], **lib)
        raise BuildError(
            "%s is in no library's folder (config/%s/libraries.json lists: %s)"
            % (rel, VERSION, ", ".join(lib["dir"] for lib in self.config["libraries"].values()))
        )
