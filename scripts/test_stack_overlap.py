"""Byte overlap checks for the guard candidate screen."""
import unittest

from screen_stack_overlap import access, overlaps


class StackOverlap(unittest.TestCase):
    def test_signed_and_nonstack(self):
        self.assertEqual(access(0x8FA2FFFC), (-4, 4))
        self.assertIsNone(access(0x8C820008))
        self.assertIsNone(access(0x27BDFF78))

    def test_rectangle_reuse(self):
        words = [0xAFB80000, 0xAFAE0008, 0x87A3000A, 0x8FB90008]
        self.assertEqual(overlaps(words, {4: (0, 8), 8: (2, 10), 12: (0, 8)}),
                         ([0], []))

    def test_partial_and_adjacent(self):
        # Byte 7 touches a raw doubleword. Byte 8 is adjacent.
        words = [0xF7A00010, 0xA3A20007, 0xA3A20008, 0x87A30016]
        self.assertEqual(overlaps(words, {0: (0, 16)}), ([4], [12]))

    def test_stale_operand(self):
        with self.assertRaises(ValueError):
            overlaps([0x8FA20004], {0: (0, 8)})


if __name__ == "__main__":
    unittest.main()
