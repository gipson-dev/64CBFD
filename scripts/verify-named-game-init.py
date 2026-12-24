#!/usr/bin/env python3
"""Check eight direct Init and Game matches against both Game images."""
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
    "build/src/init_EB00.c.o": [("func_1000EE70", 208, 1)],
    "build/src/game/generated_1C2C60.c.o": [("func_15195D00", 212, 10)],
    "build/src/game/generated_182C30.c.o": [("func_15155780", 124, 2)],
    "build/src/game_981E0.c.o": [("func_1507266C", 212, 13)],
    "build/src/game/generated_6C960.c.o": [("func_1503F62C", 396, 9)],
    "build/src/game_EF410.c.o": [("func_150C3574", 1056, 40)],
    "build/src/game/generated_17CAF0.c.o": [("func_15154C90", 240, 5)],
    "build/src/game/generated_1A7260.c.o": [("func_15179FE0", 524, 9)],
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
    allocated = b

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        calls.append((pc, args))
        result = 0
        if pc in (0x151957B0, 0x15167A68):
            result = allocated
        if pc == 0x150ADA20:
            result = 6
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x151957B0, 0x15167A68, 0x1518C900, 0x151B5BA0, 0x10003C40,
               0x1516972C, 0x150ADA20, 0x1505A3A8, 0x15056B08, 0x15059140,
               0x150599C8, 0x15052490, 0x100109D0, 0x100107F8, 0x1506E5FC):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0x180010, "II", 0, c+4)
    put(a+0x18, "II", b, 0x1FE)
    put(b, "I", 1)
    put(b+0x3B, "B", 254)
    put(b+0x14, "3f", 3, -7, 12)
    put(b+0x184, "I", 0x180)
    for enabled in (0, 1):
        put(c, "I", enabled)
        assert run(0x1000EE70, a, 0, c, 0) == 1-enabled
    assert get(c+4, "I") == (96,)
    assert get(a+2, "3h") == (3, -7, 12)

    put(a+0x18, "I", 0)
    for _ in range(2):
        run(0x15195D00, a, 88, 6, 9)
    assert get(a+0x18, "I") == (b,)
    assert get(b+8, "IHBxI") == (88, 6, 9, 0)
    assert len(calls) == 1

    for allocated in (0, b):
        calls.clear()
        assert run(0x15155780, 0x17F, 4) == allocated
        if allocated:
            assert calls[-1][1][0] == 0xA6
            assert get(b+16, "BB") == (127, 0)
        else:
            assert len(calls) == 1

    put(0xD154C, "I", a)
    put(0xC3E78, "B", 0)
    put(0xD1580, "I", 0xABCD12EF)
    for enabled in (0, 1):
        calls.clear()
        put(0xBE616, "B", enabled)
        run(0x1507266C)
        assert len(calls) == enabled
    assert get(0xCC2D0+0x232, "B") == (239,)

    put(0x180010, "III", 0, 0, c)
    assert run(0x1503F62C, 0, 1, 0, 0) == 1
    assert get(c, "I") == (0,)

    cpu.mem_write(a, bytes(1024))
    put(0xBE9A8, "f", 1)
    for kind, expected in ((0x10, 0.5625), (0xAC, 2.25)):
        calls.clear()
        put(a+4, "B", kind)
        run(0x150C3574, a)
        arg = next(args[3] for pc, args in calls if pc == 0x15052490)
        assert arg == struct.unpack(">I", struct.pack(">f", expected))[0]

    put(0xBE9E4, "I", 3)
    for timer in (2, 6):
        calls.clear()
        put(a+0x22, "4h", timer, 9, 8, 2)
        put(a+0x2E, "B", 255)
        run(0x15154C90, a)
        assert get(a+0x2E, "B") == ((timer-3)*2 & 255,)
        assert len(calls) == (timer < 3)

    for mode in (0, 5):
        calls.clear()
        put(0x180010, "7I", 2, 80, mode, 8, 4, 3, 12)
        run(0x15179FE0, 254, 10, 20, 30)
        assert get(b+0x90, "3h") == ((18, 12, 38) if mode else (10, 20, 30))
        assert get(b+0x9F, "B") == (254,)
        assert len(calls) == 7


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
    print("743 raw words, 89 relocations, 15 guest cases per image")
