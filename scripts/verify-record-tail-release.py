"""Verify the US record tail release guard set from the Make compiler command."""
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
SOURCE = "src/game/generated_13D350.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_15114B94"
ENTRY = 0x15114B94
SIZE = 76 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "release.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 13 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    allowed = {5, 8, 10, 12, 13, 14, 15, 17, 19, 22, 26, 29, 30, 33, 35, 37,
               43, 44, 45, 47, 48, *range(51, 64), 65, 67, 70, 71}
    if struct.unpack_from(">I", raw)[0] != 0x27BDFFD8:
        raise ValueError("Expected a 40-byte frame")
    if delta != {int(row["offset"], 0) for row in rows} or len(rows) != len(delta):
        raise ValueError("Release guards must cover each compiler difference exactly once")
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
    if symbols[NAME] != ENTRY or struct.pack(">76I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    caller = 0x1508EEE4
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + caller - 0x15000000)
        window = stream.read(8)
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    if struct.unpack_from(">I", window)[0] != jal or game[caller-base:caller-base+8] != window:
        raise ValueError("Release call or delay slot changed")

    from tools.tests import game_record_tail_release_15114b94_oracle as model

    cases = model.cases()
    for words in (struct.unpack(">76I", retail), bound_blob(raw, refs, symbols)):
        visited = set()
        for case in cases:
            cpu = model.Oracle(words, case)
            cpu.run()
            visited.update(cpu.visits)
            expected, calls = model.reference(case)
            if model.public(cpu.memory) != expected or cpu.calls != calls:
                raise ValueError(f"Record release output differs for {case}")
            if (cpu.r[16:24] != cpu.before[16:24] or cpu.r[28:] != cpu.before[28:]
                    or cpu.f[20:] != cpu.before_f[20:]):
                raise ValueError(f"Saved registers changed for {case}")
        if not set(range(ENTRY, ENTRY + SIZE, 4)) <= visited:
            raise ValueError("Incomplete record release instruction coverage")
    print(f"{NAME} matches 76 words with {len(rows)} guards, {len(cases)} cases per stream")


if __name__ == "__main__":
    main()
