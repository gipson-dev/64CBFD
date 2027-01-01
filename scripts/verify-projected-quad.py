"""Check the projected quad against its linked and retail US slots."""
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
NAME = "func_151725FC"
OWNER = "build/src/game/generated_19F150.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "quad.o"
    subprocess.run([*cmd[:-2], obj, "src/game/generated_19F150.c"], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1316
    assert len(refs) == len(bindings) == 17
    # Both streams select the fallback divisor before solving the second axis.
    assert raw[196:208] == fitted[196:208]
    assert refs[204] == bindings[204] == [("R_MIPS_HI16", "D_800A7144")]
    assert refs[208] == bindings[208] == [("R_MIPS_LO16", "D_800A7144")]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1316, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 60 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151725FC
    at = elf_slot_offset(elf, symbols[NAME], 1316)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x19FAAC:0x19FFD0]
    assert elf[at:at+1316] == retail
    assert list(bound_blob(fitted, bindings, symbols, elf_order=True)) == list(struct.unpack(">329I", retail))
    jal = struct.pack(">I", 0x0C000000 | (symbols[NAME] >> 2))
    for site in (0x15171F04 + 0x94, 0x15172B20 + 0x110):
        caller = elf_slot_offset(elf, site, 8)
        start = site - symbols[NAME] + 0x19FAAC
        assert elf[caller:caller+8] == rom[start:start+8] and elf[caller:caller+4] == jal
    print("329 words, 60 guards, 17 relocations and both callers verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
