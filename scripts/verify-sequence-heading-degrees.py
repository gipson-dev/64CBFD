#!/usr/bin/env python3
"""Check sequence heading in degrees against both Game images."""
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
    "build/src/game/generated_49D30.c.o": [("func_1501FE68", 384, 13)],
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

    sample, window, angle = 0x1501F72C, 0x1501FFE8, 0x150484A0
    sp = stack-136
    calls = []
    # Save the two floating arguments and return -0.5 radians.
    put(c, "5I", 0xE4EC0000, 0xE4EE0004, 0x44820000, 0x03E00008, 0)

    def bits(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        ret = uc.reg_read(reg.UC_MIPS_REG_RA)
        if pc == sample:
            time = 8*max(0, min(100, percent))*get(0x969D8, "f")[0]
            assert args == (index, bits(time), sp+0x6C, group)
            assert get(0x180000-136+16, "I") == (sp+0x60,)
            put(0x180000-136+0x60, "i", 1)
            put(0x180000-136+0x6C, "6f", 9, 1, -2, 4, 8, 5)
        elif pc == window:
            assert args == (sp+0x30, b+512, 1, count)
            put(0x180000-136+0x30, "12f", 0, 0, 0, 9, 1, -2, 4, 8, 5, 0, 0, 0)
        else:
            uc.reg_write(reg.UC_MIPS_REG_A3, c+64)
            uc.reg_write(reg.UC_MIPS_REG_V0, bits(-.5))
            ret = c
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, ret)

    for pc in (sample, window, angle):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    assert get(0x969DC, "f") == (57.2957763671875,)
    for group, index in ((0, 0), (2, 3)):
        put(0xC35C8+group*4, "I", a)
        put(0xC3A50+group*4, "I", b)
        put(0xC3868+group*120+index*4, "I", b+512)
        put(b+index*64, "f", 8)
        for count, flag in ((0, 0), (1, 1), (2, 0), (4, 3)):
            put(a+index*2, "H", count)
            put(b+512+14, "H", flag)
            for percent in (-25, 0, 37.5, 100, 125):
                calls.clear()
                put(a+64, "3f", 12, 34, 56)
                put(c+64, "ff", 0, 0)
                run(0x1501FE68, index, bits(percent), a+68, group)
                if count < 2:
                    assert not calls and get(a+64, "3f") == (12, 34, 56)
                else:
                    assert calls == ([sample, window, angle] if flag else [sample, angle])
                    assert get(c+64, "ff") == ((-5, 7) if flag else (5, -7))
                    assert get(a+64, "3f") == (12, -28.64788818359375, 56)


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
    print("96 raw words, 13 relocations, 40 guest cases per image")
