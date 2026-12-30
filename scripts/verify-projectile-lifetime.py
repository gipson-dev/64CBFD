"""Verify the US projectile lifetime schedule from the Make compiler command."""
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
SOURCE = "src/game/generated_1ED0F0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151C1180"
ENTRY = 0x151C1180
SIZE = 252 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "projectile.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 21 or refs != bindings:
        raise ValueError("Projectile extent or bindings changed")

    # Only the attachment pointer moves from v0 to v1. Both loads use rt.
    # The null test and the three coordinate destination loads use rs.
    shifts = {0x2D8: 16, 0x360: 16, 0x364: 21, 0x370: 21, 0x388: 21, 0x3A0: 21}
    if sorted(int(row["offset"], 0) for row in rows) != sorted(shifts):
        raise ValueError("Expected exactly the six attachment guards")
    predicted = bytearray(raw)
    for row in rows:
        offset = int(row["offset"], 0)
        shift = shifts[offset]
        word = struct.unpack_from(">I", raw, offset)[0]
        if (row["filename"] != "generated_1ED0F0" or row["omit"] != "false"
                or row["insert_after"] or row["insert_after_relocations"]
                or offset in refs or row["expected_relocations"] != "-"
                or row["replacement_relocations"] != "-"):
            raise ValueError(f"Unexpected guard operation at {offset:#x}")
        if (word >> shift) & 31 != 2 or word != int(row["expected"], 0):
            raise ValueError(f"Expected a v0 operand at {offset:#x}")
        replacement = word | (1 << shift)
        if replacement != int(row["replacement"], 0):
            raise ValueError(f"Expected a v1 operand at {offset:#x}")
        struct.pack_into(">I", predicted, offset, replacement)
    if predicted != fitted:
        raise ValueError("Fitted object differs beyond the attachment register")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    retail = (GAME / "conker.us.bin").read_bytes()
    if struct.unpack_from(">I", retail, 0x22E398)[0] != ENTRY or symbols[NAME] != ENTRY:
        raise ValueError("Projectile lifetime callback moved")
    bound = struct.pack(">252I", *bound_blob(fitted, bindings, symbols))
    if bound != linked or linked != retail[0x1EE630:0x1EE630 + SIZE]:
        raise ValueError("Projectile object, ELF and retail slot must agree")
    print(f"{NAME} matches 252 words with six register guards and 21 relocation sites")


if __name__ == "__main__":
    main()
