"""Check the actor trail shaping callback against its linked and retail US slots."""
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
NAME = "func_151D7CD0"
OWNER = "build/src/game/generated_204660.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "trail.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1012 and refs == bindings and len(refs) == 13
    # Keep the vector passed to the magnitude helper at SP + 0x98.
    assert unpack_from(">I", raw, 47 * 4)[0] == 0x27A40098
    # The running trail length survives the wrap calls at the retail stack offset.
    assert unpack_from(">I", raw, 117 * 4)[0] == 0xE7B600AC
    assert unpack_from(">I", raw, 123 * 4)[0] == 0xC7B600AC
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1012, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 58 and offsets == [int(row["offset"], 0) for row in rows]
    # The retained Z component, phase update and alpha conversion now emit directly.
    direct = (90, 95, 125, 127, 133, 154, 155, 167, 170, 202, 208, 210, 213, 219, 225)
    assert set(offsets).isdisjoint(4 * word for word in direct)
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151D7CD0
    at = elf_slot_offset(elf, symbols[NAME], 1012)
    retail = (GAME / "conker.us.bin").read_bytes()[0x205180:0x205574]
    assert struct.pack(">253I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1012] == retail
    from tools.experiments.game_actor_classifier_candidates import sections
    base, data = sections(GAME / "build/conker.us.elf")[".game_data"]
    entry = 0x8008A284 + 4 * 4 - base
    assert 0 <= entry <= len(data) - 4
    assert unpack_from(">I", data, entry)[0] == symbols[NAME]
    print("253 words verified, 58 guards, total at SP+0xAC, trail callback slot 4")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
