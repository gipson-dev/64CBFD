"""Verify the US sequence completion guard set from the Make compiler command."""
import csv
import hashlib
import json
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
SOURCE = "src/game/generated_49D30.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1501E81C"
ENTRY = 0x1501E81C
SIZE = 127 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "sequence.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 62:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    # Pin the raw instructions and bindings covered by the 26-path proof.
    digest = hashlib.sha256(raw + json.dumps(refs, sort_keys=True).encode()).hexdigest()
    if digest != "867efcf6790571c49dd3c3bcd681fc357d6af5506fad014dd2ec4d1bd139dcea" or len(delta) != 38:
        raise ValueError("Sequence completion needs a new dataflow proof")
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Sequence completion guards must cover each compiler difference exactly once")
    for row in rows:
        i = int(row["offset"], 0)
        if row["omit"] != "false" or row["insert_after"] or row["insert_after_relocations"]:
            raise ValueError(f"Unexpected instruction insertion or omission at {i:#x}")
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
    if symbols[NAME] != ENTRY or struct.pack(">127I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    print(f"{NAME} matches 127 words with {len(rows)} guards and 62 relocation sites")


if __name__ == "__main__":
    main()
