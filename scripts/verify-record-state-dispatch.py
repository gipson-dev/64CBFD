"""Verify the US record-state dispatcher from the Make compiler command."""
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
SOURCE = "src/game/generated_CDE80.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150A24C0"
ENTRY = 0x150A24C0
SIZE = 69 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    guards = {int(row["offset"], 0) for row in rows}
    # Only temporary register fields around the service call still differ.
    fields = {12: (16,), 17: (16,), 24: (16,), 27: (16,), 28: (16,), 29: (16,),
              30: (16,), 31: (11,), 32: (21,), 37: (21, 16), 38: (16,),
              40: (16,), 44: (16,), 47: (21,)}
    if len(guards) != len(rows) or not guards <= {4 * index for index in fields}:
        raise ValueError("Unexpected guards on the record-state dispatcher")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "dispatch.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or refs != bindings or len(refs) != 1:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if delta != guards or len(fitted) != SIZE:
        raise ValueError(f"Unexpected dispatch differences at {sorted(delta ^ guards)}")
    for row in rows:
        offset = int(row["offset"], 0)
        mask = sum(31 << shift for shift in fields[offset // 4])
        if (int(row["expected"], 0) ^ int(row["replacement"], 0)) & ~mask:
            raise ValueError(f"Non-register change at {offset:#x}")
        if (struct.unpack_from(">I", raw, offset)[0] != int(row["expected"], 0) or
                struct.unpack_from(">I", fitted, offset)[0] != int(row["replacement"], 0)):
            raise ValueError(f"Stale guard at {offset:#x}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">69I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    with (GAME / "conker.us.bin").open("rb") as stream:
        offset = 0xCEFF8
        stream.seek(offset)
        pos = 0x15000000 + offset - 0x2D4B0 - base
        if game[pos:pos + 4] != jal or stream.read(4) != jal:
            raise ValueError("Unexpected dispatcher call")
    print(f"{NAME} matches 69 words with {len(guards)} guards, caller verified")


if __name__ == "__main__":
    main()
