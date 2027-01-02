"""Verify the direct weighted endpoint callback against retail and replay its models."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_dual_point_weighted_motion_match as suite
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections

GAME = ROOT / "conker"
SOURCE = "src/game/generated_176A00.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_1514A594"


def verify():
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert not any(row["function"] == NAME for row in csv.DictReader(ledger))
    source = (GAME / SOURCE).read_text()
    start = source.index("s32 func_1514A594(u8 *owner) {")
    body = source[start:source.index("\n}", start) + 2] + "\n"
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    elf = GAME / "build/conker.us.elf"
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf.read_bytes()) if n}
    assert symbols[NAME] == suite.match.ENTRY and symbols["D_800BE9A4"] == suite.g.STEP
    base, game = sections(elf)[".game"]
    offset = symbols[NAME] - base
    image = (GAME / "conker.us.bin").read_bytes()
    truth = image[0x177A44:0x177B50]
    assert game[offset:offset + 268] == truth
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp, tempfile.TemporaryDirectory(dir=GAME / "build") as work:
        compact = Path(tmp) / "motion.o"
        subprocess.run([*cmd[:-2], compact, cmd[-1]], cwd=GAME, check=True)
        fitted = GAME / OBJECT
        raw, bindings = suite.match.function_blob(compact)
        assert len(raw) == 268 and bindings == suite.match.BINDINGS
        assert (raw, bindings) == suite.match.function_blob(fitted)
        words = list(suite.match.bound_blob(raw, bindings, symbols))
        assert struct.pack(">67I", *words) == truth

        class CurrentMotion(suite.WeightedDualPointMotionTests):
            @classmethod
            def setUpClass(cls):
                cls.out = Path(work)
                cls.prepared = dict(qualified_compact=compact, qualified_owner=fitted)
                cls.rom = image
                cls.retail = list(struct.unpack(">67I", truth))
                cls.raw = words
                cls.words = words
                context = type("Assembly", (), dict(root=ROOT, out=cls.out))
                cls.original = suite.view_setup.ViewListSetupTests.original.__func__(
                    context, "weighted-original", (ROOT / suite.match.ASM).read_text(), NAME)
                assert list(suite.match.bound_blob(*suite.match.function_blob(cls.original), symbols)) == words

            def receipt(self, name, **values):
                print(name, values)

        controls = suite.g.controls()
        tests = unittest.TestSuite(CurrentMotion(n) for n in dir(CurrentMotion)
                                   if n.startswith(("test_02_", "test_03_", "test_05_", "test_07_")))
        assert tests.countTestCases() == 4
        with patch.object(suite.g, "controls", return_value=controls), patch.object(suite.candidate, "SELECTED", body):
            if not unittest.TextTestRunner(verbosity=2).run(tests).wasSuccessful():
                raise SystemExit(1)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    verify()
