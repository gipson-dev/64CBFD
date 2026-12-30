"""Compare endpoint burst draw scheduling, guarded relocations and the US slot."""
import csv
import runpy
import shlex
import sys
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.pad_generated_object import parse_object
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

ENTRY = 0x151C577C
NAME = f"func_{ENTRY:08X}"
OBJ = "build/src/game/generated_1F2730.c.o"


BASE = "D_800AAACC"
PAIRS = ((76, 77), (131, 132), (133, 134), (185, 186),
         (225, 226), (227, 228), (274, 278), (340, 341))
POOL = bytes.fromhex("3dcccccd 3e25e354 3e45a1cb 3dcccccd "
                     "3f2e978e bed2f1ab 3f736be3 3a83126f")


def check_pool(obj):
    """Check raw IDO constants and every use before rebasing the owner."""
    helpers = runpy.run_path(str(Path(__file__).with_name("verify-game-math-pools.py")))
    if helpers["read_pool"](obj) != POOL:
        raise ValueError("Unexpected endpoint burst float pool")
    text, functions, refs = parse_object(obj)
    start = functions[NAME]["value"]
    expected = {}
    for index, (hi, lo) in enumerate(PAIRS):
        expected[start + 4 * hi] = ("R_MIPS_HI16", 0)
        expected[start + 4 * lo] = ("R_MIPS_LO16", 4 * index)
    if helpers["pool_relocations"](text, refs) != expected:
        raise ValueError("Unexpected endpoint burst literal bindings")


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and OBJ + ".compact " in line]
    raw = tmp / "burst.o"
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    check_pool(raw)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == len(fitted) == 1784 and len(refs) == len(sites) == 51
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    for hi, lo in PAIRS:
        assert sites[4 * hi] == [("R_MIPS_HI16", BASE)]
        assert sites[4 * lo] == [("R_MIPS_LO16", BASE)]
    refs = {i: [(kind, BASE if name == ".rodata" else name) for kind, name in row]
            for i, row in refs.items()}
    changed = {i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != sites.get(i)}
    assert changed == {int(row["offset"], 16) for row in rows}
    assert len(changed) == len(rows) <= 7
    # Retail retains a second 0.1f at +0x0C before the mist coefficient.
    for index, (_, lo) in enumerate(PAIRS):
        addend = struct.unpack_from(">H", fitted, 4 * lo + 2)[0]
        assert addend == 4 * (index + (index >= 3))
    for row in rows:
        i = int(row["offset"], 16)
        assert struct.unpack_from(">I", code, i)[0] == int(row["expected"], 16)
        assert struct.unpack_from(">I", fitted, i)[0] == int(row["replacement"], 16)

    # The flash, spray and mist draw results must stay in their retail registers.
    draws = (35, 41, 124, 126, 128, 130, 136, 138, 140, 141, 199, 203, 220, 232)
    assert changed.isdisjoint(4 * index for index in draws)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[BASE] == 0x800AAACC
    pool = elf_slot_offset(elf, symbols[BASE], 36)
    assert elf[pool:pool+36] == POOL[:12] + POOL[:4] + POOL[12:]
    offset = elf_slot_offset(elf, ENTRY, len(code))
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(len(code))
    assert struct.pack(">446I", *bound_blob(fitted, sites, symbols)) == retail
    assert elf[offset:offset+len(code)] == retail
    print(f"{NAME} matched all 446 linked words with {len(rows)} guards")


if __name__ == "__main__":
    if len(sys.argv) == 2:
        check_pool(Path(sys.argv[1]))
    else:
        with tempfile.TemporaryDirectory(dir="/tmp") as directory:
            verify(Path(directory))
