#!/usr/bin/env python3
"""Check six record constructor matches against both Game images."""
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
    "build/src/game_1FFF60.c.o": [("func_151D2F00", 144, 2)],
    "build/src/game/generated_1DD500.c.o": [("func_151B1AB0", 132, 2)],
    "build/src/game/generated_1B7EC0.c.o": [("func_1518AB60", 112, 1), ("func_1518AADC", 132, 1)],
    "build/src/game/generated_1BFDD0.c.o": [("func_15192920", 132, 2), ("func_15192D48", 168, 2)],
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
    allocate, effect, copy = 0x15167A68, 0x151491F4, 0x10022EC0

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        if pc == copy:
            dest, src, length = args[:3]
            assert (dest, length) == ((b+16, 16) if kind == 0x3E else (b+40, 12))
            uc.mem_write(dest, bytes(uc.mem_read(src & 0x1FFFFF, length)))
            result = dest
        else:
            sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
            assert args + get(sp+16, "2I" if pc == allocate else "4I") == expected, args
            result = b if success else 0
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (allocate, effect, copy):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    cpu.mem_write(a, bytes(range(16)))
    put(a+8, "B", 255)
    put(a+59, "B", 0xDE)
    for entry, kind, args, expected in [
        (0x151D2F00, 0x3E, (a, 32, 196, 9), (62, 9, 80, 1, 196, 1)),
        (0x1518AADC, 0x1D, (4, 0xFFFFFFFB, 197), (29, 0, 40, 1, 255, 1)),
        (0x1518AB60, 0x1E, (7, 198), (30, 0, 32, 1, 255, 1)),
        (0x151B1AB0, 0x15, (a,), (60, 0xFFFFFFFF, 21, 1, 17, 12, 255, 1)),
        (0x15192920, 0x14, (a,), (35, 0xFFFFFFFF, 20, 1, 16, 12, 255, 1)),
        (0x15192D48, 0x18, (a, 0xFFFFFFFD, 202, 77), (0xFFFFFFFD, 0xFFFFFFFF, 24, 1, 22, 12, 202, 77)),
    ]:
        if kind < 0x1D:
            calls.clear()
            null_result = run(entry, 0, *args[1:])
            assert not calls and (kind != 24 or not null_result)
        for success in (False, True):
            calls.clear()
            untouched = bytes([0xA5])*96
            cpu.mem_write(b, untouched)
            result = run(entry, *args)
            assert calls == [effect if kind < 0x1D else allocate] + (
                [copy] if success and kind not in (29, 30) else [])
            if kind not in (20, 21):
                assert result == (b if success else 0)
            if not success:
                assert cpu.mem_read(b, 96) == untouched
            elif kind == 62:
                header = cpu.mem_read(a, 16)
                header[8] &= 0xFD
                assert cpu.mem_read(b+16, 16) == header
                assert get(b+32, "h2x2i") == (0, 0, 0)
            elif kind == 29:
                assert get(b+16, "4i2hB") == (0, 0, 4, 0, -5, -5, 197)
            elif kind == 30:
                assert get(b+16, "3iB") == (7, 0, 0, 198)
            else:
                assert get(b+40, "IB3xf") == (a, 222, 0)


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
    print("205 raw words, 10 relocations, 15 guest cases per image")
