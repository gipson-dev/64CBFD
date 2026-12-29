"""Check the two command-text schedules, their relocations and the US slot."""
from collections import Counter
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
import unittest

from verify_ido_slots import GAME
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_command_text import CommandTextTests, ENTRY, replay

OWNER = "build/src/game/generated_AD9B0.c.o"
NAME = "func_15080828"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.paired.compact " in line]
    assert "-Wo,-nordstore" in cmd and f"--function-object {NAME}={OWNER}.paired.compact" in plan
    obj = tmp / "command.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 960 and len(refs) == len(bindings) == 85

    def words(code, relocations):
        return [(code[i:i+4], tuple(relocations.get(i, []))) for i in range(0, len(code), 4)]

    before, after = words(raw, refs), words(fitted, bindings)
    changes = [i for i in range(240) if before[i] != after[i]]
    assert len(changes) == 25
    assert set(changes) <= set(range(143, 148)) | set(range(209, 232))
    for start, end in [(143, 148), (209, 232)]:
        assert Counter(before[start:end]) == Counter(after[start:end])
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in changes]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    pos = elf_slot_offset(elf, ENTRY, 960)
    truth = (GAME / "conker.us.bin").read_bytes()[0xADCD8:0xAE098]
    assert struct.pack(">240I", *bound_blob(fitted, bindings, symbols)) == elf[pos:pos+960] == truth
    seen, count = replay(bound_blob(raw, refs, symbols))
    assert count == 218 and seen == set(range(ENTRY, ENTRY+960, 4))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
    unittest.main()
