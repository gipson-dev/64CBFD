"""Verify direct view matrix code, constants and camera mode behavior."""
import csv
from pathlib import Path
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_view_matrix_1512c490_native as native
from tools.tests import game_view_matrix_1512c490_guest as guest

NAME = "func_1512C490"
UNIT = "src/game/generated_159940.c"


def verify(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    source = GAME / UNIT
    direct = tmp / "camera.bin"
    raw, refs = native.compile_raw(source, GAME, direct)
    assert len(refs) == 94
    assert (raw, refs) == payload(GAME / ("build/" + UNIT + ".o"), NAME)
    code = direct.read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    assert len(code) == 3040 and code == elf[pos:pos+3040] == rom[0x159940:0x15A520]
    for site in guest.CALLERS:
        pos = elf_slot_offset(elf, site, 8)
        offset = site - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+8] == rom[offset:offset+8]
    native.check(source, GAME)
    subprocess.run([sys.executable, "-B", guest.__file__, direct], check=True)
    print("760 direct words, 94 bindings, 9 native cases per optimization level")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as path:
        verify(Path(path))
