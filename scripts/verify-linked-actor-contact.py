"""Check the linked actor contact handler against its linked and retail US slots."""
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
NAME = "func_15052F9C"
OWNER = "build/src/game_77AD0.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    prep, = [line for line in plan.splitlines() if line.endswith(" > " + cmd[-1])]
    source = tmp / "processed.c"
    with source.open("wb") as stream:
        subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    obj = tmp / "contact.o"
    subprocess.run([*cmd[:-2], obj, source], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 736 and len(refs) == len(bindings) == 14
    assert (raw, refs) == (fitted, bindings)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15052F9C
    at = elf_slot_offset(elf, symbols[NAME], 736)
    image = (GAME / "conker.us.bin").read_bytes()
    retail = image[0x8044C:0x8072C]
    assert struct.pack(">184I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+736] == retail
    caller = 0x1505501C
    call = elf_slot_offset(elf, caller, 8)
    pos = caller - 0x15000000 + 0x2D4B0
    assert elf[call:call+8] == image[pos:pos+8]
    assert struct.unpack_from(">I", elf, call)[0] == 0x0C000000 | ((symbols[NAME] >> 2) & 0x3FFFFFF)
    print("184 words, zero guards, 14 relocation sites and caller delay slot verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
