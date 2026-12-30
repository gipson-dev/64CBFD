"""Replay the owner sine-scale callback directly from IDO."""
import csv
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_owner_sine_scale_match as model

NAME = "func_151B6254"
OWNER = "build/src/game/generated_1E34C0.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    obj = tmp / (Path(OWNER).name + ".compact")
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    pools = runpy.run_path(str(Path(__file__).with_name("verify-game-math-pools.py")))
    pools["check_bindings"](str(obj), [])
    code, refs = payload(obj, NAME)
    refs = {i: [(kind, "D_800AA454" if label == ".rodata" else label)
                for kind, label in rows] for i, rows in refs.items()}
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fitted) == 192 and len(refs) == len(bindings) == 10
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert not rows
    assert code[164:176] == struct.pack(">III", 0xE4820018, 0x0C000000, 0)
    assert refs[168] == [("R_MIPS_26", "func_15133894")]
    assert code == fitted and refs == bindings

    test = model.OwnerSineScaleTests()
    test.receipt = {}
    test.fresh = test.out = tmp
    test.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    (tmp / "before-conker_build_conker.us.elf").write_bytes(elf)
    for addr, offset, size in [(0x151B6254, 0x1E3704, 204), (0x800AA454, 0x24EF14, 12),
                               (0x800898B0, 0x22E370, 100)]:
        pos = model.source.elf_slot_offset(elf, addr, size)
        assert elf[pos:pos+size] == test.rom[offset:offset+size]
    assert test.rom[0x24EF14:0x24EF20].hex() == "40c90fdb3f0e56053d79db24"
    assert test.rom[0x1E37C4:0x1E37D0] == bytes(12)
    assert struct.unpack_from(">I", test.rom, 0x22E388)[0] == 0x151B6254
    test.truth = list(struct.unpack_from(">48I", test.rom, 0x1E3704))
    test.words = bound_blob(fitted, bindings, model.oracle.symbols())
    test.raw = bound_blob(code, refs, model.oracle.symbols())
    assert test.raw == test.words == test.truth
    test.test_02_guest_phase_boundaries_and_post_call_reloads()
    test.test_03_original_callback_and_connected_helpers()
    test.test_05_direct_and_caller_fault_prefixes()
    source = (GAME / args[-1]).read_text()
    start = source.index("s32 " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(model.source, "SELECTED", body):
        test.test_04_native32_defined_inputs_and_controls()
    print(test.receipt, flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
