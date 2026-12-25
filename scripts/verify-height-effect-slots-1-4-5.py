#!/usr/bin/env python3
"""Verify the masked dispatch window and height effect slots 1, 4 and 5."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1D6E80.c.o": [("func_151A9AA4", 252, 6), ("func_151A9DC0", 256, 5), ("func_151A9EC0", 264, 7)],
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

    query, effect, sound, update, finish = 0x15045800, 0x151ABE40, 0x10010FFC, 0x151AA264, 0x151ABE00
    def service(uc, pc, size, unused):
        x, y, z, w = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff
        calls.append(pc)
        if pc == query:
            start = top+100 if top > -9500 else 200
            assert get(x & 0x1fffffff, "fff") == (12, start, -3)
            assert (y, w) == (0, a+52) and z == struct.unpack(">I", struct.pack(">f", start-300))[0]
            put(w, "f", 39.5)
            if mutate:
                put(a+24, "I", c)
                put(a+1, "B", 255)
                put(a+12, "B", 77)
                put(x & 0x1fffffff, "fff", -8, -9, -10)
        elif pc == effect:
            assert get(x & 0x1fffffff, "fff") == ((-8, 39.5, -10) if mutate else (12, 39.5, -3))
            assert (y, z, w) == (a+52, 3 if index==1 else 2, 77 if mutate else 2)
            assert get(sp+16, "I") == (255 if mutate else 3,)
        elif pc == sound:
            assert (x, y, z, w) == ((0, 8, 0x6978, 0) if index==5 else (0, 17, 0x5208, 0))
            assert get(sp+16, "II") == (0, b)
        elif pc == update:
            assert (x, y) == (b, a+52)
        else:
            assert pc == finish and x == b
        for i in range(4, 16):
            uc.reg_write(reg.UC_MIPS_REG_0+i, 0xDEAD0000+i)
        uc.reg_write(reg.UC_MIPS_REG_V0, hit if pc==query else 0)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (query, effect, sound, update, finish):
        cpu.hook_add(UC_HOOK_CODE, service, begin=addr, end=addr)
    count = 0
    for index, entry in ((1, 0x151A9AA4), (4, 0x151A9DC0), (5, 0x151A9EC0)):
        assert get(0x8AFD0+4*index, "I") == (entry,)
        for top, hit, mutate, passed, phase in itertools.product(
                (-9501, -9500, -9499, 100, float("nan")), (0, 1, 0xffffffff),
                (False, True), (False, True), (0, 8)):
            calls = []
            put(a+24, "I", b)
            put(a+1, "B", 3)
            put(a+12, "B", 2)
            put(b+20, "fff", 12, 50, -3)
            put(b+280, "f", top)
            put(c+4, "I", 0xa5 if passed else 0)
            for key, value in ((reg.UC_MIPS_REG_A0, c), (reg.UC_MIPS_REG_V1, index),
                               (reg.UC_MIPS_REG_S1, a), (reg.UC_MIPS_REG_S2, 0xa5),
                               (reg.UC_MIPS_REG_S6, 0x8008AFD0), (reg.UC_MIPS_REG_S0, 3),
                               (reg.UC_MIPS_REG_SP, stack+phase)):
                cpu.reg_write(key, value)
            end = 0x15158F68 if passed else 0x15158F6C
            cpu.emu_start(0x15158F40, end, count=1000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack+phase
            assert cpu.reg_read(reg.UC_MIPS_REG_S0) == (3 if passed else 4)
            assert cpu.reg_read(reg.UC_MIPS_REG_S1) == a
            expected = [query] + ([effect, sound] if hit else [])
            expected += {1: [finish], 4: [], 5: [update, finish]}[index]
            assert calls == (expected if passed else [])
            count += 1
    print(count, "dispatch cases")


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
    print("193 words, 18 relocations")
