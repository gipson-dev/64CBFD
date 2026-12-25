#!/usr/bin/env python3
"""Check record values and player interaction requests."""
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
    "build/src/game/generated_B3020.c.o": [("func_15088218", 88, 2)],
    "build/src/game_83300.c.o": [("func_150597FC", 460, 11)],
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

    for target, sites in [(0x15088218, [0xCB9A0]), (0x150597FC, [0x7FB94, 0xDF004])]:
        opcode = 0x0C000000 | ((target >> 2) & 0x3FFFFFF)
        import re
        assert [m.start()+0x2D4B0 for m in re.finditer(re.escape(struct.pack(">I", opcode)), text)
                if m.start() % 4 == 0] == sites
    put(0x872A0, "I", 0)
    assert run(0x15088218, 0xFFFFFFFF) == 0
    put(0x872A0, "I", c)
    values = []
    for index, whole, fraction in itertools.product(
            (0, 1, 25), (-32768, -13, 0, 17, 32767),
            (-134217728., -4.125, -.1, 0., .1, 9.875, 134217720.)):
        put(c+index*132+8, "f", fraction)
        put(c+index*132+36, "h", whole)
        result = run(0x15088218, index)
        assert result == (int(fraction*16)+whole*16) & 0xFFFFFFFF
        values.append((index, whole, fraction, result))

    players = 0xCC2D0
    calls = []

    def submit(machine, pc, size, arg):
        assert machine.reg_read(reg.UC_MIPS_REG_A0) == a
        slot = machine.reg_read(reg.UC_MIPS_REG_A1)
        calls.append(slot)
        assert slot == index
        assert get(p+0x13C, "B") == ((tag+100) % 256,)
        assert get(p+0x3C, "I") == (0,)
        assert get(b+24, "H") == (0,)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, submit, begin=0x1505959C, end=0x1505959C)
    interactions = []
    for index, gate, tag in itertools.product(range(26), range(22), (0, 155, 156, 255)):
        calls.clear()
        p = players+812*index
        cpu.mem_write(players, bytes(812*26))
        cpu.mem_write(a, bytes(812))
        cpu.mem_write(b, bytes(428))
        put(0x8FD8C, "B", 26 if gate != 18 else index)
        put(0xCC268, "I", 0 if gate == 17 else 0x3FFFFFF)
        put(0xC3E78, "B", tag)
        put(p, "I", 0x10001 if gate == 13 else 1)
        put(p+0x31C, "I", b)
        put(p+0x1CA, "B", gate != 2)
        put(p+0x3C, "f", 2.)
        put(p+0x13C, "B", gate == 11)
        put(p+0x89, "B", gate == 12)
        put(p+0x104, "B", gate == 14)
        put(p+0x127, "BB", 255 if gate == 15 else 0, gate in (9, 21))
        put(p+0x28, "f", -1. if gate == 6 else -0.)
        put(b+24, "H", 0x1234)
        put(b+0x27, "B", gate == 1)
        put(b+0x19B, "B", gate == 8)
        put(a+4, "B", {9: 0xA9, 10: 0xA8, 19: 0x57, 20: 0xA9, 21: 0xA8}.get(gate, 0x10))
        put(a+0x104, "B", gate not in (4, 16, 19))
        put(a+0x13D, "B", gate == 3)
        put(a+0x25C, "I", 0 if gate == 7 else 0x1008 if gate == 16 else 8)
        put(a+0x28, "f", 1. if gate == 5 else 0.)
        run(0x150597FC, a)
        accepted = gate in (0, 16, 19, 20, 21)
        assert calls == ([index] if accepted else []), (index, gate, calls)
        if not accepted:
            assert get(p+0x13C, "B")[0] == int(gate == 11)
            assert get(p+0x3C, "f") == (2.,) and get(b+24, "H") == (0x1234,)
        interactions.append((index, gate, tag, int(accepted)))
    return values, interactions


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
    print("137 words, 13 relocations, 106 value and 2288 interaction cases per image")
