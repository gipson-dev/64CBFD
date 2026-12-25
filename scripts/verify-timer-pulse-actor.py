#!/usr/bin/env python3
"""Check three timer and actor matches against both Game images."""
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
    "build/src/game_BC510.c.o": [("func_150916B4", 568, 18)],
    "build/src/game/generated_1AC2F0.c.o": [("func_1517F7B4", 96, 8)],
    "build/src/game_EF410.c.o": [("func_150C3994", 948, 14)],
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
    fields = []

    def callback(uc, pc, size, _):
        calls.append(pc)
        args = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        if pc == 0x15042D94:
            value = get((uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF)+16, "i")[0]
            fields.append((*args, value if args[3] < 0x8009DCD4 else None))
        if pc == 0x10010630:
            assert args[:2] == [0x92 if a_sound else 0x93, a]
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x15042D94, 0x151B9BF0, 0x15188810, 0x10010630, 0x150C1660,
               0x1506AC8C, 0x10010344, 0x15059140, 0x150C3D5C, 0x15060F28):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    for ticks in (-1, 0, 35999, 36000, 356401):
        fields.clear()
        run(0x150916B4, 100, 27, ticks & 0xFFFFFFFF, 0x1C0)
        time = min(356400, ticks)
        formats = (0xC0, 0xC4, 0xCC) if ticks >= 0 else (0xD4, 0xD8, 0xE0)
        values = (time//3600, time//60%60, time%60*100//60) if ticks >= 0 else (None,)*3
        xs = (79 if time >= 36000 else 84, 92, 108)
        assert fields == [(x, 27, 192, 0x8009DC00+fmt, v)
                          for x, fmt, v in zip(xs, formats, values)], fields

    put(0xBE9E4, "i", 3)
    for left in (0, 2, 3, 4):
        put(0xDDE08, "H", left)
        put(0xDDD88, "BB", 5, 250)
        run(0x1517F7B4)
        assert get(0xDDE08, "H") == (max(0, left-3),)
        assert get(0xDDD88, "BB") == (5, 9 if left else 250)

    put(0xA0334, "f", .5)
    for age, height, alternate in [(0, 21, 0), (0, 20, 1), (10, 40, 0), (20, 0, 0)]:
        calls.clear()
        a_sound = 20 < height < 40
        cpu.mem_write(a, bytes(0x300))
        put(a, "i", 20 if not age else 19)
        put(a+0x20, "f", -2)
        put(a+0x28, "f", height)
        put(a+0x83, "B", age)
        put(a+0x1CA, "B", 1)
        put(a+0x2E4, "I", alternate)
        put(a+0xF8, "I", 0x8000)
        run(0x150C3994, a)
        assert get(a+0x83, "B") == (age+1,)
        assert get(a+0x136, "B") == (int(a_sound),)
        assert get(a+0xF8, "I") == (0 if age else 0x01008000,)
        if not age:
            assert get(a+0xB8, "f") == (70,)
            assert get(a+0x148, "f") == (35,)
            expected = ([0x15188810]*2 if alternate else
                        [0x151B9BF0, 0x10010630, 0x151B9BF0, 0x150C1660, 0x1506AC8C])
            assert calls == expected + [0x10010344, 0x15059140], calls
        else:
            assert calls == [0x15059140] + ([0x150C3D5C, 0x10010630, 0x15060F28] if age == 20 else [])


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
    print("403 raw words, 40 relocations, 13 guest cases per image")
