"""Verify the US owner timer event callback from the Make compiler command."""
import csv
import hashlib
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

from tools.experiments import game_owner_event_dispatch_match as match
from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_15191980"
ENTRY = 0x15191980
SIZE = 65 * 4


def replay(words, linked, body):
    """Compare the current compiler output and retail slot with the event model."""
    from itertools import product
    from unittest.mock import patch
    from tools.tests import test_game_owner_event_dispatch_match as suite

    rom = (GAME / "conker.us.bin").read_bytes()
    retail = struct.unpack_from(">65I", rom, match.ROM)
    fitted = struct.unpack(">65I", linked)
    coverage = set()
    count = 0
    for command, mode, phase in product(range(256), range(4), (0, 8)):
        case = suite.Case(command, mode, (command*257 + mode) & 0xFFFF,
                          (command*19 + mode*7) & 0xFF, phase,
                          (command*0x12345 + mode) & 0xFFFFFF, command ^ (mode << 4) ^ phase)
        initial = suite.fixture(case)
        expected, calls = suite.reference(initial, case)
        for stream in (words, fitted, retail):
            model = suite.OwnerEventDispatchOracle(list(stream), initial, case).run()
            if suite.public(model.memory) != suite.public(expected) or model.calls != calls:
                raise ValueError(f"Event behavior changed for {case}")
            if stream is retail:
                coverage.update(model.visits)
        count += 1
    missing = set(range(ENTRY, ENTRY + SIZE, 4)) - coverage
    if missing != {ENTRY + 0x6C, ENTRY + 0xC0}:
        raise ValueError(f"Unexpected retail coverage gaps {missing}")

    # The native release stub takes the fixture's concrete record pointer.
    native = "typedef OwnerEventRecord15191980 struct102;\n" + body
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp, patch.object(match, "BUILD", tmp):
        for opt in ("-O0", "-O2", "-O3"):
            suite.run_native("positive" + opt, native, opt, 0)
        controls = suite.controls()
        # Check both forwarded addresses on the current body as well as the frozen controls.
        for label, original, mutation in (
            ("current-owner-address", "(s32)ownerSlot,", "(s32)(ownerSlot + 1),"),
            ("current-id-address", "(ownerSlot + 1)", "ownerSlot"),
        ):
            if native.count(original) != 1 or label in controls:
                raise ValueError(f"Review owner timer control {label}")
            controls[label] = native.replace(original, mutation)
        for label, negative in controls.items():
            suite.run_native("control-" + label, negative, "-O2", 1)
        faults = suite.GameOwnerEventDispatchMatchTests("test_04_registry_abi_and_active_root_fault_boundaries")
        faults.output = Path(tmp)
        faults.retail = list(retail)
        faults.test_04_registry_abi_and_active_root_fault_boundaries()
    print(f"{count} guest cases per stream, three native profiles and {len(controls)} negative controls passed")


def main():
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--replay", action="store_true", help="Run guest, native and negative controls")
    args = parser.parse_args()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "event.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 3 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if refs != match.RETAIL_BINDINGS:
        raise ValueError("Unexpected release or forward bindings")
    if hashlib.sha256(raw).hexdigest() != "2f9de982b16c2d258f8a546e35f4c9400ccd1de532533cfcf3206b690b9f6ae1":
        raise ValueError("Requalify the changed compiler schedule")
    delta = {i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]}
    if (len(delta) != 22 or len(delta) != len(rows)
            or delta != {int(row["offset"], 0) for row in rows}):
        raise ValueError("Unexpected owner event guard coverage")
    for row in rows:
        offset = int(row["offset"], 0)
        if (row["filename"] != "generated_1BA1D0" or row["omit"] != "false"
                or row["insert_after"] or row["insert_after_relocations"]
                or row["expected_relocations"] != "-" or row["replacement_relocations"] != "-"
                or struct.unpack_from(">I", raw, offset)[0] != int(row["expected"], 0)
                or struct.unpack_from(">I", fitted, offset)[0] != int(row["replacement"], 0)):
            raise ValueError(f"Unexpected guard at {offset:#x}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">65I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        match.registry_evidence(ROOT)
        stream.seek(0x230604)
        data = elf.read_bytes()
        slot = elf_slot_offset(data, 0x8008BB44, 4)
        if stream.read(4) != data[slot:slot+4] or data[slot:slot+4] != struct.pack(">I", ENTRY):
            raise ValueError("Owner timer callback registration changed")
    if args.replay:
        owner = (GAME / SOURCE).read_text()
        start = owner.index("void func_15191980(OwnerEventRecord15191980 *record,")
        replay(bound_blob(raw, refs, symbols), linked, owner[start:owner.index("\n}", start)+2] + "\n")
    print(f"{NAME} matches 65 words with {len(rows)} guards and three direct call relocations")


if __name__ == "__main__":
    main()
