"""Verify the US attachment, hit effect and popup stores from the Make compiler command."""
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
SOURCE = "src/game/generated_1E73B0.c"
OBJECT = "build/" + SOURCE + ".o"
# Retail entry, words, raw relocation sites and stores that must compile directly.
CASES = (
    (0x151BD828, 345, 41, (*range(0x3C0, 0x3D8, 4), 0xD4, 0xD8, 0xF0, 0xF4, 0xF8, 0x230)),
    (0x151BEEE0, 122, 8, (0x74,)),
    (0x151BF340, 311, 20, (0x1D8,)),
)


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = list(csv.DictReader(stream))
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "attachments.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        for entry, words, sites, stores in CASES:
            name = f"func_{entry:08X}"
            guards = {int(row["offset"], 0) for row in rows if row["function"] == name}
            if guards.intersection(stores):
                raise ValueError(f"{name} lost a direct instruction")
            start = entry - base
            verify(target, name, entry, words, sites, guards, symbols, game[start:start + words * 4])


def verify(target, name, entry, words, sites, guards, symbols, linked):
    size = words * 4
    raw, refs = payload(target, name)
    fitted, bindings = payload(GAME / OBJECT, name)
    if len(raw) != size or len(refs) != sites:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, size, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if entry == 0x151BD828 and len(delta) > 98:
        raise ValueError("Paired attachment guard count increased")
    if delta != guards:
        raise ValueError(f"Guard offsets disagree with the compiler at {sorted(delta ^ guards)}")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + entry - 0x15000000)
        retail = stream.read(size)
    if symbols[name] != entry or struct.pack(f">{words}I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    print(f"{name} matches all {words} fitted words with {len(delta)} guards")


if __name__ == "__main__":
    main()
