"""Checks for the guard reference search. No game files required."""
from pathlib import Path
import runpy
import unittest

screen = runpy.run_path(str(Path(__file__).with_name("find-guard-references.py")))
matches = screen["matches"]
shape = screen["shape"]
A = ("first", "A")
B = ("second", "B")
C = ("third", "C")
WORDS = tuple(range(12))


class References(unittest.TestCase):
    def test_ignore_address_but_keep_register_and_branch(self):
        self.assertEqual(shape(0x8C820008), shape(0x8C820124))
        self.assertEqual(shape(0x0C123456), shape(0x0C123457))
        self.assertNotEqual(shape(0x8C820008), shape(0x8C830008))
        self.assertNotEqual(shape(0x0C123456), shape(0x08123456))
        self.assertNotEqual(shape(0x10800005), shape(0x10800006))
        self.assertNotEqual(shape(0x24840010), shape(0x24840014))

    def test_interior_alignment_and_guard_coverage(self):
        slots = {A: WORDS, B: (100,) + WORDS[3:10]}
        self.assertEqual(list(matches(slots, {A: {1, 5, 9}}, set())),
                         [(1, 3, 2, 7, "A", "first", 3, "B", "second", 1)])

    def test_no_guarded_reference_or_resized_target(self):
        slots = {A: WORDS, B: WORDS}
        self.assertFalse(list(matches(slots, {A: {0}, B: {1}}, set())))
        self.assertFalse(list(matches(slots, {A: {0}}, {A})))

    def test_coverage_before_length(self):
        slots = {A: WORDS, B: WORDS[:7], C: WORDS[4:]}
        self.assertEqual(list(matches(slots, {A: {0, 1, 10}}, set()))[0][7], "B")

    def test_require_five_words_in_one_slot(self):
        slots = {A: WORDS, B: WORDS[:4], C: WORDS[4:]}
        self.assertFalse(list(matches(slots, {A: {3}}, set())))

    def test_invalid_offset(self):
        with self.assertRaises(ValueError):
            list(matches({A: WORDS}, {A: {12}}, set()))


opcode = runpy.run_path(str(Path(__file__).with_name("rank-opcode-references.py")))


class OpcodeReferences(unittest.TestCase):
    def test_registers_and_operands(self):
        op = opcode["operation"]
        self.assertEqual(op(0x8C820008), op(0x8C83000C))
        self.assertNotEqual(op(0x46000002), op(0x46000003))
        self.assertNotEqual(op(0), op(0x00024080))

    def test_repeated_windows_and_resized_target(self):
        slots = {A: (0x8C820000,) * 7, B: (0x8C830000,) * 6, C: (0x8C840000,) * 7}
        rows = list(opcode["rank"](slots, {A: {0}, C: {1}}))
        self.assertEqual(len(rows), 2)
        for row in rows:
            self.assertEqual((row[0], row[5], row[8]), (92.31, "B", 6))

    def test_no_shared_window(self):
        self.assertFalse(list(opcode["rank"]({A: (0,) * 6, B: (0x8C820000,) * 6}, {A: {1}})))


if __name__ == "__main__":
    unittest.main()
