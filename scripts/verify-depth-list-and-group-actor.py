#!/usr/bin/env python3
"""Check depth sample removal and group actor restoration against both Game images."""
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
    "build/src/game/generated_1AB530.c.o": [("func_1517E134", 120, 3)],
    "build/src/game/generated_49D30.c.o": [("func_15022398", 400, 18)],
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

    free, key, find, spawn, reset, bind = (
        0x10004074, 0x15083E0C, 0x1505EEF4, 0x15082A44, 0x1505E650, 0x1502225C)
    actor = 0x800CC2D0 + 0x32C
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        result = 0
        if pc == free:
            assert args[0] == target
            assert target not in (get(0xDDD64, "I")[0], get(a+36, "I")[0], get(b+36, "I")[0])
        elif pc == key:
            assert args[0] == identity
            result = index
        elif pc == find:
            assert args[0] == index
            result = actor if present or (spawn in calls and success) else 0
        elif pc == spawn:
            assert args == (c+96, 2, 0, group)
            assert get(0x180000-64+16, "I") == (0,)
        elif pc == reset:
            assert args == (actor, 0, 0, 0)
            assert get(0x180000-64+16, "III") == (0, 0, 1)
        else:
            assert args[:2] == (1, group)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_V0, result & 0xFFFFFFFF)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (free, key, find, spawn, reset, bind):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for head, target in ((a, a), (a, b), (a, c), (a, c+64), (0, b)):
        calls.clear()
        put(0xDDD64, "I", head)
        for node, nxt in ((a, b), (b, c), (c, 0)):
            put(node+36, "I", nxt)
        run(0x1517E134, target, 0xBAD)
        assert calls == ([free] if head and target <= c else [])
        assert get(0xDDD64, "I") == (b if target == a else head,)
        assert get(a+36, "I") == (c if head and target == b else b,)
        assert get(b+36, "I") == (0 if target == c else c,)

    for group in (0, 2):
        for case in range(9):
            calls.clear()
            identity = 7 if case == 8 else 1
            index = -1 if case == 2 else 2
            present, success = case >= 6, case == 5
            state = 6 if case == 7 else 3
            put(0xC35C8+4*group, "I", a)
            put(0xC35F0+4*group, "I", b)
            put(a+2, "H", int(case != 0))
            put(b+8, "HB", 3 if case == 1 else 2, identity)
            put(0xD20FC, "IB", c, 2 if case == 3 else 3)
            addr = actor & 0x1FFFFFFF
            put(addr+5, "B", state)
            put(addr+244, "I", 255)
            run(0x15022398, 1, group)
            expected = [] if case < 2 else [key] if case == 2 else [key, find]
            if case in (4, 5):
                expected += [spawn, find]
            if success:
                expected += [reset, bind]
            assert calls == expected
            if present and state == 3:
                state = 4 if group else 0
            assert get(addr+5, "B") == (state,)
            assert get(addr+244, "I") == (213 if present and identity == 1 else 255,)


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
    print("130 raw words, 21 relocations, 23 guest cases per image")
