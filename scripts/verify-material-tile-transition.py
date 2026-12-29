"""Verify the US guard-free material tile callbacks from the Make compiler command."""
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
SOURCE = "src/game/generated_105760.c"
OBJECT = "build/" + SOURCE + ".o"
# Entry address, instruction count, relocation sites, material table index.
CALLBACKS = (
    (0x150D82BC, 71, 4, 1),
    (0x150D83D8, 110, 8, 19),
)


def verify(target, symbols, image, stream, entry, words, relocations, index):
    name = f"func_{entry:08X}"
    raw, refs = payload(target, name)
    fitted, bindings = payload(GAME / OBJECT, name)
    if len(raw) != words * 4 or len(refs) != relocations:
        raise ValueError(f"{name} has unexpected compiler extent or relocation count")
    if (raw, refs) != (fitted, bindings):
        raise ValueError(f"{name} differs from its fitted object")

    base, game = image[".game"]
    linked = game[entry - base:entry - base + len(raw)]
    stream.seek(0x2D4B0 + entry - 0x15000000)
    bound = struct.pack(f">{words}I", *bound_blob(raw, refs, symbols))
    if symbols[name] != entry or bound != linked or linked != stream.read(len(raw)):
        raise ValueError(f"{name} differs from linked code or retail image")

    data_base, data = image[".game_data"]
    slot = 0x800841C0 + index * 4 - data_base
    stream.seek(0x228C80 + index * 4)
    pointer = struct.pack(">I", entry)
    if stream.read(4) != pointer or data[slot:slot+4] != pointer:
        raise ValueError(f"Material callback table entry {index} changed")
    print(f"{name} matches {words} words and {relocations} relocations directly, callback {index} verified")


def main():
    names = {f"func_{entry:08X}" for entry, *_ in CALLBACKS}
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            if row["function"] in names:
                raise ValueError(f"{row['function']} must compile directly")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "tile.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        with (GAME / "conker.us.bin").open("rb") as stream:
            for callback in CALLBACKS:
                verify(target, symbols, image, stream, *callback)


if __name__ == "__main__":
    main()
