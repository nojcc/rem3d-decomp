"""link.py: link a layout with GNU ld into build/us/code.bin and compare it with the original."""

import hashlib
import os
import struct
import subprocess

import armlink
from project import BuildError

BRANCHES = (armlink.R_ARM_PC24, armlink.R_ARM_CALL, armlink.R_ARM_JUMP24)


def run(cmd, cwd):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    if r.returncode != 0:
        raise BuildError("%s\n%s%s" % (" ".join(cmd), r.stdout, r.stderr))


def linked_path(obj, build):
    """The object ld reads, relative to build: a copy when a section had to be renamed."""
    path = os.path.relpath(obj.path, build)
    return "link/" + path if obj.renames else path


def write_inputs(layout):
    """base.s: every byte that no section replaces; code.ld: one output section for each piece."""
    project = layout.project
    build = project.build
    end = project.base + project.image_size
    base, cursor = [], project.base
    pieces = layout.pieces()
    for s in pieces:
        if s.address > cursor:
            base.append((cursor, s.address - cursor))
        cursor = s.address + s.size
    if cursor < end:
        base.append((cursor, end - cursor))
    orig = os.path.relpath(project.orig, build)
    asm = ["@ Written by compile.py: the bytes of code.bin that are not compiled from source."]
    script = ["/* Written by compile.py; not to be edited. */", "SECTIONS", "{"]
    for address, size in base:
        asm.append('\t.section .b_%08x,"ax",%%progbits' % address)
        asm.append('\t.incbin "%s", 0x%x, 0x%x' % (orig, address - project.base, size))
        script.append("  .b_%08x 0x%08x : SUBALIGN(1) { base.o(.b_%08x) }" % (address, address, address))

    # Sections that are not written to the image: .bss, context and what has no address, past everything.
    spare = (max(hi for _, hi in project.segments.values()) + 0xFFF) & ~0xFFF
    for n, s in enumerate(layout.sections):
        written = s.placed and s.kind != "bss"
        address = s.address
        if address is None:
            address, spare = spare, spare + ((s.size + 7) & ~7)
        script.append(
            '  .s%05d 0x%08x%s : SUBALIGN(1) { "%s"("%s") }'
            % (n, address, "" if written else " (NOLOAD)", linked_path(s.obj, build), s.name)
        )
    script.append("  /DISCARD/ : { *(.ARM.exidx*) *(.debug*) *(.comment) *(.arm_vfe*) }")
    script.append("}")

    for name, address in sorted(layout.assignments.items()):
        entry = layout.functions.get(address)
        if entry and entry["thumb"]:  # a Thumb function symbol, so that ld turns a BL to it into BLX
            asm.append("\t.global %s\n\t.thumb_set %s, 0x%08x" % (name, name, address))
        else:
            script.append('"%s" = 0x%08x;' % (name, address))
    (build / "base.s").write_text("\n".join(asm) + "\n")
    (build / "code.ld").write_text("\n".join(script) + "\n")
    objects = ["base.o"]
    for o in layout.objects:
        path = linked_path(o, build)
        if o.renames:
            (build / path).parent.mkdir(parents=True, exist_ok=True)
            (build / path).write_bytes(o.elf.renamed(o.renames))
        objects.append(path)
    (build / "objects.rsp").write_text("\n".join(objects) + "\n")


def calls(layout, original):
    """(offset, type, replacement instruction) of every branch in the placed code."""
    project = layout.project
    for s in layout.placed_functions():
        if layout.functions[s.address]["thumb"]:
            continue
        obj = s.obj
        for offset, typ, k in obj.relocations.get(s.index, []):
            if typ not in BRANCHES:
                continue
            y = obj.symbols[k]
            target = layout.target(obj, y)
            if target is not None and target.address is None:
                instruction = target.leaf
            else:
                address = target.address if target is not None else layout.assignments[y["name"]]
                entry = layout.functions.get(address)
                instruction = None
                if entry and not entry["thumb"] and entry["size"] <= 8:
                    body = original[address - project.base : address - project.base + entry["size"]]
                    instruction = armlink.leaf_instruction(body)
            yield s.address - project.base + offset, typ, instruction


def link(layout, original):
    """Build build/us/code.bin; returns the number of calls inlined."""
    build = layout.project.build
    write_inputs(layout)
    run(["arm-none-eabi-as", "-mcpu=mpcore", "-mfpu=vfpv2", "-o", "base.o", "base.s"], build)
    # --no-check-sections: a context function is linked, unwritten, over the original bytes at its address.
    run(
        ["arm-none-eabi-ld", "--no-warn-mismatch", "--no-check-sections", "--use-blx", "--target1-rel"]
        + ["-T", "code.ld", "-o", "code.elf", "@objects.rsp"],
        build,
    )
    run(["arm-none-eabi-objcopy", "-O", "binary", "code.elf", "code.bin"], build)
    path = build / "code.bin"
    image = bytearray(path.read_bytes())
    inlined = armlink.apply(image, calls(layout, original))
    for section, offset, _ in layout.string_references:  # check() compares the strings
        at = section.address - layout.project.base + offset
        image[at : at + 4] = original[at : at + 4]
    path.write_bytes(bytes(image))
    return inlined


def difference(built, original, address, size, base):
    """The first word of a piece that differs, with a branch's destination spelled out."""
    off = address - base
    k = next(i for i in range(size) if built[off + i] != original[off + i]) & ~3

    def word(image):
        (w,) = struct.unpack_from("<I", image[off + k : off + k + 4].ljust(4, b"\0"))
        text = "%08x" % w
        if (w & 0x0E000000) == 0x0A000000:
            imm = (w & 0xFFFFFF) - ((w & 0x800000) << 1)
            text += " (%s to %08x)" % ("bl" if w & 0x01000000 else "b", address + k + 8 + 4 * imm)
        return text

    return "first difference at +0x%x: %s, original %s" % (k, word(built), word(original))


def check(layout, original):
    """Every piece's bytes are the original's, and the image's hash is the version's."""
    project = layout.project
    layout.check_elsewhere(original)
    built = (project.build / "code.bin").read_bytes()
    bad = []
    for s in layout.pieces():
        off = s.address - project.base
        if built[off : off + s.size] != original[off : off + s.size]:
            bad.append(
                "%s (%08x, %s): bytes differ; %s"
                % (s.label, s.address, s.obj.unit.name, difference(built, original, s.address, s.size, project.base))
            )
    lo, hi = project.segments[".rodata"]
    for section, offset, string in layout.string_references:
        (address,) = struct.unpack_from("<I", original, section.address - project.base + offset)
        at = address - project.base
        if not (lo <= address < hi and original[at : at + len(string)] == string):
            bad.append(
                "%s (%s) +0x%x points at %08x; the original has no %r there"
                % (section.label, section.obj.unit.name, offset, address, string[:-1].decode("latin-1"))
            )
    if len(built) != project.image_size:
        bad.append("the image is %d bytes; the original is %d" % (len(built), project.image_size))
    if bad:
        raise BuildError("%d piece(s) do not match:\n  %s" % (len(bad), "\n  ".join(bad)))
    got = hashlib.sha256(built).hexdigest()
    if got != project.version["code_bin"]["sha256"]:
        raise BuildError("build/us/code.bin: sha256 %s does not match config/versions.json" % got)
