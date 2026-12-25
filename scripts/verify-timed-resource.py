#!/usr/bin/env python3
"""Check both timed resource registrations and the four callback slots."""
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

TARGETS = {
    "build/src/game_168A90.c.o": [("func_1513B798", 164, 5)],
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

    for table in (0x8C008, 0x8C5B8):
        assert get(table, "III") == (0x1513B798, 0, 0x1513B83C)
    callbacks = get(0x89C18, "IIII")
    assert callbacks == (0x15108AB4, 0x15108C38, 0x1513BEB0, 0x150F2480)
    release = 0x1516972C
    events = []

    def service(machine, pc, size, unused):
        assert machine.reg_read(reg.UC_MIPS_REG_A0) == a
        assert get(a + 20, "h")[0] == after
        events.append(pc)
        if pc != release:
            put(a + 24, "I", 0xABCD)
            machine.reg_write(reg.UC_MIPS_REG_V0, answer)
            machine.reg_write(reg.UC_MIPS_REG_V1, 0xDEADBEEF)
            machine.reg_write(reg.UC_MIPS_REG_A0, 0)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (*callbacks, release):
        cpu.hook_add(UC_HOOK_CODE, service, begin=pc, end=pc)
    count = 0
    for flags, index, timer, ticks, answer in itertools.product(
            (0, 1, 254, 255), range(-1, 4), (-32768, -1, 0, 1, 5, 32767),
            (0, 1, 5, 32767), (0, 1, 0xFFFFFFFF)):
        events.clear()
        put(a + 16, "BBHhHI", flags, index & 255, 7, timer, 8, 0)
        put(0xBE9E4, "I", ticks)
        after = ((timer - ticks + 32768) % 65536 - 32768) if flags & 1 else timer
        expired = bool(flags & 1 and after < 0)
        called = not expired and index != -1
        run(0x1513B798, a)
        expected = [callbacks[index]] if called else []
        if expired or (called and answer == 0):
            expected.append(release)
        assert events == expected
        assert get(a + 16, "BBHhHI") == (flags, index & 255, 7, after, 8, 0xABCD if called else 0)
        count += 1
    print(count, "timed resource cases")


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
    print("41 instructions, 5 relocations")
