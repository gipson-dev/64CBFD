"""Verify the live record dispatcher's compiler output and mutable providers."""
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
from tools.tests import test_game_live_record_dispatch_match as suite

GAME = ROOT / "conker"
UNIT = "src/game/generated_1B0740.c"
OBJ = "build/" + UNIT + ".o"
NAME = suite.source.FUNCTION


def check(folder):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    prefix = str(folder.relative_to(GAME) / "trial.o")
    for line in plan.splitlines()[:3]:
        subprocess.run(shlex.split(line.replace(OBJ, prefix)), cwd=GAME, check=True)
    assert (GAME / prefix).read_bytes() == (GAME / OBJ).read_bytes()
    code, refs = suite.source.payload(GAME / (prefix + ".compact"))
    fitted, bindings = suite.source.payload(GAME / OBJ)
    assert len(code) == len(fitted) == 1008 and len(refs) == len(bindings) == 65
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        guards = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    differences = {i for i in range(0, len(code), 4)
                   if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert {int(r["offset"], 0) for r in guards} == differences
    assert len(guards) == len(differences) == 23
    assert code[0x9C:0xA8] == fitted[0x9C:0xA8]
    assert all(refs[i] == bindings[i] for i in (0x9C, 0xA0, 0xA4))
    assert all(r["omit"] == "false" and not r["insert_after"] for r in guards)

    checks = suite.RecordDispatchTests()
    checks.fresh = folder
    checks.receipt = {}
    checks.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, size in ((0x15019354, 48), (0x15183C28, 256), (suite.source.ENTRY, 1008)):
        offset = elf_slot_offset(elf, address, size)
        start = address - 0x15000000 + 0x2D4B0
        assert elf[offset:offset+size] == checks.rom[start:start+size]
    symbols = suite.oracle.symbols()
    checks.truth = list(struct.unpack_from(">252I", checks.rom, suite.source.ROM))
    checks.words = list(bound_blob(fitted, bindings, symbols, elf_order=True))
    checks.raw = list(bound_blob(code, refs, symbols, elf_order=True))
    assert checks.words == checks.truth
    checks.test_02_guest_flags_timers_geometry_and_live_providers()
    checks.test_03_original_caller_and_connected_cleanup()
    print(checks.receipt, flush=True)

    # Keep the historical negative controls. Run the current body as the positive case.
    text = (GAME / UNIT).read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    controls = suite.controls()
    with patch.object(suite.source, "SELECTED", body), patch.object(suite, "controls", return_value=controls):
        checks.test_04_native32_and_effective_controls()
    print(checks.receipt["native"])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as directory:
        check(Path(directory))
