"""Synthetic MIPS examples for the caller-saved FPR inventory."""
from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).with_name("audit-assembly-fprs.py")))
decode = audit["operands"]
trace = audit["audit"]["trace"]
RET = 0x03E00008


class FloatingInputs(unittest.TestCase):
    def test_paired_and_independent_transfers(self):
        self.assertEqual(decode(0xF7A00000), ({0, 1}, set()))
        self.assertEqual(decode(0xF7A00000, 1), ({0}, set()))
        self.assertIsNone(decode(0xF7A10008))
        self.assertEqual(decode(0xF7A10008, 1), ({1}, set()))
        self.assertIsNone(decode(0x44A80800))
        self.assertEqual(decode(0x44A80800, 1), (set(), {1}))

    def test_compare_has_no_fpr_destination(self):
        self.assertIsNone(decode(0x46203832))
        self.assertEqual(decode(0x46203832, 1), ({7, 0}, set()))

    def test_conversion_widths(self):
        self.assertEqual(decode(0x46006221), ({12}, {8, 9}))  # cvt.d.s
        self.assertEqual(decode(0x4620620D), ({12, 13}, {8}))  # trunc.w.d
        self.assertEqual(decode(0x46026000), ({12, 2}, {0}))  # add.s

    def test_write_then_return_delay(self):
        words = [0xC7AC0000, RET, 0xF7AC0000]
        self.assertEqual(trace(0, words, audit["VOLATILE"], decode), ({(8, 13)}, set()))

    def test_call_consumes_delay_then_kills_temporaries(self):
        words = [0x0C000008, 0x44139800, RET, 0x44080000]
        self.assertEqual(trace(0, words, audit["VOLATILE"], decode), ({(4, 19)}, set()))

    def test_unsupported_pair_stops_path(self):
        words = [0x44A80800, RET, 0x44080000]
        self.assertEqual(trace(0, words, audit["VOLATILE"], decode), (set(), {0}))


if __name__ == "__main__":
    unittest.main()
