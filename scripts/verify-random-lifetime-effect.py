"""Verify the installed random-lifetime effect and its callback window."""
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_extended_random_payload_match as tests

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_185560.c.o"
NAME = "func_1515AA84"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "payload.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 260 and len(refs) == 3
    assert (raw, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert not any(row["function"] == NAME for row in csv.DictReader(table))

    match = tests.match
    rom = (ROOT / match.ROM_IMAGE).read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == match.ENTRY
    for addr, offset, length in [(match.ENTRY, match.ROM, 260),
                                 (tests.WINDOW, tests.WINDOW_ROM, tests.END - tests.WINDOW)]:
        pos = elf_slot_offset(elf, addr, length)
        assert elf[pos:pos+length] == rom[offset:offset+length]

    # Supply live code to the semantic tests, bypassing the historical candidate build.
    case = tests.ExtendedRandomPayloadMatchTests()
    case.receipt = {}
    case.connected = {}
    case.retail = list(struct.unpack_from(">65I", rom, match.ROM))
    case.raw = bound_blob(raw, refs, symbols)
    assert case.raw == case.retail
    case.test_02_guest_semantics_aliases_and_reachable_words()
    case.test_03_actual_callback_table_and_dispatch_window()
    print("Guest", case.receipt["guest"]["cases"], "caller", case.receipt["caller"]["cases"])

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(tests.candidate, "SELECTED_MATCH", body), patch.object(match, "BUILD", tmp):
        case.test_04_native_profiles_and_effective_controls()
    result = case.receipt["native"]
    print("Native", result["cases_per_profile"], result["profiles"], "controls", len(result["controls"]))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
