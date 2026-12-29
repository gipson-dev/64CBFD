"""Verify the US guard-free scaled segment callback from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1E6260.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151B9408"
ENTRY = 0x151B9408
SIZE = 150 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "segment.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 4 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if rows or raw != fitted or raw[:4] != bytes.fromhex("27bdff58"):
        raise ValueError("Expected unmodified compiler code with a 168-byte frame")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">150I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22FBCC)
        data = elf.read_bytes()
        slot = elf_slot_offset(data, symbols["D_8008B0F0"] + 7 * 4, 4)
        if stream.read(4) != data[slot:slot+4] or data[slot:slot+4] != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected callback table entry for slot 7")
        for address, size in ((0x151603FC, 164), (0x150A7960, 160)):
            stream.seek(0x2D4B0 + address - 0x15000000)
            if game[address-base:address-base+size] != stream.read(size):
                raise ValueError(f"Caller or point transform changed at {address:#x}")
    print(f"{NAME} matches 150 words without guards, dispatcher and transform verified")


if __name__ == "__main__":
    main()
