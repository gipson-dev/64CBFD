#!/usr/bin/env python3
"""Check three direct Game matches against both Game images."""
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
    "build/src/game/generated_1A89B0.c.o": [("func_1517D578", 132, 4)],
    "build/src/game_C8950.c.o": [("func_1509C120", 264, 12)],
    "build/src/game/generated_1C2C60.c.o": [("func_1519C910", 56, 0)],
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

    put(0x180010, "3I", 0x12345, 0xFFFC, 0x1FE)
    for index in (0, 1, 2, 3, 255):
        put(0x8CEB0, "B", index)
        cpu.mem_write(0xDDD28, bytes(48))
        run(0x1517D578, 0xFFFD, 4, 42, 0x3FC00000)
        assert get(0x8CEB0, "B") == (index + (index < 3),)
        if index < 3:
            assert get(0xDDD28 + 16*index, "hhhBxhhf") == (-3, 4, 42, 254, 0x2345, -4, 1.5)
        else:
            assert cpu.mem_read(0xDDD28, 48) == bytes(48)

    put(a+0x98, "I", b)
    put(b, "I", c)
    put(c+0x84, "H", 0xFFFF)
    for first, second in ((65535, 0), (0, 65535), (0xFFFFFFFF, 0), (1, 2)):
        put(b+0x158, "II", first, second)
        assert run(0x1519C910, a) == (65535 in (first, second))

    def callback(uc, pc, size, _):
        x, y, z, w = (uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        result = 0
        if pc == 0x150ADA20:
            result = rolls.pop(0)
        elif pc == 0x10003C40:
            assert (x, y, z, w) == (27, 255, 2, 0)
            result = b + 32*len(blocks)
            blocks.append(result)
        elif pc == 0x10004074:
            freed.append(x)
        else:
            assert (x, y, z) == (a, blocks[-1], 27)
            uc.mem_write(y, bytes(uc.mem_read(x, z)))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x150ADA20, 0x10003C40, 0x10004074, 0x10023A10):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)

    for index in range(4):
        for old, replace in ((0, True), (a, False), (a, True)):
            blocks, freed = [], []
            rolls = [index] + ([4 if replace else 0] if old else [])
            put(0xD2E4C, "I", old)
            cpu.mem_write(a, bytes(range(27)))
            cpu.mem_write(b, bytes(128))
            run(0x1509C120)
            assert not rolls
            assert len(blocks) == (index + 1 if replace else 0)
            assert freed == blocks[:-1] + ([a] if old and replace else [])
            assert get(0xD2E4C, "I") == (blocks[-1] if replace else old,)
            if old and replace:
                assert cpu.mem_read(blocks[-1], 28) == bytes(range(27)) + bytes(1)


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
    print("113 raw words, 16 relocations, 21 guest cases per image")
