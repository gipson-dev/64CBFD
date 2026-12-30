"""Check the segment emitter against its linked and retail US slots."""
import csv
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

GAME = ROOT / "conker"
NAME = "func_150B6110"
OWNER = "build/src/game/generated_E2DA0.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "segment.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 832 and len(refs) == len(bindings) == 17
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 832, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 12 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150B6110
    at = elf_slot_offset(elf, symbols[NAME], 832)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0xE35C0:0xE3900]
    assert struct.pack(">208I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+832] == retail
    assert struct.unpack_from(">I", rom, 0x22F0C0)[0] == symbols[NAME]
    # All stores in this straight-line window write disjoint private stack bytes.
    assert refs == bindings and not any(71 * 4 <= i < 84 * 4 for i in refs)
    assert all(71 * 4 <= i < 84 * 4 for i in offsets)
    stores = struct.unpack_from(">13I", raw, 71 * 4)
    assert sorted(stores) == sorted(struct.unpack_from(">13I", fitted, 71 * 4))
    written = set()
    for word in stores:
        size = {40: 1, 41: 2, 43: 4, 57: 4}[word >> 26]
        offset = word & 0xFFFF
        assert ((word >> 21) & 31) == 29 and offset % size == 0
        assert 0x8C <= offset < offset + size <= 0xBC
        span = range(offset, offset + size)
        assert written.isdisjoint(span)
        written.update(span)
    print("208 words verified, 12 guards, 13 disjoint stack stores, callback slot 70")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
