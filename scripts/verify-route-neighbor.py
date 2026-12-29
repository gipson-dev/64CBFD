"""Verify the US five-neighbor route selector from the Make compiler command."""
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
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150888A8"
ENTRY = 0x150888A8
SIZE = 88 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == NAME}
    direct = (10, 30, 31, 37, 39, 43, 44, 46, 47, 49, 50, 52, 54, 66, 67, 72, 82)
    if guards.intersection(4 * i for i in direct):
        raise ValueError("The recovered selector instructions must compile directly")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact build/" + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "selector.o"
        # Use the same assembly preprocessing as the mixed owner in Make.
        preprocess, = [line.split(" > ")[0] for line in plan.splitlines()
                       if line.endswith(" > build/" + SOURCE)]
        unit = target.with_suffix(".c")
        with unit.open("wb") as output:
            subprocess.run(shlex.split(preprocess), cwd=GAME, stdout=output, check=True)
        command[-2:] = [str(target), str(unit)]
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(refs) != 2:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    # Only the three copies of an already masked ID may differ in opcode.
    for offset in delta:
        before = struct.unpack_from(">I", raw, offset)[0]
        after = struct.unpack_from(">I", fitted, offset)[0]
        if before >> 26 != after >> 26:
            if offset // 4 not in (38, 58, 78) or (before, after) != (0x30EC00FF, 0x00606025):
                raise ValueError(f"Unexpected selector opcode change at {offset:#x}")
    if delta != guards:
        raise ValueError(f"Guard offsets disagree with the compiler at {sorted(delta ^ guards)}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">88I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    # The route setup, actor update and route record update issue seven direct calls.
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    offsets = (0xB4674, 0xB4688, 0xB46D4, 0xB52C4, 0xB52DC, 0xB5F28, 0xB5F84)
    with (GAME / "conker.us.bin").open("rb") as stream:
        for offset in offsets:
            stream.seek(offset)
            pos = 0x15000000 + offset - 0x2D4B0 - base
            if game[pos:pos + 4] != jal or stream.read(4) != jal:
                raise ValueError(f"Unexpected selector call at ROM offset {offset:#x}")
    print(f"{NAME} matches all 88 fitted words with {len(delta)} guards and seven calls verified")


if __name__ == "__main__":
    main()
