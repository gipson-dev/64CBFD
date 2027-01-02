"""Verify the current texture scanner against the US image and original callers."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests import test_game_texture_tile_scan_match as suite
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

match = suite.match
GAME = suite.ROOT / "conker"
UNIT = "src/game/generated_1C2C60.c"
RAW_SHA = "8b9df50896645240452fff968021efca24c446546a412254d14ad7c47522e70b"
# Require direct IDO output for the entire command scan.
ROLES = {}
SWAPS = ()


def verify(tmp, out):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert f"--function-object {match.FUNCTION}={obj}.scan.compact" in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.scan.compact " in line]
    assert "-Wo,-nordstore" in cmd
    raw = tmp / "scan.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = match.function_blob(raw)
    fitted = GAME / obj
    normalized, bindings = match.derive(code, refs)
    assert (normalized, bindings) == match.function_blob(fitted)
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == match.FUNCTION]
    assert not rows
    assert (code, refs) == (normalized, bindings)
    test = suite.TextureTileScanTests()
    test.out = out
    test.prepared = dict(qualified_owner=fitted, qualified_compact=raw)
    test.rom = (suite.ROOT / match.ROM_IMAGE).read_bytes()
    test.retail = list(struct.unpack_from(">71I", test.rom, match.ROM))
    symbols = dict(D_800B0E58=suite.g.GLOBAL)
    test.words = match.bound_blob(normalized, bindings, symbols)
    test.raw = match.bound_blob(code, refs, symbols)
    assert test.raw == test.words == test.retail
    elf = (GAME / "build/conker.us.elf").read_bytes()
    at = elf_slot_offset(elf, match.ENTRY, 284)
    assert elf[at:at+284] == test.rom[match.ROM:match.ROM+284]
    source = (GAME / UNIT).read_text()
    start = source.index("s32 " + match.FUNCTION + "(")
    with patch.object(suite.candidate, "SELECTED", source[start:source.index("\n}", start)+2]):
        test.test_08_all_path_symbolic_register_and_memory_closure()
        test.test_06_native32_source_and_effective_controls()
        test.test_02_raw_C_and_literal_normalized_guest_contract()
        test.test_03_wildcard_final_pair_and_access_prefixes()
        test.test_04_both_original_call_windows_and_return_ABI()
        test.test_05_independent_GNU_rebases()
    for path in sorted(out.glob("match-*.json")):
        print(path.stem, path.read_text())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as temp, \
            tempfile.TemporaryDirectory(dir=GAME / "build") as folder, \
            patch.multiple(match, RAW_SHA=RAW_SHA, ROLES=ROLES, SWAPS=SWAPS):
        verify(Path(temp), Path(folder))
