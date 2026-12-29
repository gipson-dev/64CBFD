"""Verify the US guard-free fading HUD text list from the Make compiler command."""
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
SOURCE = "src/game/generated_215960.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151EB96C"
ENTRY = 0x151EB96C
SIZE = 121 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == NAME}
    if guards:
        raise ValueError("The entire HUD list must compile directly")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "hud.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(refs) != 11:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if delta or (raw, refs) != (fitted, bindings):
        raise ValueError(f"Raw and fitted HUD code or bindings differ at {sorted(delta)}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">121I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    # The original HUD dispatcher selects callback slot 8 in D_8008FFF4.
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x234AD4)
        if stream.read(4) != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected HUD callback table entry")
    # Only the low halfword of the unsigned difference affects either result.
    for ticks in range(65536):
        signed_ticks = ticks if ticks < 32768 else ticks - 65536
        if ((ticks << 2) & 65535) != ((signed_ticks * 4) & 65535):
            raise ValueError(f"Fade scaling differs at {ticks}")
    print(f"{NAME} matches 121 words and 11 relocations directly with no guards")


if __name__ == "__main__":
    main()
