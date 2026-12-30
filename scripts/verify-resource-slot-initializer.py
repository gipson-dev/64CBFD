"""Check the resource slot initializer against its linked and retail US slots."""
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
NAME = "func_1500AC14"
OWNER = "build/src/game_36680.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "slots.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 368 and len(refs) == len(bindings) == 11
    assert sorted(refs.values()) == sorted(bindings.values())
    # Advance the 16-byte slot before the four-byte dimensions offset.
    assert unpack_from(">II", raw, 76 * 4) == (0x26100010, 0x26940004)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 368, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 55 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1500AC14
    at = elf_slot_offset(elf, symbols[NAME], 368)
    retail = (GAME / "conker.us.bin").read_bytes()[0x380C4:0x38234]
    assert struct.pack(">92I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+368] == retail
    caller = elf_slot_offset(elf, 0x1500E574, 8)
    assert unpack_from(">II", elf, caller) == (0x0D402B05, 0)
    from tools.tests import game_resource_slot_initializer_1500ac14_guest as guest
    words = list(bound_blob(raw, refs, symbols))
    truth = list(struct.unpack(">92I", retail))
    for pattern in (0, 1, 3, 5):
        for mutation in range(8):
            case = guest.cases.Case(17, pattern, mutation, False, 0)
            baseline = guest.run(truth, case)
            candidate = guest.run(words, case)
            assert candidate.memory == baseline.memory and candidate.trace == baseline.trace
            assert candidate.events == baseline.events and candidate.trapped == baseline.trapped
    print("92 words verified, 55 guards, startup call and 32 ordered access comparisons")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
