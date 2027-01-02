"""Check the trail interpolator's raw IDO schedule and linked US bytes."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1E37D0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_151B65D4"


def main():
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "trail.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    compiler = struct.unpack(">213I", raw)
    retail = struct.unpack(">213I", fitted)
    assert compiler[0] == retail[0] == 0x27BDFF48
    # IDO computes &point later. Compare corresponding instructions and
    # relocation sites without changing either object.
    order = list(range(213))
    order.insert(71, order.pop(86))
    assert compiler[86] == retail[71] == 0x27A40084
    assert all(refs.get(4*j) == bindings.get(4*i) for i, j in enumerate(order))
    assert {i: (compiler[j], retail[i]) for i, j in enumerate(order)
            if compiler[j] != retail[i]} == {
        75: (0xC4CC0014, 0xC4C20014),  # load fraction into f12 / f2
        77: (0x460CB03C, 0x4602B03C),  # compare with one
        80: (0x4500007B, 0x4500007A),  # same destination from adjacent PCs
        81: (0xE7AC0058, 0xE7A20058),  # spill to sp + 88
    }
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == list(range(71*4, 87*4, 4))
    for i, row in enumerate(rows, 71):
        assert int(row["expected"], 0) == compiler[i]
        assert int(row["replacement"], 0) == retail[i]
        assert not row["insert_after"] and row["omit"] == "false"
        for column, table in [("expected_relocations", refs), ("replacement_relocations", bindings)]:
            assert row[column] == ("|".join(f"{kind}:{sym}" for kind, sym in table.get(i*4, ())) or "-")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151B65D4
    offset = elf_slot_offset(elf, symbols[NAME], len(raw))
    linked = struct.pack(">213I", *bound_blob(fitted, bindings, symbols, elf_order=True))
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0x1E3A84)
        assert linked == elf[offset:offset+len(raw)] == image.read(len(raw))
    print("Trail interpolation verified with 213 words, 16 guards and no insertions")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
