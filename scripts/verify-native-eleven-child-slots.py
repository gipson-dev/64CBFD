"""Exercise the installed eleven-slot cleanup with the SDK32 callback fixture."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests.test_game_child_slot_cleanup import GameChildSlotCleanupTests


class InstalledCleanup(GameChildSlotCleanupTests):
    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        cls.flags[cls.flags.index("-O2")] = opt
        cls.flags.extend(["-fsanitize=undefined", "-fsanitize-undefined-trap-on-error",
                          "-mstackrealign"])

    def test_every_mask(self):
        self.run_case("""
u32 mask;
s32 i, n;
for (mask = 0; mask < 2048; mask++) {
    initialize(mask);
    func_151B1918(record.bytes);
    n = 0;
    for (i = 0; i < 11; i++) {
        if (mask & (1U << i)) CHECK(seen[n++] == &owners[i]);
    }
    CHECK(calls == n && !error && matches());
}
""")


if __name__ == "__main__":
    for opt in ("-O0", "-O2", "-O3"):
        suite = unittest.defaultTestLoader.loadTestsFromTestCase(InstalledCleanup)
        result = unittest.TextTestRunner().run(suite)
        if not result.wasSuccessful() or result.skipped or not result.testsRun:
            raise SystemExit(1)
        print(opt, result.testsRun, "tests including all 2048 masks")
