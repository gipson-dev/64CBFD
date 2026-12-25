#!/usr/bin/env python3
"""Check projectile motion and view-aligned quads against both Game images."""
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
    "build/src/game/generated_1EF500.c.o": [("func_151C4510", 76, 0)],
    "build/src/game_169510.c.o": [("func_1513EAD8", 732, 7)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b = 0x100000, 0x110000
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

    for elapsed in (0, 0.5, 3, -1):
        cpu.mem_write(a, bytes([165])*512)
        put(a+0x34, "3f", -10, 3, 8)
        put(a+0x114, "3f", 2, -4, 0.5)
        expected = cpu.mem_read(a, 512)
        struct.pack_into(">3f", expected, 0x34, -10+2*elapsed, 3-4*elapsed, 8+0.5*elapsed)
        run(0x151C4510, a, a+0x110, int.from_bytes(struct.pack(">f", elapsed), "big"))
        assert cpu.mem_read(a, 512) == expected

    acquire, copy = 0x151D5D60, 0x10022EC0
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        if pc == acquire:
            assert args[:3] == (a+256, 1, 64)
            sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
            put(args[3] & 0x1FFFFF, "I", cursor)
            put(get(sp+16, "I")[0] & 0x1FFFFF, "B", fresh)
        else:
            assert args[:3] == (b+(len(calls)-2)*64, a+192, 64)
            uc.mem_write(args[0], bytes(uc.mem_read(args[1], 64)))
            uc.reg_write(reg.UC_MIPS_REG_V0, args[0])
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (acquire, copy):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    put(a+0x2C, "5f", 8, 20, 1.75, -3.5, 12.25)
    put(a+0x50, "f", 0.25)
    put(a+0x104, "I", b)
    put(0xDD1D8+4, "f", 0.5)
    put(0xDD1E8+4, "f", -0.75)
    template = bytes(range(64))
    cpu.mem_write(a+192, template)
    points = [(-4, -8, 8), (7, -8, 16), (7, 11, 16), (-4, 11, 8)]
    for rotated in (0, 1):
        for cursor, fresh in [(0, 1), (b, 0), (b+64, 1)]:
            calls.clear()
            expected = bytearray([165])*128
            cpu.mem_write(b, bytes(expected))
            if cursor:
                if fresh:
                    expected[:] = template*2
                for i in range(4):
                    struct.pack_into(">4h", expected, cursor-b+16*i, *points[(i+rotated)%4], 0)
            assert run(0x1513EAD8, a, rotated, 1) == cursor
            assert calls == ([acquire, copy, copy] if cursor and fresh else [acquire])
            assert cpu.mem_read(b, 128) == expected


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
    print("202 raw words, 7 relocations, 10 guest cases per image")
