#!/usr/bin/env python3
"""Check menu and text record constructors against both Game images."""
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
    "build/src/game/generated_E4070.c.o": [("func_150B76BC", 236, 6)],
    "build/src/game/generated_FC5F0.c.o": [("func_150CFF10", 292, 5)],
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

    release, create = 0x1516972C, 0x15169968
    scan, measure, allocate, copy, update = 0x150CFD84, 0x150CFDB8, 0x15149130, 0x10022EC0, 0x150CFE3C
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append(pc)
        sp = uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        result = 0
        if pc == release:
            assert args[0] == c
        elif pc == create:
            p = args[0] & 0x1FFFFF
            assert get(p, "I") == (0x800918E8,)
            assert get(p+20, "3h") == (0, 0, 0)
            assert get(p+28, "2f6h") == (x, 170, 0, 0, 81, 81, 88, 64)
            assert get(p+48, "10B") == (6, 1, 255, 0, 0, 255, 7, 21, 1, 0)
            result = b if success else 0
        elif pc == scan:
            assert args[0] == a
            put(args[1] & 0x1FFFFF, "I", a+3)
            result = 3
        elif pc == measure:
            assert args[0] == a
            result = width
        elif pc == allocate:
            assert args == (150, 0xFFFFFFFF, 0xFFFFFFFF, 5)
            assert get(sp+16, "5I") == (3, 71, payload+2*width+42, 204, c)
            result = b if success else 0
        elif pc == copy:
            assert args[0] == b+40 and args[2] == 40
            uc.mem_write(b+40, bytes(uc.mem_read(args[1] & 0x1FFFFF, 40)))
            result = b+40
        else:
            assert args[0] == b
            assert get(b+40, "B3xIB3xIIBB") == (99, a, 1, a, a+3, 3, 0)
            first = b+80+payload
            second = first+width+1
            assert get(b+64, "3IbB") == (first, second, b+80, kind, 231)
            blank = bytes([0]) + bytes([165])*width
            assert uc.mem_read(b+80, payload+2*width+3) == bytes([165])*payload + blank*2 + bytes([165])
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (release, create, scan, measure, allocate, copy, update):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for old, success in [(0, True), (c, True), (c, False)]:
        for x, slot in [(60, 1), (230, 2)]:
            calls.clear()
            p = 0xD9898+4*slot
            put(p-4, "3I", 11, old, 22)
            run(0x150B76BC, x, slot)
            assert calls == ([release, create] if old else [create])
            assert get(p-4, "3I") == (11, b if success else 0, 22)

    for kind, payload, width in [(0, 8, 3), (3, 16, 10), (-2, 0, 4)]:
        for success in (False, True):
            calls.clear()
            cpu.mem_write(b, bytes([165])*192)
            put(0x180010, "i3I", kind, 231, 204, c)
            assert run(0x150CFF10, 99, a, 150, payload) == (b if success else 0)
            assert calls == [scan, measure, allocate] + ([copy, update] if success else [])
            assert cpu.mem_read(b, 40 if success else 192) == bytes([165])*(40 if success else 192)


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
    print("132 raw words, 11 relocations, 12 guest cases per image")
