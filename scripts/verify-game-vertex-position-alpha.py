"""Verify vertex position and alpha attenuation from fresh IDO code, production and retail."""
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
from tools.tests import test_game_position_byte_attenuation_match as suite


def verify(tmp):
    name = "func_1517B6E8"
    obj = "build/src/game/generated_1A89B0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "vertex.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 192 and not refs
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, suite.source.ENTRY, 192)
    linked = struct.unpack_from(">48I", elf, pos)
    retail = struct.unpack_from(">48I", rom, suite.source.ROM)
    assert words == linked == retail

    # Include argument setup and the registry dispatch through vertex color replication.
    start, end = 0x1517C65C, 0x1517C780
    offset = elf_slot_offset(elf, start, end - start)
    assert elf[offset:offset + end - start] == rom[start - 0x14FD2B50:end - 0x14FD2B50]
    test = suite.PositionByteAttenuationTests()
    test.fresh = tmp
    test.rom = rom
    test.receipt = {}
    test.values = {suite.source.ASM: (GAME.parent / suite.source.ASM).read_bytes()}
    test.raw, test.words, test.truth = map(list, (words, linked, retail))
    test.test_02_raw_C_and_literal_guest_boundaries_live_aliases_and_traps()
    test.replay_dispatch()
    test.test_05_fired_access_prefixes_lazy_alpha_and_guarded_division()

    source = (GAME / cmd[-1]).read_text()
    start = source.index("s32 func_1517B6E8(")
    body = source[start:source.index("\n}", start)+2]
    with patch.object(suite.source, "SELECTED", body):
        test.test_04_native32_valid_overlaps_and_effective_controls()
    print(test.receipt)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
