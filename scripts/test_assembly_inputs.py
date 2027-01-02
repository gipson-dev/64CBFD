"""Exercise incoming temporary analysis without requiring game data."""
from pathlib import Path
import runpy
import struct
import unittest

audit = runpy.run_path(str(Path(__file__).with_name("audit-assembly-inputs.py")))
trace = audit["trace"]
RET = 0x03E00008
READ = 0x8D220000  # lw v0,0(t1)
WRITE = 0x24090001


class Inputs(unittest.TestCase):
    def test_delay_before_call(self):
        self.assertEqual(trace(0, [0x0C000008, READ, RET, READ]), ({(4, 9)}, set()))

    def test_return_delay(self):
        self.assertEqual(trace(0, [RET, READ]), ({(4, 9)}, set()))

    def test_join_with_one_definition(self):
        self.assertEqual(trace(0, [0x10800002, 0, WRITE, RET, READ])[0], {(16, 9)})

    def test_likely_annuls_write(self):
        self.assertEqual(trace(0, [0x50800002, WRITE, READ, RET, READ])[0], {(8, 9), (16, 9)})
        self.assertFalse(trace(0, [0x10800002, WRITE, READ, RET, READ])[0])

    def test_never_likely_annuls_read(self):
        self.assertFalse(trace(0, [0x54000001, READ, RET, 0])[0])

    def test_conditional_link_fallthrough(self):
        self.assertEqual(trace(0, [0x04910004, 0, RET, READ])[0], {(12, 9)})
        self.assertFalse(trace(0, [0x04110004, 0, RET, READ])[0])

    def test_loop(self):
        self.assertEqual(trace(0, [READ, 0x1480FFFE, WRITE, RET, READ])[0], {(0, 9)})

    def test_merge_load_and_store_conditional(self):
        self.assertEqual(trace(0, [0x88890000, RET, READ])[0], {(0, 9)})
        self.assertEqual(trace(0, [0xE0890000, RET, READ])[0], {(0, 9)})

    def test_hi_lo(self):
        self.assertEqual(trace(0, [0x1010, 0x1812])[0], {(0, 32), (4, 33)})
        self.assertFalse(trace(0, [0x00850019, 0x1010, 0x1812])[0])

    def test_unknown_stops(self):
        self.assertEqual(trace(0, [0x70000000, READ]), (set(), {0}))

    def test_decoder_delay_mutation(self):
        data = bytearray(0x2000)
        for pc, args in [(0x540, (0x24070000, 0x240F0000, 0xA38, 0xA3C)),
                         (0x794, (0x3C0F8003, 0x25EFC16F, 0xA38, 0xA3C)),
                         (0x7D8, (0x3C0F8003, 0x25EFC18E, 0xA3A, 0xA40)),
                         (0x114C, (0x3C0F8003, 0x25EFC16F, 0x9C8, 0x9CC)),
                         (0x1194, (0x3C0F8003, 0x25EFC18E, 0x9D0, 0x9D4))]:
            a, b, x, y = args
            struct.pack_into(">5I", data, pc-12, a, b, 0x27B80000+x, 0x0C001A5B, 0x27B90000+y)
        audit["decoder_calls"](0x10006000, data)
        data[0x547] ^= 1
        with self.assertRaisesRegex(ValueError, "arguments"):
            audit["decoder_calls"](0x10006000, data)


if __name__ == "__main__":
    unittest.main()
