"""Verify the US effect curve callback guard set from the Make compiler command."""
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
SOURCE = "src/game/generated_1CC440.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151A175C"
ENTRY = 0x151A175C
SIZE = 96 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "curve.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 2 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    allowed = {*range(30, 36), *range(45, 56), *range(58, 76), 81, 90}
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Curve guards must cover each compiler difference exactly once")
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
    if symbols[NAME] != ENTRY or struct.pack(">96I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    data_base, data = image[".game_data"]
    slot = 0x8008CA08 - data_base
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2314C8)
        pointer = stream.read(4)
    if pointer != struct.pack(">I", ENTRY) or data[slot:slot+4] != pointer:
        raise ValueError("Effect curve callback address changed")

    from tools.tests import game_effect_curve_callback_151a175c_oracle as model

    cases = model.cases()
    for words in (struct.unpack(">96I", retail), bound_blob(raw, refs, symbols)):
        visited = set()
        for case in cases:
            cpu = model.Oracle(words, case)
            cpu.run()
            visited.update(cpu.visits)
            expected = model.reference(case, cpu.initial)
            if model.public(cpu.memory) != model.public(expected):
                raise ValueError(f"Effect curve output differs for {case}")
            if (cpu.r[16:24] != cpu.before[16:24] or cpu.r[28:] != cpu.before[28:]
                    or cpu.f[20:] != cpu.before_f[20:]):
                raise ValueError(f"Saved registers changed for {case}")
        if not set(range(ENTRY, ENTRY + SIZE, 4)) <= visited:
            raise ValueError("Incomplete effect curve instruction coverage")
    print(f"{NAME} matches 96 words with {len(rows)} guards, {len(cases)} cases per stream")


if __name__ == "__main__":
    main()
