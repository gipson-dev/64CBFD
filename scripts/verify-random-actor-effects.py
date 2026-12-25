#!/usr/bin/env python3
"""Check two random effect matches against both Game images."""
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
    "build/src/game/generated_176A00.c.o": [("func_1514BC08", 504, 20)],
    "build/src/game/generated_1D43B0.c.o": [("func_151A7610", 432, 14)],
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

    def bits(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def callback(uc, pc, size, _):
        calls.append(pc)
        if pc == sample:
            uc.reg_write(reg.UC_MIPS_REG_F0, bits(next(samples)))
        elif pc == draw:
            uc.reg_write(reg.UC_MIPS_REG_V0, next(integers))
        else:
            for i, expected in enumerate([(1, 2, 3), (0, 0, 0), (-486, 972, -1458)]):
                assert get(uc.reg_read(reg.UC_MIPS_REG_A0+i) & 0x1FFFFF, "3f") == expected
            assert uc.reg_read(reg.UC_MIPS_REG_A3) == bits(1)
            assert get(0x180000-152+16, "2f9i") == (
                -500, 1550, 16, 102, 15, 20, 0, -1, 86, 39, 0)
            assert get(0x180000-152+60, "2I") == (11, 12)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    sample, draw, emit = 0x150ADA68, 0x150ADA20, 0x151A26EC
    for pc in (sample, draw, emit):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0xBE9A4, "2f", 1, 2)
    put(0xA5888, "3f", .5, .5, .5)
    for timer, coin in [(1, 0), (0, 0), (0, 1)]:
        calls.clear()
        samples, integers = iter([.5]*6), iter([coin])
        b = a + 0x110
        put(a+44, "2f", 0, 0)
        put(b, "14f", 2, 4, 8, 12, 10, 12, 16, timer, timer, 6, 10, 16, timer, 0)
        assert run(0x1514BC08, a, b) == 1
        assert get(a+44, "2f") == ((5, 6) if timer else (3, 5 if coin else 6))
        assert get(a+36, "i") == (8 if timer else 5,)
        assert get(b+52, "f") == (8 if timer else 5.5,)
        assert calls == ([] if timer else [sample]*3 + [draw] + [sample]*3)

    calls.clear()
    samples, integers = iter([.5, .25, .75]), iter([22, 103])
    put(0xA8DC8, "3f", 1, 400, 1)
    put(a+64, "f", 2)
    put(a+12, "B", 11)
    put(a+1, "B", 12)
    put(0x180010, "2fI", -2, 3, a)
    cpu.reg_write(reg.UC_MIPS_REG_F12, bits(1))
    cpu.reg_write(reg.UC_MIPS_REG_F14, bits(2))
    run(0x151A7610, 0, 0, bits(3), bits(1))
    assert calls == [sample]*3 + [draw, draw, emit]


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
    print("234 raw words, 34 relocations, 4 guest cases per image")
