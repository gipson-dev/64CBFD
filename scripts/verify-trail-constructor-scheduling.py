"""Check the current trail constructor, its packet ABI and remaining schedule."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_trail_effect_constructor_guard_match as tests
from tools.tests import test_game_trail_effect_constructor_recovery as recovery

C = ROOT / "conker"
SOURCE = "src/game_2062D0.c"
NAME = "func_151DA6F8"


def verify(folder):
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if line.startswith("../ido/") and target + ".compact " in line]
    raw = folder / "constructor.o"
    command[command.index(target + ".compact")] = raw.relative_to(C).as_posix()
    subprocess.run(command, cwd=C, check=True)
    before, refs = payload(raw, NAME)
    after, fitted_refs = payload(C / target, NAME)
    assert refs == fitted_refs and len(refs) == 10
    with (C / "retail_word_patches.us.csv").open() as file:
        guards = [r for r in csv.DictReader(file) if r["function"] == NAME]
    changed = [*range(82, 105), 106, *range(130, 135)]
    assert [int(r["offset"], 0) for r in guards] == [i * 4 for i in changed]
    rebuilt = bytearray(before)
    for i, row in zip(changed, guards):
        assert i * 4 not in refs
        assert struct.unpack_from(">I", before, i * 4)[0] == int(row["expected"], 0)
        struct.pack_into(">I", rebuilt, i * 4, int(row["replacement"], 0))
    assert bytes(rebuilt) == after

    elf = (C / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert all(symbols[n] == addr for n, addr in tests.candidate.SYMBOLS.items())
    pos = elf_slot_offset(elf, symbols[NAME], len(after))
    rom = (C / "conker.us.bin").read_bytes()
    original = struct.unpack_from(">144I", rom, tests.candidate.ROM)
    assert original == struct.unpack_from(">144I", elf, pos)
    assert original == tuple(bound_blob(after, refs, symbols, elf_order=True))
    natural = list(bound_blob(before, refs, symbols, elf_order=True))
    assert [i for i, w in enumerate(original) if natural[i] != w] == changed

    owner = (C / SOURCE).read_text()
    start = owner.index("u8 *" + NAME + "(void *position")
    body = owner[start:owner.index("\n}", start) + 2]
    assert tests.candidate.SELECTED_TYPES.strip() in owner
    # Reuse the original semantic tests with the newly compiled function and
    # live C definition. Keep historical baseline reports and controls intact.
    case = tests.GameTrailEffectConstructorGuardMatchTests()
    case.natural, case.retail = natural, list(original)
    case.test_03_guest_semantics_aliases_mutations_and_all_words()
    print("1,040 guest cases across all 144 words", flush=True)
    callee = recovery.GameTrailEffectConstructorRecoveryTests()
    callee.root, callee.out = ROOT, folder
    callee.words, callee.retail = natural, list(original)
    callee.test_04_complete_retail_callee_and_memcpy_connection()
    print((folder / "callee.json").read_text(), flush=True)
    with patch.object(tests.candidate, "SELECTED", body), patch.object(
            tests.match, "BUILD", folder.relative_to(ROOT)):
        case.test_04_compiled_semantic_controls_are_effective()
        case.test_05_native_32bit_o0_o2_o3()
    print("12 rejected controls and 4,096 native cases per profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=C / "build", prefix="trail-") as folder:
        verify(Path(folder))
