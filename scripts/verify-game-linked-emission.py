"""Check the linked-motion emitter and both original call sites against the US image."""
import csv
import struct
import tempfile
import unittest
from pathlib import Path

from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_linked_emission_service, test_game_linked_pairs, test_game_linked_sound


def verify(tmp):
    obj = "build/src/game/generated_121A20.c.o"
    entry = 0x150F4570
    name = "func_150F4570"
    code, refs = compile_literal_slot(tmp, obj, "linked_emission", "D_800A1A70", 6.2831855, entry, 864)
    assert len(refs) == 31 and (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack(">216I", *bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, entry, len(raw))
    assert raw == elf[pos:pos+864] == rom[0x121A20:0x121A20+864]
    for caller in (0x150F512C, 0x150FAC80):
        pos = elf_slot_offset(elf, caller, 8)
        offset = caller - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+8] == rom[offset:offset+8]
        assert struct.unpack_from(">I", elf, pos)[0] == 0x0C000000 | ((entry >> 2) & 0x03FFFFFF)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
    modules = (test_game_linked_emission_service, test_game_linked_pairs, test_game_linked_sound)
    suite = unittest.TestSuite(unittest.defaultTestLoader.loadTestsFromModule(m) for m in modules)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if not result.wasSuccessful() or result.skipped or result.testsRun < 9:
        raise SystemExit(1)
