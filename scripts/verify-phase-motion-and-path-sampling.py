#!/usr/bin/env python3
"""Check phase motion and path ring emission on both images."""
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
    "build/src/game/generated_185560.c.o": [("func_1515A11C", 284, 8)],
    "build/src/game/generated_1C2C60.c.o": [("func_1519CDB0", 440, 3)],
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

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    def helper(machine, addr, size, unused):
        read = machine.reg_read
        if addr == 0x1505D1CC:
            sp = read(reg.UC_MIPS_REG_SP) & 0x1FFFFFFF
            samples.append((read(reg.UC_MIPS_REG_V1), read(reg.UC_MIPS_REG_T0),
                            read(reg.UC_MIPS_REG_A2), read(reg.UC_MIPS_REG_A3), *get(sp+16, "4I")))
        else:
            pc, arg, result = calls.pop(0)
            assert addr == pc
            assert read(reg.UC_MIPS_REG_A0 if pc == 0x151423D8 else reg.UC_MIPS_REG_V1) == arg
            machine.reg_write(reg.UC_MIPS_REG_V0, bits(result))

    # Copy floating arguments to integer registers before inspecting the o32 calls.
    put(0x1505D1C4, "4I", 0x44036000, 0x44087000, 0x03E00008, 0)
    put(0x151423D8, "3I", 0x44820000, 0x03E00008, 0)
    for pc in (0x15047D60, 0x15144B68):
        put(pc, "4I", 0x44036000, 0x44820000, 0x03E00008, 0)
    for pc in (0x1505D1CC, 0x151423D8, 0x15047D64, 0x15144B6C):
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    for i in range(256):
        put(0xBE9E4, "I", i)
        put(0xBE9A4, "f", 0.5)
        put(a+0xA8, "fBBbb7f", 8, i, 255-i, -7, 11, 2, 3, 4, 5, 6, i, 2)
        p, q = (-6*i) & 255, (255+10*i) & 255
        calls = [(0x151423D8, (p-64)&255, 0.25), (0x151423D8, (q-64)&255, -0.5),
                 (0x15144B6C, bits(i+1), -0.75), (0x15047D64, bits(-0.75), 0.5)]
        assert run(0x1515A11C, a, b) == 1 and not calls
        assert get(a+0xAC, "BB") == (p, q)
        assert get(a+0x38, "2f") == (8.5, 6.5)
        assert get(a+0x4C, "3f") == (2, 2.5, 3)
        assert get(a+0xC4, "f") == (-0.75,)

    put(a+0x94, "II", b, c)
    put(a+0x10, "3f", 0, 0, 0)
    put(a+0x25, "B", 8)
    for start in range(8):
        for count in range(8):
            for scale in (0.25, 0.5, 1.0):
                samples = []
                owner = 0x800CC2D0 + start*0x32C
                put(c, "I", owner)
                put((owner & 0x1FFFFFFF)+0x76, "H", 0xF100+count)
                put(c+0x14C, "f", 4)
                put(a+0x2C, "BBB", count, (start-count)&7, start)
                for j in range(1, count+1):
                    record = b+((start-j)&7)*40
                    put(record, "3f", 4*j, -8*j, 2*j)
                    put(record+28, "f", 4)
                run(0x1519CDB0, a, bits(scale), 0x1C)
                # Retail submits at most one sample per segment, even when spacing is shorter.
                expected = [(bits(x), bits(-2*x), bits(x/2), 0x1C, start, 0xF100+count, 0, 0)
                            for x in range(0, int(4*scale)*count, int(4*scale))] if count >= 2 else []
                assert samples == expected, (start, count, scale, len(samples),len(expected),samples[-2:],expected[-2:])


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
    print("181 words, 11 relocations, 448 cases per image")
