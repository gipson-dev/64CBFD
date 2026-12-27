"""Verify scaled record effect creation from fresh IDO code, production and retail."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path


from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
import json
from unittest.mock import patch
from tools.tests import game_record_scaled_effect_150142ec_reference as guest
from tools.tests import game_record_scaled_effect_150142ec_connected as connected
from tools.tests import game_record_scaled_effect_150142ec_native as native


def verify(tmp):
    name = "func_150142EC"
    obj = "build/src/game_40490.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "effect.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 460 and len(refs) == 13
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x150142EC, 460)
    linked = struct.unpack_from(">115I", elf, pos)
    retail = struct.unpack_from(">115I", rom, 0x4179C)
    assert words == linked == retail

    for fn, entry, offset, size in [
        ("func_15013000", 0x15013000, 0x404B0, 180),
        ("func_1514462C", 0x1514462C, 0x171ADC, 224),
        ("func_15149130", 0x15149130, 0x1765E0, 196),
        ("memcpy", 0x10022EC0, 0x22EC0, 44),
    ]:
        pos = elf_slot_offset(elf, entry, size)
        literal = rom[offset:offset+size]
        assert elf[pos:pos+size] == literal
        (tmp / (fn + "-original.bin")).write_bytes(literal)

    bits = {key: struct.unpack_from(">I", rom, 0x2275E0 + symbols[key] - 0x80082B20)[0]
            for key in ("D_80096680", "D_80096684")}
    (tmp / "bindings.json").write_text(json.dumps({"retail_float_bits": bits}))
    images = list(map(list, (retail, words, linked)))
    with patch.object(guest, "O", tmp), patch.multiple(native, O=tmp, N=tmp / "native"):
        guest.replay(images, installed=True)
        connected.replay(images, installed=True)
        native.replay(GAME / cmd[-1], installed=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
