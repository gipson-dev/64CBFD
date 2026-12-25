#!/usr/bin/env python3
"""Check link events and the linked-owner position callback."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

from tools.tests.test_game_owner_link_position_match import MODES, PATTERNS

TARGETS = {
    "build/src/game_16EE20.c.o": [("func_151419D0", 172, 1)],
    "build/src/game_1FFF60.c.o": [("func_151D2E5C", 164, 1)],
    "build/src/game/generated_1E0560.c.o": [("func_151B3F28", 180, 2)],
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
        cpu.emu_start(pc, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    for address, entry in [(0x8A9A0, 0x151419D0), (0x8C128, 0x151D2E5C), (0x8FAF0, 0x151B3F28)]:
        assert get(address, "I") == (entry,)
    assert get(0xAA3AC, "I") == (0x453B8000,)
    calls = []

    def remove(machine, pc, size, arg):
        calls.append(machine.reg_read(reg.UC_MIPS_REG_A0))
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, remove, begin=0x1516972C, end=0x1516972C)
    links = positions = 0
    first = 0x80123456
    for entry, offset in ((0x151419D0, 0x2C), (0x151D2E5C, 0x10)):
        for command, second, current, selector in itertools.product(
                range(256), (first, 0x81002233), (first, 0x81002233, 0), (0x80, 0x81, 0xFF)):
            calls.clear()
            cpu.mem_write(a, b"\xA5"*64)
            put(a+offset, "IB", current, selector)
            put(b, "IIBB", first, second, 7, 11)
            expected = cpu.mem_read(a, 64)
            if command == 0x2D:
                if current == first:
                    struct.pack_into(">IB", expected, offset, second, 11)
                elif current == second:
                    struct.pack_into(">IB", expected, offset, first, 7)
            run(entry, a, b, command)
            destroy = command == 0 and (current == first or selector == second >> 24)
            assert calls == ([a] if destroy else [])
            assert cpu.mem_read(a, 64) == expected
            assert get(b, "IIBB") == (first, second, 7, 11)
            links += 1

    for mode, flags, state, pattern in itertools.product(MODES, (0, 4, 8, 12, 165, 255), range(3), PATTERNS):
        enabled = mode & 255
        put(a+16, "B", flags)
        put(a+0x150, "IB", b if enabled else 0, 0x87)
        put(b, "I", int(state != 1))
        put(b+0x3B, "B", 0x86 if state == 2 else 0x87)
        xyz = (pattern, 0x80000000, 0x7FC12345)
        put(b+20, "III", *xyz)
        cpu.mem_write(c, b"\xA5"*12)
        assert run(0x151B3F28, a, c, mode) == int(not enabled or state == 0)
        expected = (0, 0x453B8000, 0) if not enabled else ((0xA5A5A5A5,)*3 if state else xyz)
        assert get(c, "III") == expected
        assert get(a+16, "B")[0] == (flags & ~8 if not enabled else flags | 12 if state else flags & ~4)
        positions += 1

    for state in range(3):
        calls.clear()
        put(a+16, "B", 0)
        put(a+0x150, "IB", b, 0x87)
        put(b, "I", int(state != 1))
        put(b+0x3B, "B", 0x86 if state == 2 else 0x87)
        put(a+0x2C, "BB", 0, 0)
        put(a+0x34, "B", 255)
        put(b+20, "III", 1, 2, 3)
        put(a+20, "III", 4, 5, 6)
        put(a+32, "III", 7, 8, 9)
        run(0x151B3184, a)
        assert calls == ([a] if state else [])
        assert get(a+20, "III") == ((4, 5, 6) if state else (1, 2, 3))
        assert get(a+32, "III") == (0, 0x453B8000, 0)
    return links, positions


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
    assert exercise(*reference) == exercise(*linked) == (9216, 1728)
    print("129 words, four relocations, 9216 link cases, 1728 positions and three dispatcher cases per image")
