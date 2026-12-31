"""Check the compact sprite updater against its linked and retail US slots."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_compact_sprite_update_15167e0c_roles import symbolic

GAME = ROOT / "conker"
NAME = "func_15167E0C"
OWNER = "build/src/game_1944C0.c.o"


def check_motion(raw, fitted):
    # The approved schedule permutes loads in the motion block. Compare its
    # symbolic stores, tick dependencies, branch and live registers separately.
    assert hashlib.sha256(raw).hexdigest() == "3095b4d1daa9c67ccbb25c8d4da6d02ec9fe3c022c6ce9a897a170cc2fb4ddf2"
    words = struct.unpack(">195I", raw)
    target = struct.unpack(">195I", fitted)
    assert words[:48] == target[:48] and words[90:] == target[90:]
    assert words[0] == 0x27BDFFE0 and words[39] == 0x0060F809
    assert (words[40], words[44]) == (0xA3A7001B, 0x93A7001B)
    motion = symbolic(words)
    assert motion == symbolic(target)
    assert motion["tick_read_store_positions"] == [1, 3, 5]
    assert [offset for offset, _, _ in motion["writes"]] == [0x30, 0x22, 0x2E, 0x20, 0x2C, 0x24, 0x2D]


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "sprite.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert refs == bindings and len(refs) == 11
    check_motion(raw, fitted)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 780, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert len(offsets) == 33 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert i not in refs and row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15167E0C
    at = elf_slot_offset(elf, symbols[NAME], 780)
    retail = (GAME / "conker.us.bin").read_bytes()[0x1952BC:0x1955C8]
    assert struct.pack(">195I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+780] == retail
    print("195 words verified, 33 motion guards, completion flag at sp+0x1B")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
