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
RAW_SHA = "14e2d9f066e62d0b35773eaf0cdc27d232b95af5b16c4f77925c509c17e1fc96"
# Only operand order differs in two end-list comparisons. No register remapping.
ROLES = {}
SWAPS = (17, 25)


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
    assert len(rows) == 2
    assert all(r["expected_relocations"] == r["replacement_relocations"] == "-"
               and r["omit"] == "false" and not r["insert_after"]
               and not r["insert_after_relocations"] for r in rows)
    assert [(int(r["offset"], 0), int(r["expected"], 0), int(r["replacement"], 0))
            for r in rows] == [(i, struct.unpack_from(">I", code, i)[0],
                                 struct.unpack_from(">I", normalized, i)[0])
                                for i in range(0, 284, 4) if code[i:i+4] != normalized[i:i+4]]
    test = suite.TextureTileScanTests()
    test.out = out
    test.prepared = dict(qualified_owner=fitted, qualified_compact=raw)
    test.rom = (suite.ROOT / match.ROM_IMAGE).read_bytes()
    test.retail = list(struct.unpack_from(">71I", test.rom, match.ROM))
    symbols = dict(D_800B0E58=suite.g.GLOBAL)
    test.words = match.bound_blob(normalized, bindings, symbols)
    test.raw = match.bound_blob(code, refs, symbols)
    assert test.words == test.retail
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
