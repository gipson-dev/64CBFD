"""Verify the US actor trail callback from the Make compiler command."""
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

from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game/generated_204660.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151D7A38"
ENTRY = 0x151D7A38
SIZE = 166 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "trail.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 3 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if raw[:4] != bytes.fromhex("27bdff38"):
        raise ValueError("Expected a 200-byte frame")
    allowed = {29, 32, 37, 38, 59, 62, 82, 85, 86, 87, 89, 91, 100, 102, 103, 104,
               107, 108, 111, 113, 115, 116, 117, 118, 120, 121, 123, 124, 125,
               143, 145, 146, 147, 149}
    delta = {i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]}
    if (not delta <= {4*i for i in allowed} or len(delta) != len(rows)
            or delta != {int(row["offset"], 0) for row in rows}):
        raise ValueError("Unexpected sampler guard coverage")
    for row in rows:
        offset = int(row["offset"], 0)
        word = offset // 4
        before = struct.unpack_from(">I", raw, offset)[0]
        after = struct.unpack_from(">I", fitted, offset)[0]
        mask = 31 << 16  # rt
        if word in {85, 87, 145, 149}:
            mask = 31 << 21  # rs
        elif word == 86:
            mask = 31 << 11  # rd
        elif word in {103, 107, 113, 116, 120, 124, 147}:
            mask |= 31 << 21
        if ((before ^ after) & ~mask or before != int(row["expected"], 0)
                or after != int(row["replacement"], 0)):
            raise ValueError(f"Unexpected register change at word {word}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">166I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22ED3C)
        data = elf.read_bytes()
        slot = elf_slot_offset(data, 0x8008A23C + 16 * 4, 4)
        if stream.read(4) != data[slot:slot+4] or data[slot:slot+4] != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected callback table entry for slot 16")
        for address, size in ((0x15147740, 400), (0x151D8718, 76)):
            stream.seek(0x2D4B0 + address - 0x15000000)
            if game[address-base:address-base+size] != stream.read(size):
                raise ValueError(f"Caller or integrator changed at {address:#x}")
    print(f"{NAME} matches 166 words with {len(rows)} guards, dispatcher and integrator verified")


if __name__ == "__main__":
    main()
