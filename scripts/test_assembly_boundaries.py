#!/usr/bin/env python3
"""Regression tests for the assembly inventory's MIPS boundary report."""
from pathlib import Path
import runpy
import struct
import unittest

inventory = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))
trace = inventory["assembly_boundaries"]
decode = inventory["transfers"]


class Boundaries(unittest.TestCase):
    def slots(self, *blocks, interiors=False):
        sections = {name: (0, b"") for name in (".init", ".debugger")}
        rows = []
        data = bytearray()
        for i, block in enumerate(blocks):
            rows.append(dict(symbol=str(i), address=hex(0x15000000 + len(data)),
                             section="game", classification="sample", bytes=len(block) * 4))
            data.extend(struct.pack(f">{len(block)}I", *block))
        sections[".game"] = 0x15000000, data
        if interiors:
            return list(inventory["interior_paths"](rows, {r["symbol"]: {"language": "asm"} for r in rows}, sections))
        return trace(rows, {r["symbol"]: {"language": "asm"} for r in rows}, sections)

    def test_call_continues_after_delay_slot(self):
        first, second = self.slots([0x0D400004, 0, 0x03E00008, 0], [0x02800008, 0])
        self.assertEqual(first[-1], {0x15000008})
        self.assertFalse(first[4])
        self.assertEqual(second[3], {(0x15000000, "jal", 0x15000010)})
        self.assertEqual(second[5], {(0x15000010, "jr-r20")})

    def test_shared_delay_and_trap(self):
        first, second = self.slots([0x03E00008], [0, 0xC, 0, 0])
        self.assertEqual(first[4], {(0x15000000, "delay", 0x15000004)})
        self.assertEqual(second[3], first[4])
        self.assertEqual(second[5], {(0x15000008, "syscall")})
        self.assertFalse(second[4])

    def test_fallthrough_and_jump_into_interior(self):
        a, b, c = self.slots([0], [0x09400004, 0], [0, 0x03E00008, 0])
        self.assertEqual(a[4], {(0x15000000, "fallthrough", 0x15000004)})
        self.assertEqual(b[3], a[4])
        self.assertEqual(b[4], {(0x15000004, "jump", 0x15000010)})
        self.assertEqual(c[3], b[4])

    def test_conditional_loop_and_unconditional_branch(self):
        first, second = self.slots([0x1500FFFF, 0, 0x10000002, 0, 0xC], [0x42000018])
        self.assertEqual(first[4], {(0x15000008, "branch", 0x15000014)})
        self.assertFalse(first[5])
        self.assertEqual(second[5], {(0x15000014, "eret")})
        self.assertFalse(second[4])

    def test_two_calls_one_interior_return(self):
        paths = self.slots([0x0D400006, 0, 0x0D400006, 0],
                           [0x03E00008, 0, 0x03E00008, 0], interiors=True)
        self.assertEqual(paths, [("1", 0x15000018, {(0x15000000, "jal"), (0x15000008, "jal")},
                                  set(), set(), {0x15000018})])

    def test_interior_backward_branch_rejoins_entry(self):
        paths = self.slots([0x09400004, 0], [0x03E00008, 0, 0x1000FFFD, 0], interiors=True)
        self.assertEqual(paths, [("1", 0x15000010, {(0x15000000, "jump")}, set(), set(), set())])

    def test_interior_register_exit_and_fallthrough(self):
        paths = self.slots([0x09400004, 0], [0x03E00008, 0, 0x15000002, 0, 0x01000008, 0],
                           [0x03E00008, 0], interiors=True)
        self.assertEqual(paths, [("1", 0x15000010, {(0x15000000, "jump")},
                                  {(0x1500001C, "fallthrough", 0x15000020)},
                                  {(0x15000018, "jr-r8")}, set())])

    def test_continuation_is_not_direct_interior_reference(self):
        self.assertEqual(self.slots([0x54000002], [0, 0x03E00008, 0], interiors=True), [])

    def test_branch_types(self):
        self.assertEqual(decode(0x1000, 0x4503FFFE), ("branch", 0xFFC, True))
        self.assertEqual(decode(0x1000, 0x04100003), ("never", None, True))
        self.assertEqual(decode(0x1000, 0x04120003), ("never", None, True))
        self.assertEqual(decode(0x1000, 0x04110003), ("link", 0x1010, True))
        self.assertEqual(decode(0x1000, 0x0320F809), ("jalr", None, True))
        self.assertIsNone(decode(0x1000, 0x42000008))
        first, second = self.slots([0x54000002], [0, 0x03E00008, 0])
        self.assertEqual(first[4], {(0x15000000, "resume", 0x15000008)})


class EntryInputs(unittest.TestCase):
    def inputs(self, *words):
        audit = runpy.run_path(str(Path(__file__).with_name("audit-assembly-entries.py")))
        return audit["entry_inputs"](enumerate(words))

    def test_read_before_write(self):
        # addu t0,t0,a0 uses incoming t0 unless a preceding instruction defines it.
        self.assertEqual(self.inputs(0x01044021), "r8")
        self.assertEqual(self.inputs(0x24080003, 0x01044021), "")
        self.assertEqual(self.inputs(0xAC890000), "r9")

    def test_prefix_stops_before_transfer(self):
        self.assertEqual(self.inputs(0x0C000400, 0x01044021), "")
        self.assertEqual(self.inputs(0x03E00008, 0x01044021), "")

    def test_float_sources(self):
        # add.s f0,f2,f4 and loads into f2 and f4.
        self.assertEqual(self.inputs(0x46041000), "f2,f4")
        self.assertEqual(self.inputs(0xC4820000, 0xC4840004, 0x46041000), "")
        self.assertEqual(self.inputs(0x44841000, 0x46041000), "f4")


if __name__ == "__main__":
    unittest.main()
