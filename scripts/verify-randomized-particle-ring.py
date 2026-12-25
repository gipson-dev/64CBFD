#!/usr/bin/env python3
"""Check randomized particle rings against both Game images."""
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
    "build/src/game/generated_19E040.c.o": [("func_151718F0", 772, 8)],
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
        cpu.emu_start(pc, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    sine, cosine, random, emit = 0x15048A40, 0x150489B0, 0x150ADA20, 0x1516D4E8
    calls = []
    # Supply the two leading floating arguments and modeled helper returns.
    put(a, "2I", 0x44846000, 0x44857000)
    put(c, "3I", 0x44820000, 0x03E00008, 0)

    def bits(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        ret = uc.reg_read(reg.UC_MIPS_REG_RA)
        i, stage = divmod(len(calls), 6)
        assert pc == (sine, cosine, random, random, random, emit)[stage]
        sn = -.5 if i & 1 else .5
        cs = .25 if i & 2 else -.25
        if pc in (sine, cosine):
            assert args[0] == ((i*(65535//count)) >> 8) & 255
            uc.reg_write(reg.UC_MIPS_REG_V0, bits(sn if pc == sine else cs))
            ret = c
        elif pc == random:
            value = (0xABCDF123, 0xABCD0008+i, 0x8000000F+i)[stage-2]
            uc.reg_write(reg.UC_MIPS_REG_V0, value)
        else:
            x, z = int(200*sn), int(200*cs)
            extent = int(40+(8+i)*.5)
            expected = (int(2+8*sn), -4, int(-3+8*cs), 13, 0, *rgb, 0, 0, 0, 0, 2,
                        (x >> 8) & 255, x & 255, (z >> 8) & 255, z & 255, 0, 0, 5, 0, 0, 0,
                        extent, extent, ((15+i) & 15)+10, 100, 0, 0, 201, 0x12345678)
            packet = args + get(0x180000-320+16, "27I")
            assert packet == tuple(v & 0xFFFFFFFF for v in expected), (i, packet, expected)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, ret)

    for pc in (sine, cosine, random, emit):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    # A low-memory trampoline must jump through a register to reach Game text.
    put(a+8, "4I", 0x3C081517, 0x350818F0, 0x01000008, 0)
    for rgb in (get(0x8CC20, "3B"), (12, 200, 33)):
        put(0x8CC20, "3B", *rgb)
        for count in (-1, 0, 1, 4, 10, 20):
            calls.clear()
            put(0x180010, "ifiiII", 40, .5, 0, count, 201, 0x12345678)
            run(a, bits(2), bits(-4.75), bits(-3), bits(8))
            assert len(calls) == 6*max(0, count)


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
    print("193 raw words, 8 relocations, 12 guest cases per image")
