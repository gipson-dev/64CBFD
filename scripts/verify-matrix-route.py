"""Verify the matrix route's one commutative addition and all dispatch paths."""
import csv
import runpy
from pathlib import Path
from functools import lru_cache
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_matrix_route_branch_recovery import (
    GameMatrixRouteBranchRecoveryTests, prior, route,
)
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload

GAME = ROOT / "conker"
UNIT = "src/game_16EE20.c"
OBJ = "build/" + UNIT + ".o"


def compile_body(folder, name, body):
    # Use the owner's warning profile for the current SDK headers.
    src = folder / (name + ".c")
    obj = folder / (name + ".o")
    src.write_text('#include <ultra64.h>\n#include "functions.h"\n#include "variables.h"\n'
                   + route.DECLARATIONS + body + "\n")
    subprocess.run([*compiler()[:-2], obj.relative_to(GAME), src.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(obj, route.FUNCTION)
    from tools.experiments.game_path_heading_turn_roles import bound_blob
    return list(bound_blob(code, refs, route.SYMBOLS, elf_order=True))


@lru_cache(maxsize=1)
def compiler():
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OBJ}.compact " in line]
    return cmd


def verify(folder):
    checks = GameMatrixRouteBranchRecoveryTests()
    checks.root = ROOT
    checks.out = checks.path = folder
    source = (GAME / UNIT).read_text()
    start = source.rindex("s32 func_1514654C(struct127 *actor,")
    body = source[start:source.index("\n}", start)+2]
    checks.rom = (GAME / "conker.us.bin").read_bytes()
    checks.retail = list(struct.unpack_from(">120I", checks.rom, route.ROM))
    checks.words = compile_body(folder, "selected", body)
    assert [i for i, word in enumerate(checks.words) if word != checks.retail[i]] == [79]
    assert len(checks.words) == 120 and checks.words[0] == 0x27BDFF60
    assert checks.words[79] == 0x03233021 and checks.retail[79] == 0x00793021
    with (GAME / "retail_word_patches.us.csv").open() as table:
        row, = [r for r in csv.DictReader(table) if r["function"] == route.FUNCTION]
    assert int(row["offset"], 0) == 316 and not row["insert_after"] and row["omit"] == "false"
    assert int(row["expected"], 0) == checks.words[79]
    assert int(row["replacement"], 0) == checks.retail[79]

    cmd = compiler()
    raw = folder / "owner.o"
    subprocess.run([*cmd[:-2], raw.relative_to(GAME), UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, route.FUNCTION)
    assert (code, refs) == payload(folder / "selected.o", route.FUNCTION)
    fitted, bindings = payload(GAME / OBJ, route.FUNCTION)
    assert refs == bindings and len(refs) == 9 and 316 not in refs
    assert code[:316] + bytes.fromhex("00793021") + code[320:] == fitted
    elf = (GAME / "build/conker.us.elf").read_bytes()
    base, game = runpy.run_path(str(ROOT / "scripts/verify-assembly-inventory.py"))["read_elf"](elf)[0][".game"]
    jal = 0x0C000000 | ((0x1514654C >> 2) & 0x03FFFFFF)
    sites = [base + 4*i for i, (word,) in enumerate(struct.iter_unpack(">I", game)) if word == jal]
    assert sites == [0x150288A0, 0x150C4674, 0x150D4B4C, 0x150FF068,
                     0x150FF7DC, 0x15102E60, 0x151C534C, 0x151C6468]
    for site in sites:
        assert struct.unpack_from(">I", checks.rom, site - 0x15000000 + 0x2D4B0)[0] == jal
    at = elf_slot_offset(elf, 0x1514654C, 480)
    assert elf[at:at+480] == checks.rom[route.ROM:route.ROM+480]

    checks.old_words = compile_body(folder, "old", route.SELECTED)
    checks.connected = {}
    for entry, offset, length in ((prior.LOOKUP, 0x5EE0C, 28), (prior.RESOLVE, 0x5E520, 85),
            (prior.CONVERT, 0x21D368, 46), (prior.POINT, 0xD4E10, 40), (prior.LIST, 0x173354, 117),
            (prior.matrix_list.TRANSLATE, 0x16F7C4, 49)):
        checks.connected.update(zip(range(entry, entry + length * 4, 4),
                                    struct.unpack_from(f">{length}I", checks.rom, offset)))
    checks.receipt = lambda name, value: print(name, value, flush=True)
    checks.test_selected_all_routes_public_traces_homes_and_attachment_reread()
    checks.test_selected_original_helpers_and_actual_private_arguments()
    checks.test_selected_closes_old_private_matrix_counterexamples()
    checks.test_selected_additional_private_source_destination_and_resolver_overlaps()
    checks.test_selected_lazy_gates_faults_and_guest_wrapping_indices()
    checks.qualify_native_candidate(body)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as directory:
        verify(Path(directory))
