"""Check the direct IDO payload callback match and replay the public behavior tests."""
import csv
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_payload_callback_update_match import GamePayloadCallbackUpdateMatchTests, screen

NAME = "func_15147EB8"
ENTRY = 0x15147EB8
SOURCE = "src/game/generated_175250.c"
OBJ = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and OBJ + ".paired.compact " in line]
    assert "--function-object " + NAME + "=" + OBJ + ".paired.compact" in plan
    raw = tmp / "raw.o"
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 388 and len(refs) == 6
    assert (code, refs) == payload(GAME / OBJ, NAME)
    assert struct.unpack_from(">I", code)[0] == 0x27BDFFD0
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    offset = elf_slot_offset(elf, ENTRY, len(code))
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(len(code))
    words = list(bound_blob(code, refs, symbols))
    assert struct.pack(">97I", *words) == retail == elf[offset:offset+len(code)]
    return words, list(struct.unpack_from(">97I", elf, offset)), list(struct.unpack(">97I", retail))


def replay(tmp, streams):
    # The historical setup reconstructs a pre-conversion tree. Supply today's
    # object, ELF and ROM instead, and compile the actual current C for native.
    source = (GAME / SOURCE).read_text()
    start = source.index("s32 " + NAME + "(")
    body = source[start:source.index("\n}", start)+2]
    case = GamePayloadCallbackUpdateMatchTests()
    case.path = case.out = tmp
    case.root = GAME.parent
    case.raw, case.words, case.retail = streams
    with patch.object(screen, "SELECTED", body):
        case.test_07_actual_native32_all_timer_patterns_and_selector_bytes()
    case.test_08_connected_retail_timer_updater_and_actual_first_table_slot()
    case.test_03_missing_public_bytes_and_lazy_fields()
    case.test_09_public_payload_and_position_aliases()
    case.test_02_boundaries_live_mutations_and_full_reachable_body()
    for report in sorted(tmp.glob("*.json")):
        key = "missing_byte_pairs" if report.stem == "faults" else "cases"
        print(report.stem, json.loads(report.read_text())[key])


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        replay(tmp, verify(tmp))
