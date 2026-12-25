#!/usr/bin/env python3
"""Check two view matches against both Game images."""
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
    "build/src/game_45B80.c.o": [("func_150195A0", 860, 42)],
    "build/src/game/generated_14D110.c.o": [("func_151218C4", 264, 2)],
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
    command, cleanup, hidden = 0x1506160C, 0x151C9ED4, 0x1517EFAC
    viewport = [0x1510B7B4, 0x1515D6D0, 0x1510B958, 0x1501A490]
    actors, capture, rows = 0x151135C4, 0x151D6778, 0x151674F8
    scene = [rows, rows, 0x15186794, 0x1501A490, 0x1502BAD0, 0x15035FE8]
    layers = [0x15018E88, actors, 0x15018F08]
    tail = [0x15188D00, 0x15188D00, 0x1502BAD0, rows, rows]

    def callback(uc, pc, size, _):
        calls.append(pc)
        args = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        if pc == command:
            assert args == [c, 2, 255, 32]
            assert get(0x180000-40+16, "I") == (17,)
        elif pc == cleanup:
            assert args[0] == a and get(a+0x84C, "B") == (1,)
        elif pc == hidden:
            assert args[0] == 1
            uc.reg_write(reg.UC_MIPS_REG_V0, int(gate == 3))
        else:
            uc.reg_write(reg.UC_MIPS_REG_V0, args[0])
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in set([command, cleanup, hidden, capture]+viewport+scene+layers+tail):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    put(0xDBFF0, "I", b)
    put(0xBE628, "I", c)
    put(0xBE9C0, "B", 1)
    for gate, multi, flag in [(i, 0, 0) for i in range(5)] + [(0, 1, 1)]:
        calls.clear()
        put(0xBEAC0, "B", gate == 1)
        put(0x84480, "H", gate == 2)
        put(0xD18A0, "H", 2 if gate == 4 else 0)
        put(0x82FA0, "i", multi)
        put(0xBE575, "B", 2 if multi else 0)
        put(b+0x9A0+0x5F0, "I", flag)
        cpu.mem_write(a, bytes(24))
        result = run(0x150195A0, a, 1)
        if gate:
            assert result == a and calls == ([] if gate <= 2 else [hidden])
            assert get(a, "I") == (0,)
            continue
        expected = [hidden] + viewport*multi + [actors] + [capture]*multi + scene
        assert calls == expected + (layers if flag else layers[::-1]) + tail, calls
        assert result == a+8+8*multi
        if multi:
            assert get(a, "2I") == (0xDC080008, c+0x1D0)
        assert get(a+8*multi, "2I") == (0xDA380003, 0x80089470)

    for blocked, kind, mode, pending in [(1, 64, 15, 1), (0, 64, 15, 1),
                                          (0, 64, 0, 0), (0, 7, 15, 0)]:
        calls.clear()
        cpu.mem_write(a, bytes([0x55])*0xA00)
        put(a+0x36C, "I", b)
        put(b, "H", blocked*16)
        put(a+0x34, "i", kind)
        put(a+0x6FC, "i", mode)
        put(a+0x3D0, "2I", c, c)
        put(a+0x76C, "f", -12.75)
        put(a+0x84C, "B", pending)
        put(a+0x23D, "B", 17)
        put(c+0x198, "B", 1)
        before = cpu.mem_read(a, 0xA00)
        run(0x151218C4, a)
        if blocked:
            assert not calls and cpu.mem_read(a, 0xA00) == before
            continue
        assert calls == [command] + [cleanup]*pending
        assert get(a+0x73C, "h") == (0 if kind == 64 else 3,)
        assert get(a+0x84A, "hB") == (60, 0)
        assert get(a+0x134, "i") == (-12,)
        assert get(c+0x198, "B") == (int(kind != 64),)
        assert get(a+0x348, "f") == (100,) and get(a+0x374, "f") == (200,)
        assert get(a+0x78C, "B") == (0,)
        assert all(get(a+off, "I") == (0,) for off in (0x190, 0x198, 0x99C))
        assert get(a+0x898, "2I") == ((0, 0) if kind == 64 and mode == 15 else (0x55555555,)*2)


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
    print("281 raw words, 44 relocations, 10 guest cases per image")
