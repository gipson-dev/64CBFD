"""Compare the selected joint effect with the US image and helper traces."""
import csv
from collections import Counter
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_joint_effect as joint

ENTRY = joint.ENTRY
FUNCTION = 'func_150EBEC0'
SOURCE = "src/game/generated_119370.c"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(fitted, FUNCTION)
    assert len(code) == len(target) == 1300 and len(refs) == len(bindings) == 45
    before, after = (struct.unpack(">325I", data) for data in (code, target))
    changes = [i for i in range(325) if before[i] != after[i] or refs.get(i*4) != bindings.get(i*4)]
    assert len(changes) == 112
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == FUNCTION]
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in changes]
    for row, i in zip(rows, changes):
        for field, words, reloc in (("expected", before, refs), ("replacement", after, bindings)):
            assert int(row[field], 0) == words[i]
            spec = ";".join(":".join(pair) for pair in reloc.get(i*4, [])) or "-"
            assert row[field + "_relocations"] == spec

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[FUNCTION] == ENTRY
    slot = elf_slot_offset(elf, ENTRY, 1300)
    assert elf[slot:slot+1300] == rom[0x119370:0x119884]
    assert Counter(pair for pairs in refs.values() for pair in pairs) == Counter(
        pair for pairs in bindings.values() for pair in pairs)
    # The joint and input tables are addressed in a different order.
    assert {p for p in refs.keys() | bindings.keys() if refs.get(p) != bindings.get(p)} == {
        188, 200, 204, 208, 212, 216, 220, 224}
    assert all(i not in changes for i in (77, 78, 99, 102, 138, 147, 273, 276))
    # The adjusted direction arithmetic and stores now match before patching.
    assert before[125:130] == after[125:130]
    assert all(i not in changes for i in range(125, 130))
    truth = struct.unpack_from(">325I", rom, 0x119370)
    candidate = tuple(bound_blob(code, refs, symbols))
    assert tuple(bound_blob(target, bindings, symbols)) == truth
    seen, records = joint.replay(truth, rom)
    assert len(records) == 67 and len(seen) == 324
    assert joint.replay(candidate, rom) == (seen, records)
    print("67 paired joint effect cases matched across 324 instruction positions")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if line.endswith(" -o " + obj + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "joint.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / obj, GAME / "retail_word_patches.us.csv")
