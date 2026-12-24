#!/usr/bin/env python3
"""Exercise signed arithmetic behind private returns and script dispatch."""
from pathlib import Path
import runpy
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE, UC_HOOK_INTR
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
ENTRY = 0x150ADAF0
RETURN = 0x15001000
SITES = {0x150ADE24, 0x150ADE30, 0x150ADE6C, 0x150ADF88, 0x150ADFD4, 0x150AE040,
         0x150AE050, 0x150AE078, 0x150AE080, 0x150AE208, 0x150AE24C}
MIN, MAX = -(1 << 31), (1 << 31) - 1


def exercise(code, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    seen = set()
    trace = []
    faults = []

    def step(uc, pc, size, user):
        trace.append(pc)
        if pc == RETURN:
            uc.emu_stop()

    def interrupt(uc, number, user):
        faults.append((trace[-1], number))
        uc.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, step)
    cpu.hook_add(UC_HOOK_INTR, interrupt)

    clean = cpu.context_save()

    def run(words, left, right, fault=None):
        # A fault in a delay slot can leave a pending branch in the CPU.
        cpu.context_restore(clean)
        trace.clear()
        faults.clear()
        # Selector zero executes the local call at +0x20. The callee at
        # +0x40 reserves eight bytes and returns with opcode 28.
        cpu.mem_write(0x100000, bytes(256))
        cpu.mem_write(0x10000A, struct.pack(">H", 0xC0))
        cpu.mem_write(0x100020, struct.pack(">2H", 0x6019, 0x40))
        script = [0x601B, 8, *words, 28]
        cpu.mem_write(0x100040, struct.pack(f">{len(script)}H", *script))
        cpu.mem_write(0x1000C0, struct.pack(">iii", 1234, left, right))
        cpu.mem_write(0xBE9A0, bytes([3]))
        cpu.mem_write(0xD3848, bytes(4))
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80100000)
        cpu.reg_write(reg.UC_MIPS_REG_A1, 0)
        cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
        cpu.emu_start(ENTRY, 0, count=2000)
        assert trace[0] == ENTRY and 0x150ADE1C in trace
        seen.update(SITES.intersection(trace))
        if fault is None:
            assert not faults and trace[-1] == RETURN, (faults, trace[-5:])
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
        else:
            # Unicorn's MIPS backend reports EXCP_OVERFLOW as 21.
            assert faults == [(fault, 21)], (faults, hex(trace[-1]))
        return struct.unpack(">i", cpu.mem_read(0x1000C0, 4))[0]

    # All three operands use offsets into the record's second data area.
    for op, left, right, expected, pc in (
            (1, MAX - 1, 1, MAX, None), (1, MIN, -1, 1234, 0x150ADE24),
            (2, MIN + 1, 1, MIN, None), (2, MAX, -1, 1234, 0x150ADE30),
            (6, -MAX, 0, MAX, None), (6, MIN, 0, 1234, 0x150ADE6C)):
        words = [0x2400 | op, 0, 4] if op == 6 else [0x2480 | op, 0, 4, 8]
        assert run(words, left, right, pc) == expected

    for index, value, expected, fault in (
            (9, -6, -3, None), (10, 6, 3, None),
            (9, MAX, 0, 0x150AE208), (10, MIN, 0, 0x150AE24C)):
        # Push an argument, then invoke a built-in by index.
        run([0x6058, (value >> 16) & 65535, value & 65535, 0xC019, index], 0, 0, fault)
        assert struct.unpack(">i", cpu.mem_read(0xD3848, 4))[0] == expected
    assert seen == SITES, SITES - seen

    # A positive amplitude takes six jumps to the quarter-wave reader.
    # Each call stores its own continuation in v0 instead of linking via ra.
    returns = {0x150A7718, 0x150A7730, 0x150A7748, 0x150A775C}
    visited = set()
    for angle in range(256):
        trace.clear()
        faults.clear()
        cpu.context_restore(clean)
        cpu.mem_write(0x180010, struct.pack(">3I", 0x80100200, 0x80100300, 0x80100400))
        cpu.mem_write(0x100110, bytes([0, 0, 1]))
        cpu.mem_write(0x100200, bytes([angle]))
        cpu.mem_write(0x100300, struct.pack(">f", 1.0))
        cpu.mem_write(0x100500, bytes([angle]))
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80100000)
        cpu.reg_write(reg.UC_MIPS_REG_A1, 1)
        cpu.reg_write(reg.UC_MIPS_REG_A2, 0x80100100)
        cpu.reg_write(reg.UC_MIPS_REG_A3, 0x80100500)
        cpu.emu_start(0x150A751C, 0, count=500)
        assert not faults and trace[-1] == RETURN
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
        assert cpu.mem_read(0x100110, 2) == bytes([0, 1])
        visited.update(trace)
        assert [trace[i+2] for i, pc in enumerate(trace) if pc in returns] == [
            0x150A75BC, 0x150A75F0, 0x150A760C, 0x150A7624, 0x150A763C, 0x150A7654]
    assert returns <= visited
    assert {0x150A75DC, 0x150A7610, 0x150A7640} <= visited


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("11 signed interpreter sites covered, 5 overflows, 256 angle cases per image")
