"""Verify the US link trail guard set from the Make compiler command."""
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
from verify_ido_slots import bind_literal_base, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_100810.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_150D3FD4"
ENTRY = 0x150D3FD4
SIZE = 203 * 4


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
        refs = bind_literal_base(refs, "D_800A09EC")

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 8 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    allowed = {75, 96, 97, 104, 112, 116, 117, 118, 119, 120, 121, 122, 123, 124,
               126, 127, 128, 129, 130, 133, 134, 160, 161, 163, 164, 165, 166, 167,
               169, 170, 171, 175, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186,
               187, 188, 189, 190, 191, 192, 193, 194}
    words = struct.unpack(">203I", raw)
    if words[0] != 0x27BDFF70 or words[95] != 0x01681821 or words[189] != 0x01281821:
        raise ValueError("Unexpected trail frame or sample address calculations")
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Trail guards must cover each compiler difference exactly once")
    for row in rows:
        i = int(row["offset"], 0)
        if i // 4 not in allowed:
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
    if symbols[NAME] != ENTRY or struct.pack(">203I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22ED48)
        if stream.read(4) != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected callback in D_8008A284[1]")
        site = 0x15147898
        stream.seek(0x2D4B0 + site - 0x15000000)
        window = stream.read(8)
        if struct.unpack_from(">I", window)[0] & 0xFC1FFFFF != 0xF809 or game[site-base:site-base+8] != window:
            raise ValueError("Dispatcher jalr or delay slot changed")
    print(f"{NAME} matches 203 words with {len(rows)} guards, callback slot and dispatcher verified")


if __name__ == "__main__":
    main()
