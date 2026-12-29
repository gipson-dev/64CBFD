"""Verify the US actor movement guard set from the Make compiler command."""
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
SOURCE = "src/game/generated_11FF10.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150F34F4"
ENTRY = 0x150F34F4
SIZE = 959 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "movement.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 167:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    allowed = {652, 653, 654, 655, 659, 679, 681, 694, 695, 697, 703, 711, 745, 746}
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Movement guards must cover each compiler difference exactly once")
    for row in rows:
        i = int(row["offset"], 0)
        if i // 4 not in allowed:
            raise ValueError(f"New compiler difference at {i:#x}")
        for code, table, field in ((raw, refs, "expected"), (fitted, bindings, "replacement")):
            reloc = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, [])) or "-"
            if int(row[field], 0) != struct.unpack_from(">I", code, i)[0] or row[field + "_relocations"] != reloc:
                raise ValueError(f"Stale {field} guard at {i:#x}")
        if i // 4 in (745, 746):
            other = (745 + 746) * 4 - i
            if raw[i:i+4] != fitted[other:other+4] or refs[i] != bindings[other]:
                raise ValueError("Unexpected address scheduling change")
        else:
            # Only the table base and stride may trade t0 and t1.
            word = struct.unpack_from(">I", raw, i)[0]
            for shift in (21, 16, 11) if word >> 26 == 0 else (21, 16):
                if (word >> shift) & 31 in (8, 9):
                    word ^= 1 << shift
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
    if symbols[NAME] != ENTRY or struct.pack(">959I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    data_base, data = image[".game_data"]
    slot = 0x80086068 - data_base
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22AB28)
        pointer = stream.read(4)
    if pointer != struct.pack(">I", ENTRY) or data[slot:slot+4] != pointer:
        raise ValueError("Movement callback changed")
    print(f"{NAME} matches 959 words with {len(rows)} guards, callback verified")


if __name__ == "__main__":
    main()
