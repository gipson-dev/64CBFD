"""Verify the US fixed-point cursor updater from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game_16EE20.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1514401C"
ENTRY = 0x1514401C
SIZE = 98 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == NAME}
    direct = (8, 11, 18, 19, 22, 23, 26, 28, 31, 33, 36, 39, 41, 42, 43, 44,
              48, 50, 53, 63, 66, 79, 83)
    if guards.intersection(4 * i for i in direct):
        raise ValueError("The recovered cursor instructions must compile directly")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "cursor.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(refs) != 4:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if delta != guards:
        raise ValueError(f"Guard offsets disagree with the compiler at {sorted(delta ^ guards)}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">98I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    print(f"{NAME} matches all 98 fitted words with {len(delta)} guards")
    if "--behavior" in sys.argv:
        behavior(list(bound_blob(raw, refs, symbols)))


def behavior(words):
    """Run the original test oracles with the current function and compiler output."""
    from tools.tests import test_game_cursor_updater_match as tests
    from unittest.mock import patch

    source = (GAME / SOURCE).read_text()
    start = source.index("s32 " + NAME + "(u8 index, s32 *velocity, s32 *position, u8 flags) {")
    body = source[start:source.index("\n}", start) + 2]
    case = tests.GameCursorUpdaterMatchTests()
    case.root = ROOT
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.retail = list(struct.unpack_from(">98I", case.rom, tests.screen.ROM))
    case.words = words
    with tempfile.TemporaryDirectory() as directory, patch.object(tests.screen, "SELECTED", body):
        case.output = case.path = Path(directory)
        case.test_native_32_bit_all_modes_aliases_and_unsigned_overflow()
        case.test_original_caller_setup_call_delay_and_status_mask()
        case.test_modular_extremes_global_and_caller_stack_aliases()
        case.test_zero_count_natural_overflow_trap_and_unreachable_zero_divisor()
        case.test_lazy_single_byte_table_reads_and_unmapped_required_inputs()
        case.test_guest_every_mode_byte_limits_indices_aliases_trace_and_memory()
    print("Passed native, caller, arithmetic, alias, trap, table access and mode checks")


if __name__ == "__main__":
    main()
