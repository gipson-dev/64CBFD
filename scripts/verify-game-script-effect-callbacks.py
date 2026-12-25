#!/usr/bin/env python3
"""Check four Game callbacks against both Game images."""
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
    "build/src/game_A28B0.c.o": [("func_1507A100", 100, 12)],
    "build/src/game_981E0.c.o": [("func_150718E4", 180, 13)],
    "build/src/game/generated_124920.c.o": [("func_150F7E20", 312, 8)],
    "build/src/game_131F30.c.o": [("func_15104FF8", 184, 4)],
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

    put(0xD154C, "I", a)
    put(0xD2104, "I", b)
    put(a+0x13F, "B", 2)
    put(b+8, "I", c)
    for node, field, value in [(0, 0, 1), (2, 1, 0x8000), (1, 3, 0xFF35)]:
        put(0xD1890, "BBH", node, field, value)
        expected = bytearray([165] * 48)
        cpu.mem_write(c, bytes(expected))
        run(0x1507A100)
        struct.pack_into(">H", expected, 8*node+2*field+8, value)
        assert cpu.mem_read(c, 48) == expected

    calls = []
    random, transform, emit = 0x150ADA20, 0x15143134, 0x151C329C
    stop_sound, start_sound = 0x1000FD38, 0x1000FA64
    sine, wrap = 0x15047D60, 0x15144B68

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        if pc == random:
            uc.reg_write(reg.UC_MIPS_REG_V0, choice+4)
        elif pc == transform:
            assert args[:3] == (0x800A5480, stack-12, base+(choice+1)*64)
            put(args[1] & 0x1FFFFF, "3f", 5, 6, -3)
        elif pc == emit:
            assert args[:3] == (stack-12, 255, 1)
            assert get(args[0] & 0x1FFFFF, "3f") == (5, 27, -3)
        elif pc == stop_sound:
            assert args[:3] == (0x1000EF40, b, 0)
            assert get(a+48, "h") == (300,)
            put(a+40, "I", c)
        elif pc == start_sound:
            assert args == (0x236, 0xFFFFFFFD, 5, 11)
            assert get(stack-72+16 & 0x1FFFFF, "8I") == (
                0x4000, 1500, 1000, 0x1000EF40, c, 0, 8, 0)
        else:
            assert uc.reg_read(reg.UC_MIPS_REG_F12) == (0x3F800000 if pc == sine else 0x40000000)
            uc.reg_write(reg.UC_MIPS_REG_F0, 0x3F000000 if pc == sine else 0xBF800000)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (random, transform, emit, stop_sound, start_sound, sine, wrap):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    put(0x99BB8, "4B", 1, 2, 3, 4)
    put(a+0x180, "f", 7)
    for choice, base, flags in [(i, b, 0) for i in range(4)] + [(0, 0, 14), (1, 0, 31)]:
        calls.clear()
        put(a+0x1D4, "I", base)
        put(a+0x74, "B", flags)
        run(0x150718E4, 0)
        assert calls == ([random, transform, emit] if base or flags == 31 else [])

    put(c, "3h", -3, 5, 11)
    for command, state in [(55, 1), (56, 0), (56, 1)]:
        calls.clear()
        put(a+40, "I4xh", b, -2)
        put(b+20, "B", state)
        run(0x15104FF8, a, 77, command)
        active = command == 56 and state == 1
        assert calls == ([stop_sound, start_sound] if active else [])
        assert get(a+48, "h") == (300 if active else -2,)

    put(0xA1BD8, "f", 10)
    put(0xBE9A4, "f", 0.5)
    for remaining in (0.25, 0.5, 1):
        calls.clear()
        put(a+0x128, "5f", remaining, 1, 2, 3, 8)
        assert run(0x150F7E20, a) == (remaining >= 0.5)
        assert calls == [sine, wrap]
        assert get(a+0x5C, "B") == (int(10*remaining),)
        assert get(a+0x2C, "2f") == (7, 7)
        assert get(a+0x128, "2f") == (remaining-0.5, -1)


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
    print("194 raw words, 37 relocations, 15 guest cases per image")
