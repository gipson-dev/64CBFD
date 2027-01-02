"""Check the direct channel transition against the US slot and replay current C."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests import test_game_actor_channel_transition_match as suite

GAME = ROOT / "conker"
SOURCE = "src/game/generated_AB760.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_1507E7E4"


def verify(folder):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and line.endswith(" -o " + OBJ + ".compact " + SOURCE)]
    raw = folder / "transition.o"
    subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(code) == 292 and len(refs) == 5
    assert (code, refs) == (fitted, bindings)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x1507E7E4
    start = elf_slot_offset(elf, symbols[NAME], 292)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0xABC94)
        retail = rom.read(292)
    assert elf[start:start + 292] == retail

    test = suite.GameActorChannelTransitionMatchTests()
    test.out = folder
    test.original = list(struct.unpack(">73I", retail))
    test.raw = list(bound_blob(code, refs, symbols))
    test.fitted = list(bound_blob(fitted, bindings, symbols))
    assert test.original == test.raw == test.fitted
    source = (GAME / SOURCE).read_text()
    pos = source.index("void " + NAME + "(u8 *actor")
    body = source[pos:source.index("\n}", pos) + 2] + "\n"
    with patch.object(suite.screen, "SELECTED", body):
        test.test_07_native32_actual_C_arbitration_and_callbacks()
        test.test_02_priority_duration_count_and_ordered_callbacks()
        test.test_03_live_rereads_private_aliases_and_fired_fault_prefixes()
    # Replay the 28-word reset caller through the actual linked callback.
    entry = 0x1507EABC
    start = elf_slot_offset(elf, entry, 112)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(entry - 0x15000000 + 0x2D4B0)
        assert elf[start:start + 112] == rom.read(112)
    caller = list(struct.unpack_from(">28I", elf, start))
    connected = {symbols[NAME] + i * 4: word for i, word in enumerate(test.raw)}
    cases = itertools.product((0, 8, 255), (False, True), (0, 9, 256, 0xFFFFFFFF),
                              (0, 1, 7), (False, True))
    for channel, same, count, descriptor, present in cases:
        memory = suite.reset.fixture(255, 10, channel, same=same, descriptor=descriptor)
        model = suite.reset.ResetOracle(caller, memory, entry=entry, connected=connected,
                                        count=count, list_present=present).run()
        expected = suite.reset.reference(memory, entry=entry, connected_helper=True,
                                         count=count, list_present=present)
        assert (model.memory, model.events, model.calls) == expected
    print("144 reset caller cases passed")
    for report in sorted(folder.glob("*.json")):
        print(report.stem, report.read_text())


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
