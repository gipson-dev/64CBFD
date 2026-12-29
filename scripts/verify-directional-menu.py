"""Verify the US directional menu routine directly from the Make compiler command."""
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
SOURCE = "src/game/generated_E4070.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150B7220"
ENTRY = 0x150B7220
SIZE = 116 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        if any(row["function"] == NAME for row in csv.DictReader(stream)):
            raise ValueError(f"{NAME} must compile without guards")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "menu.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    if len(raw) != SIZE or len(refs) != 8 or (raw, refs) != payload(GAME / OBJECT, NAME):
        raise ValueError("Compiler and fitted code or relocation bindings differ")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">116I", *bound_blob(raw, refs, symbols)) != linked or linked != retail:
        raise ValueError("Bound IDO code, linked slot or retail image differ")
    print(f"{NAME} matches all 116 words with eight relocation sites and zero guards")


if __name__ == "__main__":
    main()
