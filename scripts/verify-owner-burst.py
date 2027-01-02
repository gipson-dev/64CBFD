"""Check the owner burst emitter's remaining guards and guest and native behavior."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_owner_burst_match as suite

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_11FF10.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_150F2D14"


def verify(tmp, objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == len(fitted) == 1152
    # The fitter binds the first local float constant to the retail pool.
    pool = objects / "pool.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, pool], check=True)
    assert pool.read_bytes()[:4] == struct.pack(">f", 58.14)
    assert raw[404:412] == bytes.fromhex("3c010000 c43c0000")
    for offset, kind in ((404, "R_MIPS_HI16"), (408, "R_MIPS_LO16")):
        assert refs[offset] == [(kind, ".rodata")]
        refs[offset] = [(kind, "D_800A196C")]
    assert len(refs) == 25 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [0x9C, *range(0x1EC, 0x21C, 4)]
    patched = bytearray(raw)
    for row in rows:
        offset = int(row["offset"], 0)
        assert struct.unpack_from(">I", raw, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, offset, int(row["replacement"], 0))
    assert patched == fitted
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols["D_800A196C"] == 0x800A196C
    assert symbols[NAME] == 0x150F2D14
    pos = elf_slot_offset(elf, symbols[NAME], 1152)
    truth = rom[0x1201C4:0x1201C4 + 1152]
    guarded = list(bound_blob(fitted, links, symbols))
    assert bytes(truth) == elf[pos:pos + 1152] == struct.pack(">288I", *guarded)
    case = suite.BurstMatchTests()
    case.root = ROOT
    case.out = tmp
    case.harness = suite.prior.OwnerBurstRecoveryTests()
    case.harness.truth = list(struct.unpack(">288I", truth))
    case.images = [list(bound_blob(raw, refs, symbols)), guarded]
    case.test_02_complete_public_packets_both_initial_scale_values()
    case.test_03_complete_private_and_all_fault_prefixes()

    # Keep the historical 20-guard fixture intact and exercise the current C.
    prefix, old, types = suite.target.form()
    current = old.replace("if (owner[0x222] != 0)", "if ((u32)owner[0x222] != 0)")
    assert current != old and current in (GAME / UNIT).read_text()
    with patch.object(suite.target, "form", return_value=(prefix, current, types)):
        case.test_05_exact_source_native32_and_effective_controls()
    for name in ("packets-both-values", "private", "native"):
        print(json.loads((tmp / (name + ".json")).read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as objects, tempfile.TemporaryDirectory(dir=GAME / "build") as results:
        verify(Path(results), Path(objects))
