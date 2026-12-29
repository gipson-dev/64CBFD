"""Verify the US controller polling guard set from the Make compiler command."""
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
SOURCE = "src/game/generated_48FD0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1501BBB8"
ENTRY = 0x1501BBB8
SIZE = 278 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "controller.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 60:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    bounds = {147, 148, 199, 220, 221, 270}
    snapshots = {155, 158, 160, 162, 226, 229, 232}
    allowed = bounds | snapshots
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Controller guards must cover each compiler difference exactly once")
    for row in rows:
        i = int(row["offset"], 0)
        if i // 4 not in allowed:
            raise ValueError(f"New compiler difference at {i:#x}")
        for code, table, field in ((raw, refs, "expected"), (fitted, bindings, "replacement")):
            reloc = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, [])) or "-"
            if int(row[field], 0) != struct.unpack_from(">I", code, i)[0] or row[field + "_relocations"] != reloc:
                raise ValueError(f"Stale {field} guard at {i:#x}")
        # Table end pointers use t3 instead of a1. The button mask uses a1 instead of v1.
        old, new = (11, 5) if i // 4 in bounds else (5, 3)
        word = struct.unpack_from(">I", raw, i)[0]
        for shift in (21, 16):
            if (word >> shift) & 31 == old:
                word ^= (old ^ new) << shift
        if word != struct.unpack_from(">I", fitted, i)[0] or refs.get(i) != bindings.get(i):
            raise ValueError(f"Unexpected register change at {i:#x}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">278I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    with (GAME / "conker.us.bin").open("rb") as stream:
        for pos in (0x45BFC, 0x46530):
            stream.seek(pos)
            offset = 0x15000000 + pos - 0x2D4B0 - base
            if stream.read(4) != call or game[offset:offset+4] != call:
                raise ValueError(f"Controller caller changed at {pos:#x}")
    print(f"{NAME} matches 278 words with {len(rows)} guards, both callers verified")


if __name__ == "__main__":
    main()
