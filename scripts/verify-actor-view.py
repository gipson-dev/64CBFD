"""Check the actor-view camera's IDO stack layout and retail slot."""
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

NAME = "func_15120158"
SOURCE = "src/game/generated_14D110.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw):
    code, refs = payload(raw, NAME)
    words = list(struct.unpack(">1228I", code))
    assert words[0] == 0x27BDFF50 and len(refs) == 113
    assert hashlib.sha256(str(sorted(refs.items())).encode()).hexdigest() == (
        "45d3e4baa67ee6af30b4c0cd755f9a157ee628c15017408b7c8a0787aca77b2a")
    # Undo just the local moves. Every opcode, register and other word
    # must agree with the pre-change compact object at f0ed3378b.
    moves = (
        (0x80, 0x84, (401, 403, 414, 416)),  # sensitivity
        (0x88, 0x8C, (912, 917)),            # projection
        (0x64, 0x6C, (1119, 1123, 1131)),    # scale
        (0x68, 0x70, (1130, 1135)),          # x
        (0x70, 0x68, (1151, 1157)),          # target Z
    )
    for new, old, positions in moves:
        for i in positions:
            assert (words[i] >> 21) & 31 == 29 and words[i] & 65535 == new
            words[i] += old - new
    assert hashlib.sha256(struct.pack(">1228I", *words)).hexdigest() == (
        "7fe1fe0834180c8ad32fde78aeb57394c73efc0022de1c53f790d9da15d5c7e5")

    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = {int(r["offset"], 0) // 4 for r in csv.DictReader(stream)
                  if r["function"] == NAME}
    assert len(guards) == 194
    assert all(guards.isdisjoint(positions) for _, _, positions in moves)
    output, bindings = payload(GAME / OBJECT, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15120158 and len(output) == 4920
    pos = elf_slot_offset(elf, symbols[NAME], len(output))
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x14D608:0x14E940]
    assert elf[pos:pos+4920] == retail
    assert tuple(bound_blob(output, bindings, symbols)) == struct.unpack(">1230I", retail)
    print("13 stack offsets, 113 relocation sites and 1,230 linked words verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "actor-view.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw)
