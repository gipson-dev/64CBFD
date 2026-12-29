"""Check the US companion packet schedule, first helper state and sampled output."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_owner_companion_setup_matching as match
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_owner_companion_setup_recovery as recovery


def prefix(words):
    state = match.PrefixState()
    call = match.FIRST_CALL // 4
    assert words[call] >> 26 == 3
    for word in words[:call] + [words[call + 1]]:
        state.execute(word)
    return state


def verify(raw, fitted, ledger, source, tmp):
    code, refs = payload(raw, match.FUNCTION)
    target, bindings = payload(fitted, match.FUNCTION)
    assert len(code) == len(target) == 704 and refs == bindings and len(refs) == 22
    before, after = (list(struct.unpack(">176I", body)) for body in (code, target))
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == match.FUNCTION]
    assert len(rows) == 15
    assert [(int(r["offset"], 0), int(r["expected"], 0), int(r["replacement"], 0))
            for r in rows] == [(4*i, a, b) for i, (a, b) in enumerate(zip(before, after)) if a != b]
    # Retail keeps the actor in s1 and delays the argument home store.
    # Every other change moves an existing instruction with its operands intact.
    assert before[4:6] == [0xAFA400D8, 0x8FB100D8]
    assert after[2] == 0x00808825 and after[70] == 0xAFB100D8
    order = [0, 2, 5, 1, 3, 8, 6, 10, 9, 74, 11, 7, *range(12, 70), 4, *range(70, 74)]
    assert sorted(order) == list(range(75))
    assert all(after[i] == before[j] for i, j in enumerate(order) if i not in (2, 70))
    assert before[75:] == after[75:]
    left, right = prefix(before), prefix(after)
    assert (left.home_reads, right.home_reads) == (1, 0)
    assert (left.r, left.f, left.memory, left.public_reads) == (
        right.r, right.f, right.memory, right.public_reads)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[match.FUNCTION] == match.ENTRY
    at = elf_slot_offset(elf, match.ENTRY, 704)
    retail = (GAME / "conker.us.bin").read_bytes()[match.ROM:match.ROM + 704]
    assert elf[at:at+704] == retail
    truth = list(struct.unpack(">176I", retail))
    assert list(bound_blob(target, bindings, symbols)) == truth
    candidate = list(bound_blob(code, refs, symbols))
    test = recovery.GameOwnerCompanionSetupRecoveryTests()
    coverage = set()
    flags = (False, True)
    for seed, alias, mask, enabled, phase, reuse in itertools.product(
            range(3), flags, range(8), flags, (0, 8), flags):
        memory, endpoint = recovery.fixture(seed, alias)
        results = (recovery.ACTOR, endpoint, endpoint) if reuse else recovery.RESULTS
        a, b = [test.compare(words, memory, endpoint, mask, enabled, phase, results)
                for words in (truth, candidate)]
        assert a.memory == b.memory
        coverage.update(b.visits)
    assert len(coverage) == 176
    text = source.read_text()
    start = text.index("void " + match.FUNCTION + "(u8 *volatile actor)")
    test.path = test.out = tmp
    with patch.object(recovery.screen, "SELECTED", text[start:text.index("\n}", start)+2]):
        test.test_03_native32_actual_body_and_layout()
    print("384 paired guest and 16384 native companion cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    src = "src/game/generated_1DF510.c"
    obj = "build/" + src + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if line.endswith(" -o " + obj + ".compact " + src)]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "companion.o"
        subprocess.run(cmd[:-2] + [raw, src], cwd=GAME, check=True)
        verify(raw, GAME / obj, GAME / "retail_word_patches.us.csv", GAME / src, tmp)
