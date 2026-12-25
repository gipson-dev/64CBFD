#!/usr/bin/env python3
"""Check actor classification and status text against retail and linked images."""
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
    "build/src/game/generated_215960.c.o": [("func_151E84B0", 368, 27)],
    "build/src/game/generated_185560.c.o": [("func_151592B8", 184, 2)],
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

    put(0x8B040, "H", 0x12FE)
    for mode in (0, 1, 255):
        for code in (0x12, 0xFE, 0x112, 0):
            for flag in (0, 128):
                for motion in (0., -0., -2.5):
                    put(a+0x84, "H", code)
                    put(a+0xAD, "B", flag)
                    put(a+0x28, "f", motion)
                    special = mode == 0 and code in (0x12, 0xFE)
                    expected = 3 if special else 2 if flag else 1 if motion else 4
                    assert run(0x151592B8, a, mode) == expected

    setup, screen, color, draw = 0x151ED1E0, 0x15001040, 0x1504332C, 0x15042D94
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        assert get(0x3C8E0, "I") == (0x09000001,)
        if pc in (setup, screen):
            assert args[0] == (a if pc == setup else a+8)
            uc.reg_write(reg.UC_MIPS_REG_V0, args[0]+8)
        elif pc == color:
            assert args == (255,)*4
        else:
            assert args == (148, 200, 129, c+index)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (setup, screen, color, draw):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    put(0xE0BD8, "I", b)
    for i in range(52):
        put(b+i*4, "I", c+i)
    for enabled in (0, 1):
        put(0x300, "I", enabled)
        for active in (0, 1):
            put(0xE0B94, "B", active)
            put(0x8FFF4+active*4, "I", screen if active else 0)
            for gate, level in ((0, 2), (1, -1), (1, 1), (1, 2)):
                put(0xBE616, "B", gate)
                put(0x8FD90, "b", level)
                slow = gate and level >= 2
                for frame in (0, 1, 2, 15, 16):
                    put(0xBE740, "B", frame)
                    for status in (-1, 0, 1, 2):
                        put(0xE0BD3, "b", status)
                        calls.clear()
                        index = {1: 50, 2: 21}.get(status, 0)
                        show = enabled and index and frame % (16 if slow else 2) == 0
                        index += int(slow)
                        assert run(0x151E84B0, a) == a+8+8*active
                        assert calls == [setup]+[screen]*active+([color, draw] if show else [])
                        assert get(0x3C8E0, "I") == (0,)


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
    print("138 raw words, 29 relocations, 392 guest cases per image")
