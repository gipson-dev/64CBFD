"""Verify actor script lookup, including the global table and null ID match."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_script_entry_lookup_oracle as oracle

GAME = ROOT / "conker"
UNIT = "src/game_A28B0.c"
NAME = "func_1507BB28"
ENTRY = 0x1507BB28


def verify(folder):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and obj + ".compact " in line)
    raw, fitted = folder / "raw.o", GAME / obj
    subprocess.run(cmd[:-2] + [raw, UNIT], cwd=GAME, check=True)
    original = folder / "original.o"
    asm = (GAME / "asm/nonmatchings/game_A28B0" / (NAME + ".s")).read_text()
    asm = asm.replace("glabel " + NAME, f".globl {NAME}\n.type {NAME}, @function\n{NAME}:")
    asm = asm.replace("endlabel " + NAME, f".size {NAME}, . - {NAME}")
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-mabi=32", "-o", original],
                   input=".set noreorder\n.set noat\n" + asm + "\n", text=True, check=True)

    code, refs = oracle.source.payload(raw)
    expected, bindings = oracle.source.payload(fitted)
    assert len(code) == len(expected) == 236 and len(refs) == len(bindings) == 12
    assert (expected, bindings) == oracle.source.payload(original)
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [row for row in csv.DictReader(f) if row["function"] == NAME]
    offsets = [i for i in range(0, 236, 4)
               if code[i:i+4] != expected[i:i+4] or refs.get(i) != bindings.get(i)]
    assert offsets == [120, 132, 136, 140, 144] == [int(row["offset"], 0) for row in rows]
    for at, row in zip(offsets, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, data, relocs in (("expected", code, refs), ("replacement", expected, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, at)[0]
            assert row[key + "_relocations"] == (":".join(relocs[at][0]) if at in relocs else "-")

    oracle.o = folder
    rom = GAME / "conker.us.bin"
    elf = GAME / "build/conker.us.elf"
    (folder / "before-conker_conker.us.bin").symlink_to(rom)
    (folder / "before-conker_build_conker.us.elf").symlink_to(elf)
    linked = elf.read_bytes()
    pos = elf_slot_offset(linked, ENTRY, 236)
    truth = rom.read_bytes()[0xA8FD8:0xA90C4]
    assert linked[pos:pos+236] == truth

    def images(label, entry=ENTRY, s=oracle.SYMS):
        # Compare GNU links to an independent application of the named relocations.
        bodies = [oracle.linked(original, label + "-original", entry, s),
                  oracle.linked(fitted, label + "-production", entry, s),
                  bound_blob(expected, bindings, s, elf_order=True),
                  bound_blob(*oracle.source.payload(original), s, elf_order=True)]
        assert all(body == bodies[0] for body in bodies)
        if entry == ENTRY and s == oracle.SYMS:
            assert bodies[0] == list(struct.unpack(">59I", truth))
        return bodies, oracle.linked(raw, label + "-raw", entry, s)

    source = (GAME / UNIT).read_text()
    start = source.index("s32 func_1507BB28(s32 unused, s32 id) {")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(oracle.source, "SELECTED", body), patch.object(oracle, "images", images):
        native = oracle.native_suite()
        print(native["profiles"], native["positive_cases_each"], native["effective_controls"], flush=True)
        print(oracle.caller_suite(), flush=True)
        print(oracle.connected_suite(), flush=True)
        print(oracle.guest_suite(), flush=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp))
