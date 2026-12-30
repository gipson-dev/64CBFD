"""Verify the US blended endpoint callback from the Make compiler command."""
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

from tools.experiments import game_blended_dual_point_motion_match as match
from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1518EF54"
ENTRY = 0x1518EF54
SIZE = 65 * 4


def replay(words, linked, body):
    """Exercise current code against the original guest and native models."""
    import unittest
    from tools.tests import test_game_blended_dual_point_motion_match as suite

    class CurrentMotion(suite.BlendedDualPointMotionTests):
        @classmethod
        def setUpClass(cls):
            cls.out = Path(cls.enterClassContext(tempfile.TemporaryDirectory(dir="/tmp")))
            cls.nan_payload_cases = 0
            cls.rom = (GAME / "conker.us.bin").read_bytes()
            cls.retail = list(struct.unpack_from(">65I", cls.rom, suite.match.ROM))
            cls.raw = list(words)
            cls.fitted = list(struct.unpack(">65I", linked))
            # The original mutation templates refer to expressions now using locals.
            # Keep their negative bodies frozen and replace only the positive case.
            negative = suite.controls()
            cls.addClassCleanup(setattr, suite, "controls", suite.controls)
            cls.addClassCleanup(setattr, suite.candidate, "SELECTED", suite.candidate.SELECTED)
            suite.controls = lambda: negative
            suite.candidate.SELECTED = body

        def receipt(self, name, value):
            print(name, value)

    tests = unittest.TestSuite(CurrentMotion(name) for name in dir(CurrentMotion)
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
        target = Path(tmp) / "motion.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 2 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if refs != match.BINDINGS:
        raise ValueError("Unexpected timestep bindings")
    delta = {i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]}
    if (not delta <= {51*4, 57*4, 61*4} or len(delta) != len(rows)
            or delta != {int(row["offset"], 0) for row in rows}):
        raise ValueError("Unexpected motion guard coverage")
    for row in rows:
        offset = int(row["offset"], 0)
        # Only reversal of the two add.s input registers is permitted.
        word, = struct.unpack_from(">I", raw, offset)
        swap = ((word >> 11) ^ (word >> 16)) & 31
        if word & 0xFFE0003F != 0x46000000 or not swap or (
                word ^ (swap << 11) ^ (swap << 16)) != struct.unpack_from(">I", fitted, offset)[0]:
            raise ValueError(f"Unexpected blend addition at {offset:#x}")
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
        stream.seek(0x22E794)
        data = elf.read_bytes()
        slot = elf_slot_offset(data, 0x80089CB8 + 7 * 4, 4)
        if stream.read(4) != data[slot:slot+4] or data[slot:slot+4] != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected callback slot 7")
        start = 0x1513D034
        stream.seek(0x2D4B0 + start - 0x15000000)
        if game[start-base:start-base+64] != stream.read(64):
            raise ValueError("Callback dispatch window changed")
    natural = list(bound_blob(raw, refs, symbols))
    target = list(struct.unpack(">65I", retail))
    layouts = [0x30000] + [match.STEP-at for at in range(0, 0x160, 4)]
    proof = match.derive(natural, target, layouts)
    if (proof["fitted_words"] != target or proof["reassociation"]
            or proof["changed_words"] != len(rows) or proof["alias_layouts"] != 89):
        raise ValueError("Motion dataflow changed")
    if args.replay:
        owner = (GAME / SOURCE).read_text()
        start = owner.index("s32 func_1518EF54(BlendedDualPointMotion1518EF54 *motion) {")
        replay(natural, linked, owner[start:owner.index("\n}", start)+2] + "\n")
    print(f"{NAME} matches 65 words with {len(rows)} guards across 89 layouts")


if __name__ == "__main__":
    main()
