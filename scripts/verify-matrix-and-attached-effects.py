#!/usr/bin/env python3
"""Check matrix and effect routines against both Game images."""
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
    "build/src/game/generated_18A8F0.c.o": [("func_1515F008", 56, 0)],
    "build/src/game/generated_182C30.c.o": [("func_15155CFC", 508, 13)],
    "build/src/game/generated_1A7260.c.o": [("func_1517A9A8", 120, 7)],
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

    for index, high, low in [(0, -1, 32768), (5, 1, 1), (10, -32768, 0),
                              (14, 32767, 65535), (15, 0, 65535)]:
        put(a+2*index, "h", high)
        put(a+32+2*index, "H", low)
        run(0x1515F008, a, index)
        expected = struct.pack(">f", high+low/65536)
        assert cpu.reg_read(reg.UC_MIPS_REG_F0) == int.from_bytes(expected, "big")

    setup, begin, wave, transform = 0x15094F70, 0x15096934, 0x15048A40, 0x15043D90
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        if pc == setup:
            assert args == (a, 0x80090614, variant << 8, stack-20)
            assert get(sp+16, "5I") == (0, 0, 0, 2, 3)
            assert get(0xDD1B0, "i") == (old,)
            uc.reg_write(reg.UC_MIPS_REG_V0, a+16)
        elif pc == begin:
            assert args[0] == a
            uc.reg_write(reg.UC_MIPS_REG_V0, a+8)
        elif pc == wave:
            assert args[0] == 189
            uc.reg_write(reg.UC_MIPS_REG_F0, 0x3F000000)
        else:
            assert args == (matrix, 0, 0x40800000, 0)
            assert get(sp+16, "6f") == (2.25, 2.25, 2.25, 3, 182.5+extra, -6)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (setup, begin, wave, transform):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for old, variant in [(-1, 0), (7, 7), (1, 255)]:
        calls.clear()
        put(0xDD1B0, "i", old)
        assert run(0x1517A9A8, a, variant) == (a if old == variant else a+16)
        assert calls == ([] if old == variant else [setup])
        assert get(0xDD1B0, "i") == (variant,)

    actor = 0xCC2D0 + 2*812
    put(actor+0x14, "3f", 3, 10, -6)
    put(actor+0x31C, "I", c)
    put(0xDBFF0, "I", 0x130000)
    put(0x130000+2464+0x380, "f", 4)
    put(0xE03E0, "I", 0x140000)
    put(0x140000, "I", 0x150000)
    put(b+0x98, "f", 5)
    for state, frame, extra in [(0, 0, 0), (1, 0, 0), (2, 0, 0), (3, 1, 85)]:
        calls.clear()
        put(b+16, "3B", 2, state, 189)
        put(c+0x75, "B", 5 if extra else 1)
        put(0xBE9C0, "B", frame)
        matrix = b+24+64*frame
        active = state in (1, 3)
        put(a, "12I", *([0]*12))
        assert run(0x15155CFC, a, b, 1) == (a+40 if active else a)
        assert calls == ([begin, wave, transform] if active else [])
        words = (0xDA380003, matrix, 0xD9FFFFFE, 0, 0xDE000000, 0x150000, 0xD9FFFFFF, 1)
        assert get(a, "12I") == (0, 0) + (words if active else (0,)*8) + (0, 0)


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
    print("171 raw words, 20 relocations, 12 guest cases per image")
