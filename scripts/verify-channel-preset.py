"""Check the channel preset initializer against its linked and retail US slots."""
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
NAME = "func_1500AD84"
OWNER = "build/src/game_36680.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "preset.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 388 and len(refs) == len(bindings) == 32
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 388, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 36 and offsets == [int(row["offset"], 0) for row in rows]
    # Preset test and option-bit update now come straight from IDO.
    assert raw[4:12] == fitted[4:12] and raw[224:252] == fitted[224:252]
    # The first coefficient at word 45 now uses t0 instead of t9.
    assert raw[180:184] == bytes.fromhex("a4480000")
    assert fitted[180:184] == bytes.fromhex("a4590000")
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1500AD84
    at = elf_slot_offset(elf, symbols[NAME], 388)
    retail = (GAME / "conker.us.bin").read_bytes()[0x38234:0x383B8]
    assert struct.pack(">97I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+388] == retail
    caller = elf_slot_offset(elf, 0x1500BF40, 20)
    assert unpack_from(">5I", elf, caller) == (
        0x02002025, 0x96250000, 0x0D402B61, 0x96260002, 0x26100001)
    from tools.tests import game_channel_preset_initializer_1500ad84_oracle as guest
    words = list(bound_blob(raw, refs, symbols))
    truth = list(struct.unpack(">97I", retail))
    visited = set()
    cases = guest.cases()
    assert len(cases) == 3240
    for case in cases:
        baseline = guest.Oracle(truth, case)
        candidate = guest.Oracle(words, case)
        baseline.run()
        candidate.run()
        assert candidate.memory == baseline.memory and candidate.trace == baseline.trace
        assert guest.public(candidate.memory) == guest.public(guest.reference(case, candidate.initial))
        visited.update(candidate.visits)
    assert set(range(symbols[NAME], symbols[NAME] + 388, 4)) <= visited
    print("97 words verified, 36 guards, channel loop call and 3240 ordered access comparisons")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
