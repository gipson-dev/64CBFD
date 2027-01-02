#!/usr/bin/env python3
"""Small MIPS programs exercise the assembly stack audit without a ROM."""
from pathlib import Path
import runpy
import unittest

trace = runpy.run_path(str(Path(__file__).with_name("audit-assembly-stack.py")))["trace"]
RETURN = 0x03E00008
SAVE = 0xAFBF0000
LOAD = 0x8FA20000


class StackPaths(unittest.TestCase):
    def test_frame_and_return_delay(self):
        result = trace(0, [0x27BDFFE0, SAVE + 28, LOAD + 48, RETURN, 0x27BD0020])
        self.assertEqual(result["read"], {(8, 16)})
        self.assertFalse(result["write"])
        self.assertEqual(result["return"], {0})

    def test_unconditional_transfer_executes_delay(self):
        result = trace(0, [0x10000002, SAVE, LOAD, RETURN, 0])
        self.assertEqual(result["write"], {(4, 0)})
        self.assertFalse(result["read"])

    def test_never_taken_likely_annuls_delay(self):
        result = trace(0, [0x54000001, SAVE, RETURN, 0])
        self.assertFalse(result["write"])
        self.assertEqual(result["return"], {0})

    def test_likely_only_changes_taken_stack(self):
        result = trace(0, [0x50800001, 0x27BDFFF0, LOAD + 16, RETURN, 0])
        self.assertEqual(result["read"], {(8, 0), (8, 16)})
        self.assertEqual(result["return"], {-16, 0})

    def test_dynamic_stack_and_preframe_save(self):
        result = trace(0, [0xAFBFFFFC, 0x8FBD0074, LOAD, RETURN, 0])
        self.assertEqual(result["below_sp"], {(0, -4)})
        self.assertEqual(result["dynamic"], {4})
        self.assertEqual(result["read"], {(4, 116)})
        self.assertFalse(result["return"])

    def test_call_continues_after_delay(self):
        result = trace(0, [0x0C000040, SAVE + 4, LOAD + 8, RETURN, 0])
        self.assertEqual(result["write"], {(4, 4)})
        self.assertEqual(result["read"], {(8, 8)})

    def test_unbounded_stack_loop_reports_limit(self):
        result = trace(0, [0x1000FFFF, 0x27BDFFF0])
        self.assertEqual(result["limit"], {0})

    def test_missing_delay_is_explicit(self):
        self.assertEqual(trace(0x100, [RETURN])["outside_delay"], {0x100})


if __name__ == "__main__":
    unittest.main()
