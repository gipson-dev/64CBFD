"""Regression checks for the attachment RNG compiler screen."""
import runpy
import struct
import unittest
from pathlib import Path

screen = runpy.run_path(str(Path(__file__).with_name("screen-attachment-samples.py")))
score = screen["score"]


class AttachmentSamples(unittest.TestCase):
    def setUp(self):
        self.code = bytearray(776)
        for index, word in zip(screen["SAMPLES"], [0xE7A00088, 0xE7A0008C, 0xC7A80088, 0xC7B0008C]):
            struct.pack_into(">I", self.code, index * 4, word)
        self.target = bytes(self.code), {48: [("R_MIPS_26", "helper")]}

    def result(self):
        return score((self.code, self.target[1]), self.target)

    def test_control(self):
        self.assertEqual(self.result(), "direct")
        for index in (113, 138):
            self.code[4 * index + 3] = 0xB0
        self.assertEqual(self.result(), "2 differences at sample offsets 0xb0,0x8c,0xb0,0x8c")

    def test_wrong_register(self):
        self.code[4 * 138 + 1] ^= 2
        self.assertEqual(self.result(), "other changes")

    def test_wrong_frame(self):
        self.code[3] ^= 8
        self.assertEqual(self.result(), "other changes")

    def test_changed_reference_or_size(self):
        refs = {48: [("R_MIPS_26", "other")]}
        self.assertEqual(score((self.code, refs), self.target), "layout or relocation")
        self.code.extend(bytes(4))
        self.assertEqual(self.result(), "layout or relocation")


if __name__ == "__main__":
    unittest.main()
