#!/usr/bin/env python3
"""Check actor image output, sine streams and ride controller selection."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1B1600.c.o": [("func_15184FA4", 1200, 27)],
    "build/src/game/generated_1EF500.c.o": [("func_151C4820", 656, 11)],
    "build/src/game/generated_EB020.c.o": [("func_150BDB70", 796, 20)],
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

    sys.path.insert(0, str(HERE.parent))
    from dataclasses import replace
    from tools.tests.game_sine_particle_stream_151c4820_guest import Machine, ref
    words = list(struct.unpack_from(">164I", text, 0x1C4820))
    streams = 0
    for case in ref.cases():
        for phase in (0, 8):
            item = replace(case, phase=phase)
            expected, calls, obs = ref.reference(ref.fixture(item), item)
            m = Machine(words, ref.fixture(item), item).run()
            assert ref.public(m.memory) == ref.public(expected)
            assert m.calls == calls and m.observations == obs
            assert m.r[29] == ref.STACK + phase
            streams += 1

    players = 0xCC2D0
    def mock(uc, pc, size, unused):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        calls.append((pc, args))
        result = 0
        if pc == 0x15072208:
            put(0xCC268, "I", 6)
            result = query
        elif pc == 0x1506196C:
            result = 77
        elif pc == 0x1502CCFC:
            assert args == (a+56, 0, 3, c)
            assert get((uc.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff)+16, "I")[0] == 77
            result = args[0]
        elif pc in (0x1501A680, 0x1501A490, 0x1510B7B4):
            result = args[0]
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    update, animate, probe, attach = 0x15052590, 0x15052F9C, 0x15072208, 0x1505327C
    render = [0x1506196C, 0x1502CCFC, 0x1501A680, 0x1501A490, 0x1510B7B4]
    for addr in [update, animate, probe, attach] + render:
        cpu.hook_add(UC_HOOK_CODE, mock, begin=addr, end=addr)
    for flag, base in itertools.product((0, 255), range(4)):
        calls = []
        put(players+0x127, "B", flag)
        put(players+0x1C8, "B", base)
        put(players+0x1D4, "I", c)
        put(players+0x123, "B", 0)
        put(0xBE9C0, "B", 0)
        level = base + (flag == 255)
        end = run(0x15184FA4, a, 0, 0, 3)
        assert [p for p, _ in calls] == render
        assert get(players+0x123, "B") == (1,)
        assert end == a + 8 * (35 if level == 0 else 24 if level == 1 else 10), (level, end-a)
        if level < 2:
            assert get(end-16, "II") == (0xE7000000, 0)
    rides = 0
    for kind, mode, query, turn in itertools.product((0, 35), range(3), (0, c), (-60, 180, 181, 359)):
        calls = []
        cpu.mem_write(a, bytes(0x32C))
        cpu.mem_write(players, bytes(3*0x32C))
        cpu.mem_write(b, bytes(0x400))
        idle, joint = (10, 1) if kind else (1, 3)
        put(a+4, "B", kind)
        put(a+0x232, "B", idle+mode)
        put(a+0x2E4, "i", -81)
        put(0xBE616, "B", 1)
        put(0xD18A0, "H", 0)
        put(0xCC268, "I", 1)
        put(players+0x32C+0x127, "B", 255)
        put(players+2*0x32C+0x31C, "I", b+512)
        put(b+512+0x19E, "H", 17)
        if mode == 2:
            put(a+0x13C, "B", 100)
            put(players+0x318, "II", c, b)
            put(c+0x23D, "B", 3)
            put(b+0x197, "B", 1)
            put(b+0x16C, "ff", 15, turn)
            put(0x9FFF0, "f", 2)
        run(0x150BDB70, a)
        expected = [[update, probe] + ([] if query else [attach]), [update, animate], [update]][mode]
        assert [p for p, _ in calls] == expected and all(x[0] == a for _, x in calls)
        if mode == 2:
            assert get(a+0x76, "H") == get(a+0x7A, "H") == (30,)
            assert get(a+0x2FC, "B") == (8,) and get(a+0x66, "B") == (32,)
            assert get(a+0x2E4, "ii") == ((turn-360 if turn>180 else turn)*10, 1)
        else:
            assert get(a+0x2E4, "ii") == (-70, 0)
            if mode == 1:
                assert calls[-1][1][2:] == (joint, 4)
            elif not query:
                assert get(a+0x124, "B") == (2,)
                assert get(b+512+0x24, "H") == (600,)
                assert get(b+512+0x19E, "H") == (0,)
        rides += 1
    print(streams, "particle streams, 8 images,", rides, "rides")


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
    print("663 words, 58 relocations")
