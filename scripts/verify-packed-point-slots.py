"""Verify the US packed-point slot builder from the Make compiler command."""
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
SOURCE = "src/game/generated_C1D70.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1509499C"
ENTRY = 0x1509499C
SIZE = 71 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == NAME}
    direct = (15, 16, 22, 25, 36, 37, 40, 47, 48, 62, 63)
    if guards.intersection(4 * i for i in direct):
        raise ValueError("The recovered slot instructions must compile directly")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "slot.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or refs:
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
    if symbols[NAME] != ENTRY or struct.pack(">71I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    print(f"{NAME} matches all 71 fitted words with {len(delta)} guards")
    if "--behavior" in sys.argv:
        behavior(raw, fitted, symbols)


def behavior(raw, fitted, symbols):
    """Replay the provider and its transform caller with the current implementations."""
    from unittest.mock import patch
    from tools.tests import test_game_point_slot_provider as tests

    case = tests.PointSlotProviderTests()
    case.root = ROOT
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.truth = list(struct.unpack_from(">71I", case.rom, 0xC1E4C))
    case.raw = list(struct.unpack(">71I", raw))
    case.normalized = list(struct.unpack(">71I", fitted))
    caller = "func_150948C0"
    case.wrapper = list(bound_blob(*payload(GAME / OBJECT, caller), symbols))
    if case.wrapper != list(struct.unpack_from(">55I", case.rom, 0xC1D70)):
        raise ValueError("The packed-point transform caller differs from retail")

    source = (GAME / SOURCE).read_text()
    def body(name):
        start, end = tests.source.build.function_span(source, name)
        return source[start:end]

    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        case.out = Path(directory)
        case.test_01_all_ranges_pointer_carries_aliases_and_all_instruction_coverage()
        case.test_02_every_access_fault_prefix_all_range_bytes()
        case.test_03_actual_recovered_transform_provider_and_retail_matrix()
        with patch.object(tests.source, "SELECTED", body(NAME)), \
                patch.object(tests.source.previous, "SELECTED", body(caller)):
            case.test_04_native32_actual_provider_and_caller_O2_O0_UBSan_effective_controls()
    print("Passed packed range, fault, connected transform and native tests")


if __name__ == "__main__":
    main()
