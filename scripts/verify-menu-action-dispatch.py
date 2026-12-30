"""Check the menu action dispatcher against its linked and retail US slots."""
import csv
from struct import unpack_from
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
NAME = "func_151E4BD8"
OWNER = "build/src/game/generated_20AE20.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def schedule(raw, refs):
    """Recover register allocation, independent setup order and both additions."""
    words = list(struct.unpack(">123I", raw))

    def reg(i, shift, old, new):
        assert (words[i] >> shift) & 31 == old
        words[i] += (new - old) << shift

    # Table base and signed action occupy a2 and a0 in opposite order.
    for i, shift in ((1, 16), (4, 16), (4, 21), (23, 16), (33, 16)):
        reg(i, shift, 6, 4)
    for i, shift in ((24, 16), (67, 21), (70, 16), (71, 21)):
        reg(i, shift, 4, 6)
    for i in (23, 33):
        assert words[i] & 0xfc0007ff == 0x21
        rs, rt = (words[i] >> 21) & 31, (words[i] >> 16) & 31
        reg(i, 21, rs, rt)
        reg(i, 16, rt, rs)

    # Shifted sequence index, state 6 and mode 1 each have a single use.
    for start, end, old, new in ((70, 100, 14, 13), (96, 99, 15, 14), (102, 104, 24, 15)):
        reg(start, 11 if start == 70 else 16, old, new)
        reg(end, 16, old, new)

    # Preserve the store between the two selector reads and the multiply order.
    order = list(range(123))
    order[22:32] = [27, 31, 22, 23, 24, 25, 26, 30, 28, 29]
    return (struct.pack(">123I", *(words[i] for i in order)),
            {4*j: refs[4*i] for j, i in enumerate(order) if 4*i in refs})


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "menu.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 492 and len(refs) == len(bindings) == 48
    assert schedule(raw, refs) == (fitted, bindings)
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 492, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 21 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151E4BD8
    at = elf_slot_offset(elf, symbols[NAME], 492)
    retail = (GAME / "conker.us.bin").read_bytes()[0x212088:0x212274]
    assert struct.pack(">123I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+492] == retail
    direct = elf_slot_offset(elf, 0x151E553C, 8)
    indirect = elf_slot_offset(elf, 0x151E5014, 16)
    assert unpack_from(">II", elf, direct) == (0x0D4792F6, 0)
    assert unpack_from(">4I", elf, indirect) == (0x3C19800E, 0x8F390A88, 0x0320F809, 0)
    print("123 words verified, 21 guards, direct and indirect caller windows")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
