"""Check the actor coordinate packet against the US build and alias tests."""
import csv
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_150F1B48"
SOURCE = "src/game/generated_11C2B0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    with table.open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    assert len(code) == 360 and len(refs) == 12
    assert (code, refs) == payload(fitted, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x150F1B48
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    words = tuple(bound_blob(code, refs, symbols))
    assert words == struct.unpack_from(">90I", rom, 0x11EFF8)
    assert words == struct.unpack_from(">90I", elf, pos)
    pos = elf_slot_offset(elf, 0x15034114, 12)
    start = 0x34114 + 0x2D4B0
    assert elf[pos:pos+12] == rom[start:start+12]

    shutil.copyfile(raw, tmp / "formatted.o")
    shutil.copyfile(fitted, tmp / "generated-guarded.o")
    shutil.copyfile(source, tmp / "formatted.c")
    env = dict(os.environ, CBFD_CONSUMER_ROOT=str(GAME.parent),
               CBFD_COORDINATE_PACKET_OUT=str(tmp), PACKET_OBJECT="formatted.o")
    for name in ("guest", "caller", "fault", "native"):
        module = "tools.tests.game_actor_coordinate_packet_150f1b48_" + name
        subprocess.run([sys.executable, "-B", "-m", module], cwd=GAME.parent, env=env, check=True)


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "raw.o"
        subprocess.run([*shlex.split(recipe)[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
