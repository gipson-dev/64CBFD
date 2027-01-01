"""Check the EEPROM save writer against its linked and retail US slots."""
import csv
import itertools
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
NAME = "func_15006BEC"
OWNER = "build/src/game_33990.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "writer.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1168 and len(refs) == len(bindings) == 56
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1168, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 122 and offsets == [int(row["offset"], 0) for row in rows]
    # The payload address now follows the five header stores and cursor advance.
    assert 0x198 not in offsets and 0x180 not in refs
    assert refs[0x198] == [("R_MIPS_HI16", "D_800D2E4C")]
    # The address low half now precedes the copy index initialization.
    assert raw[0x19C:0x1A4] == fitted[0x19C:0x1A4] == bytes.fromhex("24420000 0000A825")
    assert refs[0x19C] == bindings[0x19C] == [("R_MIPS_LO16", "D_800D2E4C")]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15006BEC
    at = elf_slot_offset(elf, symbols[NAME], 1168)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x3409C:0x3452C]
    assert struct.pack(">292I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1168] == retail
    caller = elf_slot_offset(elf, 0x1501C690, 8)
    assert elf[caller:caller+8] == rom[0x49B40:0x49B48]
    assert struct.unpack_from(">I", elf, caller)[0] == 0x0D401AFB

    from tools.tests.test_game_save_writer_match import engine
    patterns = [((-1, -1),) * 3, ((0, 1), (3, 2), (0x7fffffff, 3)),
                ((3, 0), (4, 3), (-1, -1)), ((1, 0), (2, 1), (3, 2))]
    for code in (struct.pack(">292I", *bound_blob(raw, refs, symbols)), retail):
        run = engine(code)
        for case in itertools.product(range(3), range(2), range(2), patterns, range(4)):
            run(case)
    print("292 words, 122 guards, 192 simulations per raw and linked writer")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
