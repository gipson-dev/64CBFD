"""Verify the US guard-free actor resource transition from the Make compiler command."""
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

GAME = ROOT / "conker"
SOURCE = "src/game/generated_AEB40.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150837D4"
ENTRY = 0x150837D4
SIZE = 70 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "resource.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 9 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if rows or raw != fitted or raw[:4] != bytes.fromhex("27bdffd0"):
        raise ValueError("Expected unmodified compiler code with a 48-byte frame")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">70I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
        for offset in (0x59E00, 0x5D124, 0xB0454, 0xB1204):
            stream.seek(offset)
            window = stream.read(8)
            site = 0x15000000 + offset - 0x2D4B0 - base
            if window[:4] != jal or game[site:site+8] != window:
                raise ValueError(f"Call or delay slot changed at ROM offset {offset:#x}")
    print(f"{NAME} matches 70 words without guards, four direct calls verified")


if __name__ == "__main__":
    main()
