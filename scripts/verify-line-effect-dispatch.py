"""Check the line effect dispatcher against its linked and retail US slots."""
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
NAME = "func_1514C470"
OWNER = "build/src/game/generated_176A00.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def schedule(raw, refs):
    words = list(struct.unpack(">130I", raw))
    # Preserve the exact callee-save slots and permute only their store order.
    words[1], words[4], words[15], words[16] = words[16], words[1], words[4], words[15]
    # Rotate the three live FP roles in the indicated instruction fields.
    roles = {26: 20, 20: 24, 24: 26}
    for shift, offsets in (
        (16, [0x18, 0x158, 0x1bc]),
        (11, [0x14, 0x58, 0x70, 0x98, 0xa4, 0xd4, 0xe0, 0x14c, 0x1ac, 0x1c0, 0x1cc]),
        (6, [0x108, 0x118, 0x1ac, 0x1c0, 0x1cc]),
    ):
        for offset in offsets:
            i = offset // 4
            reg = (words[i] >> shift) & 31
            words[i] ^= (reg ^ roles[reg]) << shift
    # Advance X before the ordinal sign extension and remaining-count test.
    words[110], words[111], words[112] = words[112], words[110], words[111]
    return struct.pack(">130I", *words), refs


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "line.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 520 and len(refs) == len(bindings) == 2
    assert schedule(raw, refs) == (fitted, bindings)
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 520, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 21 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["filename"] == "generated_176A00"
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1514C470
    at = elf_slot_offset(elf, symbols[NAME], 520)
    image = (GAME / "conker.us.bin").read_bytes()
    retail = image[0x179920:0x179B28]
    assert struct.pack(">130I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+520] == retail
    print("130 words verified, 21 guards and two unchanged relocation sites")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
