#!/usr/bin/env python3
"""Check viewport passes and camera heading against both Game images."""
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
    "build/src/game_45B80.c.o": [("func_15019BB8", 272, 15)],
    "build/src/game/generated_14F8F0.c.o": [("func_15122980", 348, 11)],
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

    passes = [0x1501A490, 0x1517F4D8, 0x1517F3A0, 0x15180580]
    optional, row = 0x1507DB6C, 0x151674F8
    vector, heading, blend, delta = 0x15048F90, 0x15048FC8, 0x150495B0, 0x15048A70
    tail = [0x15123A54, 0x1512E140, 0x1512A390]
    calls, vectors = [], []
    # Record f12/f14 and return the modeled float in f0.
    put(c, "5I", 0xE4EC0000, 0xE4EE0004, 0x44820000, 0x03E00008, 0)

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        ret = uc.reg_read(reg.UC_MIPS_REG_RA)
        if pc in passes + [optional, row]:
            assert args[0] == a+8*(1+len(calls))
            if pc == row:
                assert args[1:] == (4, view, calls.count(row))
            else:
                assert args[1] == view
            if pc == passes[0]:
                assert args[2:] == (0, 0) and get(0x180000-48+16, "II") == (0, 0)
            uc.reg_write(reg.UC_MIPS_REG_V0, args[0]+8)
        elif pc == vector:
            assert args[:2] == (b+0x2F8, b+(0x2BC if vectors else 0x2C8))
            vectors.append(args[2])
        elif pc == blend:
            assert (args[0], args[2], args[3]) == (b+0x8DC, b+0x8D8, 0x3F800000)
            assert args[1] == struct.unpack(">I", struct.pack(">f", weight))[0]
            assert get(0x180000-80+16, "ff") == (2, 3)
            put(b+0x8DC, "f", weight)
        elif pc in (heading, delta):
            if pc == heading:
                assert args[0] == vectors[calls.count(heading)]
            uc.reg_write(reg.UC_MIPS_REG_V0, 0x41000000 if pc == delta else
                         (0x41400000 if heading in calls else 0x40800000))
            uc.reg_write(reg.UC_MIPS_REG_A3, c+64)
            ret = c
        else:
            assert args[0] == b
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, ret)

    for pc in passes + [optional, row, vector, heading, blend, delta] + tail:
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for view in range(4):
        for mask in range(4):
            calls.clear()
            put(0xBE628, "I", b)
            put(0xBE9C0, "B", view & 1)
            put(0xD18A0, "HH", (mask & 1) << view, (mask >> 1) << view)
            end = run(0x15019BB8, a, view)
            assert calls == passes + ([optional] if mask else []) + [row, row]
            assert end == a+8*(len(calls)+1)
            assert get(a, "II") == (0xDC080008, b+64+384*view+16*(view & 1))

    for mode, enabled, flag, angle, weight in [
            (4, 1, 0, 190, -1), (0, 0, 1, 200, 0), (0, 1, 1, 100, .75),
            (0, 1, 0, 180, .5), (0, 1, 0, 225, .75), (0, 1, 0, 270, .5)]:
        calls.clear()
        vectors.clear()
        for offset, fmt, val in [(0xDC, "I", mode), (0x298, "h", enabled),
                                 (0x84, "I", flag << 20), (0x390, "f", angle),
                                 (0x7B4, "f", 3), (0x37C, "f", 10), (0x39C, "f", 9),
                                 (0x8D4, "f", -1)]:
            put(b+offset, fmt, val)
        run(0x15122980, b)
        assert get(b+0x8D4, "f") == (weight,)
        if mode == 4:
            assert calls == tail and get(b+0x39C, "f") == (9,)
        else:
            assert calls == [vector, vector, heading, heading, blend, delta] + tail
            assert get(c+64, "ff") == (4, 12)
            scale = get(0xA34A0, "f")[0]
            assert get(b+0x39C, "f") == struct.unpack(">f", struct.pack(">f", (10+8*weight)*scale))
        assert get(b+0x37C, "f") == (10+8*max(0, weight),)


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
    print("155 raw words, 26 relocations, 22 guest cases per image")
