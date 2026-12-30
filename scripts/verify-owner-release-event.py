"""Verify the US owner release event callback from the Make compiler command."""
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

from tools.experiments import game_owner_event_release_first_match as match
from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_15191A84"
ENTRY = 0x15191A84
SIZE = 66 * 4


def replay(words, linked, body):
    """Exercise current code against the original guest and native models."""
    import unittest
    from tools.tests import test_game_owner_event_release_first_match as suite

    class CurrentEvent(suite.GameOwnerEventReleaseFirstMatchTests):
        @classmethod
        def setUpClass(cls):
            cls.out = Path(cls.enterClassContext(tempfile.TemporaryDirectory(dir="/tmp")))
            cls.rom = (GAME / "conker.us.bin").read_bytes()
            cls.retail = list(struct.unpack_from(">66I", cls.rom, suite.match.ROM))
            cls.raw = list(words)
            cls.fitted = list(struct.unpack(">66I", linked))
            # The original mutation templates refer to the old comparison order.
            # Retain those controls and test the current forwarding and timer expressions too.
            negative = suite.controls()
            cls.addClassCleanup(setattr, suite, "controls", suite.controls)
            cls.addClassCleanup(setattr, suite.candidate, "SELECTED", suite.candidate.SELECTED)
            # The fixture's release stub takes the concrete record pointer.
            suite.candidate.SELECTED = "typedef OwnerEventRecord15191A84 struct102;\n" + body
            for label, original, mutation in (
                ("wrong-id-slot", "ownerSlot + 1", "ownerSlot + 0"),
                ("current-timer", "record->timer = 100", "record->timer = 99"),
                ("clear-enable", "flags | 1", "flags & ~1"),
            ):
                if body.count(original) != 1 or label in negative:
                    raise ValueError(f"Review owner release control {label}")
                negative[label] = suite.candidate.SELECTED.replace(original, mutation)
            suite.controls = lambda: negative

        def receipt(self, name, value):
            print(name, value)

    tests = unittest.TestSuite(CurrentEvent(name) for name in dir(CurrentEvent)
                              if name.startswith(("test_02_", "test_03_", "test_04_", "test_05_", "test_06_")))
    if tests.countTestCases() != 5 or not unittest.TextTestRunner(verbosity=2).run(tests).wasSuccessful():
        raise SystemExit(1)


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
    if refs != match.BINDINGS:
        raise ValueError("Unexpected release or forward bindings")
    if hashlib.sha256(raw).hexdigest() != "90d2b6adce19ab786a7b5f7384269da68a1a4ef943d22ccee3fa24bfb86de77e":
        raise ValueError("Requalify the changed compiler schedule")
    delta = {i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]}
    if (len(delta) != 29 or len(delta) != len(rows)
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
    if symbols[NAME] != ENTRY or struct.pack(">66I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        match.registry_evidence(ROOT)
        stream.seek(0x22F398)
        data = elf.read_bytes()
        slot = elf_slot_offset(data, 0x8008A8D8, 74 * 4)
        table = data[slot:slot + 74 * 4]
        if stream.read(74 * 4) != table or struct.unpack_from(">I", table, 8 * 4)[0] != ENTRY:
            raise ValueError("Owner callback table or slot 8 changed")
        start = 0x15149434
        stream.seek(0x2D4B0 + start - 0x15000000)
        if game[start-base:start-base+92] != stream.read(92):
            raise ValueError("Owner event dispatcher changed")
    if args.replay:
        owner = (GAME / SOURCE).read_text()
        start = owner.index("void func_15191A84(OwnerEventRecord15191A84 *record,")
        replay(bound_blob(raw, refs, symbols), linked, owner[start:owner.index("\n}", start)+2] + "\n")
    print(f"{NAME} matches 66 words with {len(rows)} guards, dispatcher and 74 slots verified")


if __name__ == "__main__":
    main()
