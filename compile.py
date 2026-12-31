#!/usr/bin/env python3
"""compile.py: build the executable from the sources and check that it matches.

    python3 compile.py             compile, link into build/us/code.bin and check it against orig/us/code.bin
    python3 compile.py --objects   compile and check names and sizes only; needs no code.bin
    python3 compile.py --clean     remove build/us

Without wibo on PATH the script runs itself again in the build image (tools/docker-build.sh). docs/build.md
describes the pipeline.
"""

import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "tools"))

import compiler  # noqa: E402
import link  # noqa: E402
import unplaced  # noqa: E402
from layout import Layout  # noqa: E402
from project import BuildError, Project  # noqa: E402

import symbols  # noqa: E402


def report(layout):
    """build/us/report.json: what this build placed, for tools/progress.py and the matched-function check, and the
    functions with C under NON_MATCHING, which it did not."""
    placed = layout.placed_functions()
    functions = [
        {
            "address": "%08x" % s.address,
            "name": s.label,
            "size": s.size,
            "code": layout.functions[s.address]["code"],
            "unit": s.unit.name,
            "library": s.unit.library,
        }
        for s in placed
    ]
    matched = {s.address for s in placed}
    unmatched = [
        {"address": "%08x" % s.address, "name": s.label, "unit": s.unit.name}
        for s in layout.sections
        if s.kind == "code" and s.context and s.address in layout.functions and s.address not in matched
    ]
    data = sum(s.size for s in layout.pieces() if s.kind != "code")
    text = json.dumps({"functions": functions, "unmatched": unmatched, "data_bytes": data}, indent=1)
    (layout.project.build / "report.json").write_text(text + "\n")


def build(args):
    project = Project(args.root, args.table)
    original = None if args.objects else project.original()
    all_units = compiler.units(project)
    project.build.mkdir(parents=True, exist_ok=True)
    for name in ("report.json", "unplaced.json"):  # only a build that passed leaves them
        (project.build / name).unlink(missing_ok=True)
    compiled, total = compiler.compile_all(project, all_units, args.jobs)
    print("compiled %d of %d objects, the rest current" % (compiled, total))
    layout = Layout(project, symbols.Names(project.root), project.functions(), all_units, original)
    placed = layout.placed_functions()
    context = sum(s.context for s in layout.sections if s.kind == "code")
    if args.objects:
        print("checked %d functions (%d more as NON_MATCHING context)" % (len(placed), context))
        return
    inlined = link.link(layout, original)
    print(
        "placed %d functions (%d bytes), %d bytes of data, %d calls inlined, %d context functions"
        % (
            len(placed),
            sum(s.size for s in placed),
            sum(s.size for s in layout.pieces() if s.kind != "code"),
            inlined,
            context,
        )
    )
    print(
        "vtables: the slots of %d counted, %d not found or of unknown end"
        % (layout.vtables_checked, layout.vtables_unchecked)
    )
    print("registrations: %d destructors named as the originals are" % layout.destructors_checked)
    if args.no_check:
        return
    link.check(layout, original)
    if project.config.get("elsewhere"):
        print("elsewhere: %d copies accepted with two ldr for an ldrd" % layout.far_copies)
    report(layout)
    unplaced.write(layout, original)
    print("build/us/code.bin: OK")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--objects", action="store_true", help="compile and check names only; needs no code.bin")
    ap.add_argument("--clean", action="store_true", help="remove build/us")
    ap.add_argument("--no-check", action="store_true", help="link without comparing, to inspect a mismatch")
    ap.add_argument("-j", "--jobs", type=int, help="parallel compiles (default: one for each CPU)")
    ap.add_argument("--table", help="function table (default config/us/functions.csv)")
    ap.add_argument("--root", default=HERE, help="project directory (default: this script's)")
    args = ap.parse_args()
    if args.clean:
        shutil.rmtree(Project(args.root).build, ignore_errors=True)
        return 0
    if not shutil.which("wibo"):
        return subprocess.call([str(HERE / "tools" / "docker-build.sh"), "python3", "compile.py", *sys.argv[1:]])
    build(args)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except BuildError as e:
        print("error: %s" % e, file=sys.stderr)
        sys.exit(1)
