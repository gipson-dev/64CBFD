#!/usr/bin/env python3
"""Check actor death transitions and the framebuffer task scheduler."""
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
    "build/src/game_77AD0.c.o": [("func_15053430", 452, 13)],
    "build/src/init_49E0.c.o": [("func_10004DB0", 336, 34)],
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

    services = (0x15060F28, 0x1505D2B8, 0x151669A0, 0x1507D754, 0x15055B0C,
                0x15053694, 0x150536D0, 0x10023440, 0x10024E20, 0x10024E60,
                0x10004F00, 0x10004FE0)
    calls = []

    def hook(machine, pc, size, arg):
        calls.append(services.index(pc) + 1)
        args = [machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        value = 0
        if pc == 0x151669A0:
            assert args == [0xFFFFFFFD, 51, 7, 0x3F000000]
            assert get((machine.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFFFF) + 16, "II") == (255, 0)
        elif pc >= 0x15000000:
            assert args[0] == a
            if pc in (0x15060F28, 0x1505D2B8, 0x15055B0C):
                assert args[1] == {0x15060F28: 1, 0x1505D2B8: 9, 0x15055B0C: 1200}[pc]
            if pc == 0x1507D754:
                value = answer
                put(b + 0x28, "B", flags ^ 255)
        elif pc == 0x10023440:
            assert args[:3] == [0x8003B1E8, 0x8002AC50, 0]
            if empty:
                value = 0xFFFFFFFF
            else:
                put(0x2AC50, "I", a)
        elif pc in (0x10024E20, 0x10024E60):
            value = b if busy == (1 if pc == 0x10024E20 else 2) else c
        machine.reg_write(reg.UC_MIPS_REG_V0, value & 0xFFFFFFFF)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in services:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def trace():
        return sum(service << (4*i) for i, service in enumerate(calls))

    actors, tasks = [], []
    for flags, answer, counter in itertools.product(range(256), (-1, 0, 1, 2), (0, 1, 239, 240, 255)):
        identity = 255 if flags == 255 and counter == 239 else 186
        calls.clear()
        put(0xD1C90 + 4*186, "I", b)
        put(0xD2110, "I", c)
        put(a, "IB", 0, identity)
        put(a + 0x14, "fff", -3.75, 1.5, 7.25)
        put(a + 0x10E, "B", counter)
        put(a + 0x13F, "B", 255)
        put(b + 0x28, "B", flags)
        put(c + 510, "H", 0)
        result = run(0x15053430, a)
        assert result == int(identity == 255 or counter == 0 or counter >= 240)
        if not result:
            assert calls == [2]
        actors.append((identity, flags, counter, answer & 0xFFFFFFFF, result, trace(),
                       get(a, "I")[0], get(c + 510, "H")[0]))
    put(a + 16, "I", b)
    for phase, empty, busy, active, count, threshold in itertools.product(
            (0, 1, 2, 6, 255), (0, 1), range(3), (0, 1, 255), (0, 1, 254, 255), (0, 1, 255)):
        calls.clear()
        put(0x3A582, "B", phase)
        put(0x3B238, "BBB", count, threshold, active)
        run(0x10004DB0)
        blocked = bool(active and count < threshold)
        if phase == 0 and not empty:
            assert get(0x3A582, "B")[0] == (2 if busy or blocked else 0)
            assert (11 in calls) == (not busy and not blocked)
        elif phase == 2:
            assert calls == ([] if blocked else [11])
        elif phase == 6:
            assert calls == [12]
        tasks.append((phase, empty, busy, active, count, threshold, trace(),
                      get(0x3A582, "B")[0], get(0x3B239, "B")[0]))
    return actors, tasks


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
    assert exercise(*reference) == exercise(*linked)
    print("197 instructions, 47 relocations, 5120 actor and 1080 task cases per image")
