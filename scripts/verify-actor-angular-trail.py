"""Verify the actor trail packet and the direct US compiler match."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_actor_trail_151b01b8_oracle as guest
from tools.tests import game_actor_trail_151b01b8_native as native

NAME = "func_151B01B8"
SOURCE = "src/game/generated_1DD500.c"
OBJECT = "build/" + SOURCE + ".o"


def verify_guest(raw, fitted, patches):
    with patches.open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    assert len(code) == 512 and len(refs) == 18 and code[:4] == bytes.fromhex("27bdff60")
    assert (code, refs) == payload(fitted, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    words = tuple(bound_blob(code, refs, symbols))
    assert words == struct.unpack_from(">128I", rom, 0x1DD668)
    assert words == struct.unpack_from(">128I", elf, pos)

    seen = set()
    for count, case in enumerate(guest.cases(), 1):
        seen.update(guest.verify(words, case).visits)
    assert count == 912 and set(range(guest.ENTRY, guest.ENTRY + 512, 4)) <= seen
    print(count, "guest cases, all 128 instructions reached")


def verify_native(source, tmp):
    text = source.read_text()
    start = text.index("void func_151B01B8(")
    body = text[start:text.index("\n}", start) + 2]
    types = text[text.index("typedef struct HeightResult71820"):text.index("void func_15143874")]
    externs = text[text.index("extern u8 D_800A3FD8"):start]
    declarations = '#include "game/angular_trail.h"\n' + types + externs
    report = native.main(body, tmp, declarations)
    assert report["cases"] == 912 and len(report["runs"]) == 11 and report["passes"]


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "raw.o"
        subprocess.run([*shlex.split(recipe)[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify_guest(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
        verify_native(GAME / SOURCE, folder)
