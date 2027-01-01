"""Check the route neighbor selector against its linked and retail US slots."""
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
from tools.experiments import game_route_neighbor_preference as route

GAME = ROOT / "conker"
NAME = "func_1508907C"
OWNER = "build/src/game/generated_B3020.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "route.o"
    unit = tmp / "route.c"
    line, = [line for line in plan.splitlines() if line.endswith(" > " + cmd[-1])]
    unit.write_bytes(subprocess.check_output(shlex.split(line.split(" > ")[0]), cwd=GAME))
    subprocess.run([*cmd[:-2], obj, unit], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 364
    assert refs == bindings == {
        site: [(kind, symbol)]
        for hi, lo, symbol in [(56, 60, "D_80087290"), (68, 92, "D_800D2350")]
        for site, kind in [(hi, "R_MIPS_HI16"), (lo, "R_MIPS_LO16")]
    }
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 364, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 37 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1508907C
    at = elf_slot_offset(elf, symbols[NAME], 364)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0xB652C:0xB6698]
    truth = list(struct.unpack(">91I", retail))
    assert elf[at:at+364] == retail and route.relocate(fitted, bindings, symbols) == truth
    paths = route.symbolic_paths(route.relocate(raw, refs, symbols))
    assert len(paths) == 4688 and paths == route.symbolic_paths(truth)
    jal = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF))
    for site in (0x1508947C, 0x150895B8, 0x15089810, 0x15089828, 0x15089840, 0x15089908, 0x15089970):
        caller = elf_slot_offset(elf, site, 8)
        start = site - symbols[NAME] + 0xB652C
        assert elf[caller:caller+8] == rom[start:start+8] and elf[caller:caller+4] == jal
    print("91 words verified, 37 guards, 4688 symbolic paths, seven calls and delay slots")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
