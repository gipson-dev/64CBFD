#!/usr/bin/env python3
"""Check five Game matches against both Game images."""
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_124920.c.o": [("func_150F9950", 196, 5)],
    "build/src/game_1944C0.c.o": [("func_1516968C", 80, 1)],
    "build/src/game/generated_11C2B0.c.o": [("func_150F1684", 88, 1)],
    "build/src/game/generated_215960.c.o": [("func_151E86E4", 700, 4)],
    "build/src/game/generated_F5800.c.o": [("func_150C8350", 420, 6)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b, c = 0x100000, 0x110000, 0x120000
    stack, stop = 0x80180000, 0x15001000

    def put(addr, fmt, *args):
        cpu.mem_write(addr, struct.pack(">" + fmt, *args))

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def run(pc, *args):
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.emu_start(pc, stop, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    calls = []
    remove = 0x1516972C
    sequence = [0x150FF288, 0x150FF6E0, 0x151D3F14, 0x151D4408, 0x150FF474]

    def callback(uc, pc, size, _):
        calls.append(pc)
        args = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = uc.reg_read(reg.UC_MIPS_REG_SP)
        if pc == remove or pc == sequence[0]:
            assert args[0] == a
            if pc != remove:
                uc.reg_write(reg.UC_MIPS_REG_V0, descriptor)
        elif pc == sequence[1]:
            assert get((sp & 0x1FFFFF)+16, "3I") == (sp+48, a, b)
            uc.reg_write(reg.UC_MIPS_REG_V0, ready)
        elif pc == sequence[2]:
            assert args[:3] == [sp+84, 7, 123]
        elif pc == sequence[3]:
            assert args == [sp+72, sp+60, c+192, a]
            assert get((sp & 0x1FFFFF)+16, "f2I") == (1, 7, 123)
        else:
            assert args == [sp+84, sp+96, 7, 123]
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in sequence+[remove]:
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(a+0x1D4, "I", c)
    put(b+2, "B", 3)
    for descriptor, ready, count in [(0, 0, 1), (b, 0, 2), (b, 1, 5)]:
        calls.clear()
        run(0x150F9950, a, 7, 123)
        assert calls == sequence[:count]

    put(a+12, "B", 7)
    put(a+24, "IB", 345, 9)
    for opcode, key in [(14, 7), (15, 7), (16, 7), (15, 8)]:
        calls.clear()
        put(b, "B", key)
        run(0x1516968C, a, b, opcode)
        assert calls == ([remove] if opcode in (15, 16) and key == 7 else [])
    for opcode, identity, key in [(66, 345, 9), (67, 345, 0), (67, 0, 9), (67, 0, 0)]:
        calls.clear()
        put(b, "IB", identity, key)
        run(0x150F1684, a, b, opcode)
        assert calls == ([remove] if opcode == 67 and (identity == 345 or key == 9) else [])

    for sx, sy in [(1, 1), (2, .5)]:
        put(0x8FE1C, "2f", sx, sy)
        put(0x180010, "6i", 40, 3, 8, 16, 256, 128)
        assert run(0x151E86E4, a, 4, 8, 20) == a+24
        assert get(a, "6I") == (
            0xE4000000 | int(20*sx)<<12 | int(40*sy), 3<<24 | int(4*sx)<<12 | int(8*sy),
            0xE1000000, 8<<16 | 16, 0xF1000000, int(256/sx)<<16 | int(128/sy)), get(a, "6I")

    put(0xBE4E0, "I", c)
    put(0xBE9A0, "B", 1)
    put(0xBE9E4, "i", 1)
    for i in range(10):
        put(c+10*i, "BBbbhhh", i, 0, -1 if i == 1 else 1, 0,
            1270 if i == 0 else 3, 35 if i == 9 else 60 if i == 8 else 0, 20 if i != 1 else 10)
    run(0x150C8350)
    assert get(c+2, "bxhh") == (-1, 1274, 16)
    assert get(c+12, "bxhh") == (1, 7, 10)
    assert get(c+82, "bxhh") == (1, 47, 44)
    assert get(c+92, "bxhh") == (1, 23, 20)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("371 raw words, 17 relocations, 14 guest cases per image")
