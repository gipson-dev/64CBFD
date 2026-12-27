"""Verify the actor pulse matrix from fresh IDO code, production and retail."""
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
from tools.tests import game_actor_matrix_pulse_1512d070_guest as guest
from tools.tests import game_actor_matrix_pulse_1512d070_native as native


def verify(tmp):
    name = "func_1512D070"
    obj = "build/src/game/generated_159940.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "pulse.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 456 and len(refs) == 26
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, guest.ENTRY, 456)
    linked = struct.unpack_from(">114I", elf, pos)
    retail = struct.unpack_from(">114I", rom, 0x15A520)
    assert words == linked == retail

    helpers = {"func_150495B0", "guMtxIdentF", "func_150AD780", "func_150AD78C",
               "guMtxF2L", "func_1512C490"}
    with (GAME / "progress.game.csv").open() as stream:
        for row in csv.DictReader(stream):
            fn = row["function"]
            if fn in helpers:
                address, size = int(row["offset"]), int(row["length"])
                assert address == symbols[fn]
                offset = address - 0x15000000 + 0x2D4B0
                (tmp / f"original-{fn}.bin").write_bytes(rom[offset:offset + size])
                helpers.remove(fn)
    assert not helpers
    for site in (0x1512C93C, 0x1512C9A8, 0x1512CF9C):
        pos = elf_slot_offset(elf, site, 8)
        offset = site - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+8] == rom[offset:offset+8]

    images = [("retail", retail), ("raw", words), ("linked", linked)]
    with patch.multiple(guest.r, B=GAME.parent, R=GAME.parent, O=tmp):
        report = guest.replay(images, installed=True)
        assert report["cases"] == 1156 and report["original_caller_window_executions"] == 36
        source = (GAME / cmd[-1]).read_text()
        assert native.replay(source, installed=True)["executions"] == 3252


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
