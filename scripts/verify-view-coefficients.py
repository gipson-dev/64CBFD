"""Verify the US view coefficient guard set from the Make compiler command."""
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
SOURCE = "src/game/generated_18A8F0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1515D6D0"
ENTRY = 0x1515D6D0
SIZE = 145 * 4


def register_trace(code):
    """Track reaching definitions through the straight-line command writes."""
    values = list(range(32))
    trace = []
    for index, word in enumerate(struct.unpack(">145I", code)[78:141], 78):
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        if op == 0 and (word & 63) in (0, 33, 37):  # sll, addu, or
            dest = (word >> 11) & 31
            trace.append(("R", word & 2047, values[rs], values[rt]))
        elif op in (9, 12, 13, 15, 35):  # addiu, andi, ori, lui, lw
            dest = rt
            trace.append((op, word & 65535, values[rs]))
        elif op == 43:  # sw
            trace.append((op, word & 65535, values[rs], values[rt]))
            continue
        else:
            raise ValueError(f"Unexpected instruction at word {index}")
        if dest not in (*range(9, 16), 24, 25):
            trace.append(("fixed destination", dest))
        values[dest] = index
    return trace


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "coefficients.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 7 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    allowed = {78, 79, 81, 82, 83, 84, 85, 86, 88, 89, 90, 92, 93, 94, 95, 96,
               97, 99, 100, 103, 104, 105, 106, 107, 108, 111, 112, 113, 114, 115,
               118, 119, 121, 122, 125, 126, 132, 133, 135, 136, 139}
    if register_trace(raw) != register_trace(fitted):
        raise ValueError("Coefficient command data flow changed")
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Coefficient guards must cover each compiler difference exactly once")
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
    if symbols[NAME] != ENTRY or struct.pack(">145I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        for site in (0x15018ADC, 0x15018B88, 0x15019570, 0x15019664):
            stream.seek(0x2D4B0 + site - 0x15000000)
            window = stream.read(8)
            jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
            if struct.unpack_from(">I", window)[0] != jal or game[site-base:site-base+8] != window:
                raise ValueError(f"Call or delay slot changed at {site:#x}")
    print(f"{NAME} matches 145 words with {len(rows)} guards, four callers verified")


if __name__ == "__main__":
    main()
