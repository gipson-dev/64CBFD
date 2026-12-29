"""Check the sequence record maximum scan against its linked and retail US slots."""
import csv
from struct import unpack_from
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
NAME = "func_1501CE54"
OWNER = "build/src/game/generated_49D30.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "maximum.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 420 and len(refs) == len(bindings) == 18
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 420, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 35 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1501CE54
    at = elf_slot_offset(elf, symbols[NAME], 420)
    retail = (GAME / "conker.us.bin").read_bytes()[0x4A304:0x4A4A8]
    assert struct.pack(">105I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+420] == retail
    caller = elf_slot_offset(elf, 0x1501D9C4, 16)
    assert unpack_from(">4I", elf, caller) == (0x0D407395, 0x02A02025, 0x0D408AE9, 0x02A02025)

    from tools.tests.test_game_record_maximum_match import RecordMaximumMatchTests
    case = RecordMaximumMatchTests()
    case.out = tmp
    case.raw = list(bound_blob(raw, refs, symbols))
    case.truth = list(struct.unpack(">105I", retail))
    case.normalized = list(bound_blob(fitted, bindings, symbols))
    case.test_02_original_raw_C_normalized_all_words_and_signed_priority()
    case.test_03_guest_alias_gating_and_all_access_fault_prefixes()
    print("105 words verified, 35 guards, caller delay slots and both priority passes checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
