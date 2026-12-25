#!/usr/bin/env python3
"""Check five direct Init and Game matches against both Game images."""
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
    "build/src/game/generated_C9EC0.c.o": [("func_1509D054", 56, 5)],
    "build/src/game_14FF90.c.o": [("func_15127520", 656, 9)],
    "build/src/game/generated_C1D70.c.o": [("func_15095060", 116, 4)],
    "build/src/init_EB00.c.o": [("func_100100E0", 116, 4)],
    "build/src/game_981E0.c.o": [("func_1506D6B4", 152, 7)],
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

    def callback(uc, pc, size, _):
        calls.append((pc, uc.reg_read(reg.UC_MIPS_REG_A0)))
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x10004074, 0x100111C8, 0x10010F30, 0x151CC290, 0x1506D584):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0xD2FB0, "I", b)
    for _ in range(2):
        run(0x1509D054)
        assert get(0xD2FB0, "I") == (0,)
    assert calls == [(0x10004074, b)]

    put(0x894E0, "6H", 10, 11, 12, 20, 21, 22)
    put(0xA3580, "f", 2)
    put(b+0x1A4, "f", 3)
    put(b+0x3D0, "II", c, c)
    put(c+0x14, "3f", 12, -5, 4)
    put(0x180010, "III", 0, 0, a+64)
    stop_sound, play, update = 0x100111C8, 0x10010F30, 0x151CC290
    for mode, history, pending, expected, events in (
            (1, 6, 12, 0, []),
            (2, 1, 9, 10, [(stop_sound, 77)]),
            (2, 6, 10, 11, [(stop_sound, 77), (play, 11)]),
            (2, 6, 9, 9, [(update, b), (play, 12)]),
            (2, 0x80000006, 20, 21, [(stop_sound, 77), (play, 21)])):
        calls.clear()
        put(c+0x197, "B", mode)
        put(a+16, "I", 128)
        put(a+24, "II", b, history)
        put(a+36, "H", 77)
        put(a+64, "H", pending)
        assert run(0x15127520, a, 0, 0, 0) == (mode != 2)
        assert get(a+2, "3h") == (12, -5, 4)
        assert get(a+64, "H") == (expected,)
        assert calls == events
        if mode == 2:
            assert get(a+16, "I") == (0,)
            assert get(a+28, "I") == ((history & 0x80000000) | 6,)

    put(b, "II", 77, 92)
    for image, owner, want in ((500, 0, 500), (0x80000000+b, c, 92)):
        put(a, "IBxHHBB", image, 2, 32, 64, 3, 1)
        run(0x15095060, a, 256, owner)
        assert get(0xD2C90, "IHHBBB") == (want, 32, 64, 3, 1, 2)
        if owner:
            assert get(c+16, "I") == (0x800D2C90,)

    put(0x180010, "II", 5, 6)
    for count in (0, 3):
        put(0x42760, "I", count)
        for i in range(3):
            put(0x41FE0+48*i+20, "III", 1, 2, 8 if i == 1 else 3)
        run(0x100100E0, 1, 2, 3, 4)
        for i in range(3):
            want = (1, 2, 8) if i == 1 else (4, 5, 6) if count else (1, 2, 3)
            assert get(0x41FE0+48*i+20, "III") == want

    put(0x99D4C, "f", -1000)
    put(0xD154C, "I", a)
    put(a+0x1A6, "h", 5)
    for floor, health, command in ((-1000, 2, 0), (4, 2, 0), (5, 1, 41), (6, 2, 44)):
        calls.clear()
        put(a+0x118, "f", floor)
        put(a+0x1CA, "B", health)
        put(0xD1580, "I", 0x12345678)
        run(0x1506D6B4)
        assert len(calls) == bool(command)
        assert get(0xD1580, "I") == ((command << 24 | 0x5678) if command else 0x12345678,)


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
    print("274 raw words, 29 relocations, 15 guest cases per image")
