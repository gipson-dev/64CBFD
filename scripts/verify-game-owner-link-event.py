"""Verify the owner link events from fresh IDO code, production and retail."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_endpoint_event_update_150ef910_match as suite


def verify(tmp):
    name = "func_150EF910"
    obj = "build/src/game/generated_11C2B0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "links.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 316 and len(refs) == 2
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, suite.match.ENTRY, 316)
    linked = struct.unpack_from(">79I", elf, pos)
    retail = struct.unpack_from(">79I", rom, suite.match.ROM)
    assert words == linked == retail

    test = suite.EndpointEventTests()
    test.out = tmp
    test.rom = rom
    test.raw, test.fitted, test.truth = map(list, (words, linked, retail))
    test.prepared = {"predecessor_elf": GAME / "build/conker.us.elf"}
    test.test_02_guest_commands_live_links_and_reachable_words()
    test.test_03_aliases_and_literal_fault_prefixes()
    test.test_04_actual_category_dispatcher()
    test.test_05_connected_release_and_cursor_detach()

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void func_150EF910(")
    body = source[start:source.index("\n}", start)+2]
    with patch.object(suite.match, "SELECTED", body):
        test.test_08_native32_profiles_and_record_canaries()
    for receipt in sorted(tmp.glob("*.json")):
        print(receipt.stem, receipt.read_text())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
