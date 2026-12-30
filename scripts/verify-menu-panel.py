"""Check the multiplayer menu panel's IDO stack layout and retail slot."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_151EC648"
SOURCE = "src/game/generated_215960.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw):
    code, refs = payload(raw, NAME)
    words = list(struct.unpack(">669I", code))
    assert words[0] == 0x27BDFEE8 and len(refs) == 98
    assert hashlib.sha256(str(sorted(refs.items())).encode()).hexdigest() == (
        "22f73d00ab809c3c5238cca7fe65c5f139e7f18c2d166d110256099bc30c4875")
    # Undo just the local moves. Every opcode, register and other word
    # must agree with the pre-change compact object at b7977bc32.
    moves = (
        (0xF7, 0xFF, (409, 412, 413, 419, 613, 643)),  # slot count
        (0xA0, 0xCC, (406, 543)),                      # highlight
        (0x9C, 0xC8, (531, 532)),                      # slot Y
        (0x98, 0xC4, (418, 621, 640, 642)),            # cursor
        (0x8C, 0xB8, (415, 624)),                      # suggestions
    )
    for new, old, positions in moves:
        for i in positions:
            assert (words[i] >> 21) & 31 == 29 and words[i] & 65535 == new
            words[i] += old - new
    assert hashlib.sha256(struct.pack(">669I", *words)).hexdigest() == (
        "5983dcb49173a9e16d692c204b90b106d42147d2d5fa3b72dfdc859b8ec5ad34")

    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = {int(r["offset"], 0) // 4 for r in csv.DictReader(stream)
                  if r["function"] == NAME}
    assert len(guards) == 266 and guards.isdisjoint({415, 418, 613, 642, 643})
    output, bindings = payload(GAME / OBJECT, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151EC648 and len(output) == 2644
    pos = elf_slot_offset(elf, symbols[NAME], len(output))
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x219AF8:0x21A54C]
    assert elf[pos:pos+2644] == retail
    assert tuple(bound_blob(output, bindings, symbols)) == struct.unpack(">661I", retail)
    print("16 stack offsets, 98 relocation sites and 661 linked words verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "menu.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw)
