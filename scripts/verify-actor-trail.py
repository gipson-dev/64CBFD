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
    paired = OBJECT + ".paired.compact"
    if f"--function-object {NAME}={paired}" not in plan:
        raise ValueError("Trail sampler is not using the paired object")
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + paired + " " + SOURCE)]
    if "-Wo,-rege,5" not in command:
        raise ValueError("Unexpected trail register profile")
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
    # Follow each temporary from its definition through the last use.
    # Only the indicated register fields may change. Word 120 exchanges
    # the two inputs of a branch on inequality.
    rs, rt, rd = 21, 16, 11
    changes = {}

    def rename(old, new, *sites):
        for word, shift in sites:
            changes.setdefault(word, []).append((shift, old, new))

    rename(8, 4, (27, rt), (30, rs), (30, rt), (43, rs), (57, rs))
    rename(25, 8, (29, rt), (32, rt), (89, rt), (91, rt))
    rename(10, 11, (37, rt), (38, rt))
    rename(3, 2, (54, rt), (55, rs), (59, rs), (63, rs), (76, rt))
    rename(12, 13, (59, rt), (62, rt))
    rename(13, 14, (82, rt), (85, rs))
    rename(14, 15, (86, rd), (87, rs))
    rename(9, 10, (100, rt), (103, rs))
    rename(10, 9, (103, rt), (104, rt))
    rename(24, 15, (120, rs))
    rename(15, 24, (120, rt))
    rename(9, 8, (124, rt), (125, rt))
    rename(12, 11, (146, rt), (147, rt))

    if [int(row["offset"], 0) for row in rows] != [4*i for i in sorted(changes)]:
        raise ValueError("Unexpected sampler guard coverage")
    expected = list(struct.unpack(">166I", raw))
    for row in rows:
        word = int(row["offset"], 0) // 4
        if (expected[word] != int(row["expected"], 0) or row["insert_after"]
                or row["omit"] != "false" or row["expected_relocations"] != row["replacement_relocations"]):
            raise ValueError(f"Unexpected sampler guard at word {word}")
        for shift, old, new in changes[word]:
            if (expected[word] >> shift) & 31 != old:
                raise ValueError(f"Unexpected compiler register at word {word}")
            expected[word] ^= (old ^ new) << shift
        if expected[word] != int(row["replacement"], 0):
            raise ValueError(f"Unexpected replacement at word {word}")
    if struct.pack(">166I", *expected) != fitted:
        raise ValueError("Register changes do not reproduce the fitted sampler")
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
