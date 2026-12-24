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
    def slots(self, *blocks):
        sections = {name: (0, b"") for name in (".init", ".debugger")}
        rows = []
        data = bytearray()
        for i, block in enumerate(blocks):
            rows.append(dict(symbol=str(i), address=hex(0x15000000 + len(data)),
                             section="game", classification="sample", bytes=len(block) * 4))
            data.extend(struct.pack(f">{len(block)}I", *block))
        sections[".game"] = 0x15000000, data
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

    def test_branch_types(self):
        self.assertEqual(decode(0x1000, 0x4503FFFE), ("branch", 0xFFC, True))
        self.assertEqual(decode(0x1000, 0x04110003), ("link", 0x1010, True))
        self.assertEqual(decode(0x1000, 0x0320F809), ("jalr", None, True))
        self.assertIsNone(decode(0x1000, 0x42000008))
        first, second = self.slots([0x54000002], [0, 0x03E00008, 0])
        self.assertEqual(first[4], {(0x15000000, "resume", 0x15000008)})


if __name__ == "__main__":
    unittest.main()
