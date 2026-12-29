"""Verify the US proximity cone guard set from the Make compiler command."""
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
SOURCE = "src/game_A28B0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150768DC"
ENTRY = 0x150768DC
SIZE = 160 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "cone.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 19 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    # IDO assigns own index, ID policy and loop bound to s5, s6 and fp.
    # Only these register fields may change. Keep saves and restores fixed.
    fields = {24: (11,), 25: (21,), 29: (11,), 31: (16,), 33: (21, 16),
              36: (16,), 48: (16,), 50: (21,), 107: (16,), 144: (16,)}
    rename = {21: 30, 22: 21, 30: 22}
    words = struct.unpack(">160I", raw)
    if words[0] != 0x27BDFFA8:
        raise ValueError("Unexpected search frame")
    for index, shifts in fields.items():
        word = words[index]
        for shift in shifts:
            reg = (word >> shift) & 31
            word ^= (reg ^ rename[reg]) << shift
        if word != struct.unpack_from(">I", fitted, index * 4)[0]:
            raise ValueError(f"Unexpected register allocation at word {index}")
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Cone guards must cover each compiler difference exactly once")
    for row in rows:
        i = int(row["offset"], 0)
        if i // 4 not in fields:
            raise ValueError(f"New compiler difference at {i:#x}")
        for code, table, field in ((raw, refs, "expected"), (fitted, bindings, "replacement")):
            reloc = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, [])) or "-"
            if int(row[field], 0) != struct.unpack_from(">I", code, i)[0] or row[field + "_relocations"] != reloc:
                raise ValueError(f"Stale {field} guard at {i:#x}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">160I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22B31C)
        if stream.read(4) != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected retail handler for command 0x4B")
        site = 0x1507BC14
        stream.seek(0x2D4B0 + site - 0x15000000)
        if game[site-base:site-base+412] != stream.read(412):
            raise ValueError("Script dispatcher changed")
    print(f"{NAME} matches 160 words with {len(rows)} guards, retail slot and dispatcher verified")


if __name__ == "__main__":
    main()
