#!/usr/bin/env python3
"""Check held object and effect callbacks against both Game images."""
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
    "build/src/game_981E0.c.o": [("func_15073A50", 232, 13)],
    "build/src/game/generated_1CA420.c.o": [("func_1519E464", 268, 3)],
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

    item = 0xCC2D0 + 3*0x32C
    release, spawn, lookup, link = 0x1505D024, 0x1519D030, 0x1514ED3C, 0x1514EC1C
    effect = 0x130000
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        result = 0
        if pc == release:
            assert args == (0x80000000+item, payload & 0xFF00FF, 0, 7)
            assert get(a+0x13C, "B") == get(item+0x125, "B") == (0,)
            put(0xD154C, "I", b)
            put(0xD1580, "I", 0)
        elif pc == spawn:
            assert args == (b, 3, 0xFFFFFFFA, flags & 1)
            assert get((stack-56+16) & 0x1FFFFF, "2I") == (222, 198)
            put(a+40, "I", c)
            result = effect if success else 0
        elif pc == lookup:
            assert args[:3] == (0x140000, a, 0)
            put(a+40, "I", b)
            result = found
        else:
            assert args[:3] == (effect, b, 16)
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (release, spawn, lookup, link):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    put(0xC3E78, "B", 7)
    put(0x9A0D8, "f", -15)
    put(b+0x18, "f", 45)
    put(b+0x7A, "H", 0xFFFA)
    for occupied, payload in [(0, 0), (1, 0x12450009), (1, 0xC034FEDC)]:
        calls.clear()
        put(0xD154C, "I", a)
        put(0xD1580, "I", payload)
        put(a+0x124, "B", 3)
        put(a+0x13C, "B", 9)
        put(item+0x65, "B", occupied)
        put(item+0x125, "B", 4)
        put(item+0x1CC, "f", 2)
        put(item+0x76, "H", 99)
        run(0x15073A50)
        assert calls == ([release] if occupied else [])
        assert get(a+0x13C, "B") == (0 if occupied else 9,)
        assert get(item+0x125, "B") == (20 if occupied else 4,)
        height = 45 if payload & 0x40000000 else -15
        assert get(item+0x1CC, "f") == (height if occupied else 2,)
        assert get(item+0x76, "H") == ((0xFFFA+payload) & 65535 if occupied else 99,)

    put(c+0x2F4, "I", 0x140000)
    for case in range(6):
        calls.clear()
        flags = 0xA0 | (case & 1)
        success, found = case >= 4, int(case == 5)
        put(a+1, "B", 198)
        put(a+12, "BBh", 222, flags, -6)
        put(a+40, "IB3xi", b, 13, 3)
        put(b, "i", int(case != 0))
        put(b+0x3B, "B", 12 if case == 1 else 13)
        put(b+0x1D4, "I", 0 if case == 2 else c)
        run(0x1519E464, a)
        assert calls == [spawn, lookup, link][:max(0, case-2)]
        assert get(a+13, "Bh") == ((flags, -6) if case == 2 else (flags | 1, -1))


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
    print("125 raw words, 16 relocations, 9 guest cases per image")
