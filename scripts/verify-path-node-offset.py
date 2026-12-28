"""Check signed path offsets, rotation modes and dispatch through opcode 0xA8."""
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
from tools.experiments import game_path_offset_15078544_match as source
from tools.tests import game_path_offset_15078544_oracle as guest
from tools.tests import game_path_offset_15078544_native as native
from tools.tests import game_path_offset_15078544_caller as caller

GAME = ROOT / "conker"
UNIT = "src/game_A28B0.c"
NAME = "func_15078544"
ENTRY = 0x15078544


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

    code, refs = source.payload(raw)
    expected, bindings = source.payload(fitted)
    assert len(code) == len(expected) == 600 and len(refs) == len(bindings) == 31
    assert (expected, bindings) == source.payload(original)
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [row for row in csv.DictReader(f) if row["function"] == NAME]
    assert not rows
    assert (code, refs) == (expected, bindings)

    elf = GAME / "build/conker.us.elf"
    linked = elf.read_bytes()
    pos = elf_slot_offset(linked, ENTRY, 600)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0xA59F4)
        assert linked[pos:pos+600] == rom.read(600)

    cases = guest.cases()
    # Unlike the old 152-word body, the compiler no longer reloads a
    # private stack slot after the first store. Check that alias too.
    alias = guest.Case(command=64, highx=0, highz=0, packed=0, alias=4)
    traces = []
    for path in (raw, fitted, original):
        words = guest.words(path)
        for case in cases:
            machine = guest.Oracle(words, guest.fixture(case), case)
            machine.run()
            guest.check(machine, case)
        machine = guest.Oracle(words, guest.fixture(alias), alias)
        machine.run()
        traces.append([(p, v) for op, p, n, v in machine.trace if op == "W" and n == 2])
    assert traces[0] == traces[1] == traces[2] and len(traces[0]) == 3
    print("Guest cases per body", len(cases), flush=True)

    native.out = caller.out = folder
    (folder / "final-owner.c").symlink_to(GAME / UNIT)
    # Only the stale-path negative control needs the old target pointer.
    controls = native.mutations

    def mutations(body):
        rows = controls(body)
        stale = rows["stale-path-actor"]
        assert "target->unk13F" in stale
        rows["stale-path-actor"] = stale.replace(
            "    target_x = D_800CC2D0",
            "    struct127 *target = &D_800CC2D0[D_800D154C->unk222];\n"
            "    target_x = D_800CC2D0", 1)
        return rows

    with patch.object(native, "mutations", mutations):
        native.main()
    (folder / "selected.o").symlink_to(raw)
    (folder / "qualified-padded").mkdir()
    (folder / "qualified-padded" / fitted.name).symlink_to(fitted)
    (folder / "retail-linked.o").symlink_to(original)
    frozen = folder / "frozen" / source.ELF
    frozen.parent.mkdir(parents=True)
    frozen.symlink_to(Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else elf)
    (folder / "qualified-image.elf").symlink_to(elf)
    caller.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp))
