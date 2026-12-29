"""Compare the rebound callback with retail, then replay guest and SDK32 cases."""
import csv
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.patch_generated_slice_ld import load_game_data_layout

ELF = GAME / "build/conker.us.elf"
with patch.dict(os.environ, CBFD_REBOUND_SYMBOL_ELF=str(ELF)):
    from tools.tests import game_ground_rebound_effect_151389a8_match_guest as guest
    from tools.tests import game_ground_rebound_effect_151389a8_match_native as native

SOURCE = "src/game_161520.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, guest.FN)
    target, sites = payload(fitted, guest.FN)
    assert len(code) == len(target) == 536 and refs == sites and len(refs) == 8
    assert code[:4] == bytes.fromhex("27bdffa0")
    with table.open() as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == guest.FN]
    assert [int(r["offset"], 0) for r in guards] == [440, 444]
    assert code[440:448] == bytes.fromhex("4480100030c800ff")
    assert code[:440] + code[444:448] + code[440:444] + code[448:] == target

    symbols = guest.SYMBOLS
    assert symbols[guest.FN] == guest.ENTRY
    rom = (GAME / "conker.us.bin").read_bytes()
    original = struct.unpack_from(">134I", rom, 0x165E58)
    elf = ELF.read_bytes()
    data_start, data_addr, _, _ = load_game_data_layout(GAME)
    table = 0x80089934
    start = data_start + table - data_addr
    pos = elf_slot_offset(elf, table, 60)
    assert elf[pos:pos+60] == rom[start:start+60]
    assert struct.unpack_from(">15I", elf, pos)[8] == guest.ENTRY
    with (GAME / "retail_layout.us.txt").open() as stream:
        layout = {row["function"]: row for row in csv.DictReader(stream)}
    for caller in ("func_15132DDC", "func_15133894"):
        address = int(layout[caller]["address"], 0)
        size = int(layout[caller]["end"], 0) - address
        pos = elf_slot_offset(elf, address, size)
        start = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == rom[start:start+size]
    offset = elf_slot_offset(elf, guest.ENTRY, len(code))
    compiled = tuple(bound_blob(code, refs, symbols))
    linked = tuple(bound_blob(target, sites, symbols))
    assert original == linked == struct.unpack_from(">134I", elf, offset)

    # Feed fresh streams and the complete live translation unit into the original tests.
    (tmp / "candidate-v12.c").write_bytes(source.read_bytes())
    with patch.object(guest, "O", tmp), patch.object(native, "O", tmp), patch.object(
            guest, "streams", return_value=(original, compiled, linked)):
        guest.main()
        native.main()


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "raw.o"
        subprocess.run([*shlex.split(recipe)[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
