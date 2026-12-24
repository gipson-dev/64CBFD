#!/usr/bin/env python3
"""Check seven direct Game matches against both Game images."""
import math
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game_1944C0.c.o": [("func_1516865C", 420, 2)],
    "build/src/game/generated_E8C10.c.o": [("func_150BDB3C", 44, 0)],
    "build/src/game_BC430.c.o": [("func_1508EF80", 220, 6)],
    "build/src/game_70200.c.o": [("func_15043CA4", 232, 4)],
    "build/src/game/generated_F5800.c.o": [("func_150C851C", 228, 4)],
    "build/src/game/generated_11C2B0.c.o": [("func_150F02A0", 32, 0)],
    "build/src/game/generated_1F4650.c.o": [("func_151CD224", 144, 1)],
}


def exercise(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10000000, (GAME / "conker.us.bin").read_bytes()[:0x2D4B0])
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

    put(a + 0x98, "I", b)
    for value in (-32768, -1, 0, 24, 25, 26, 32767):
        put(a + 28, "h", value)
        put(b + 27, "B", 200)
        assert run(0x150BDB3C, a) == 1
        assert get(b + 27, "B")[0] == min(200, value * 8) & 255

    put(a + 96, "I", b)
    put(b + 8, "I", c)
    for index in range(256):
        put(b + 12, "B", index)
        ptr = c + 300 + 4 * index
        cpu.mem_write(ptr - 1, bytes([255]) * 6)
        run(0x150F02A0, a)
        assert cpu.mem_read(ptr - 1, 6) == bytes([255, 0, 0, 0, 0, 255])

    for capacity in range(1, 10):
        put(a, "4I", b, 128, 0, 12)
        put(b, "I8s", 8, b"abcdefgh")
        cpu.mem_write(c, bytes([255]) * 10)
        assert run(0x15043CA4, a, c, capacity) == 8
        expected = b"abcdefgh" if capacity >= 8 else b"abcdefgh"[:capacity - 1] + bytes(1)
        assert cpu.mem_read(c, len(expected)) == expected and get(a + 8, "I")[0] == 12
        assert run(0x15043CA4, a, c, capacity) == 0

    put(0x8CA4C, "I", b)
    put(b + 6, "2H", 8, 16)
    for flip in range(4):
        cpu.mem_write(a, bytes(168))
        put(a + 0x98, "H", flip << 7)
        put(0x180010, "I", 4)
        run(0x1516865C, a, 1, 2, 3)
        for j in range(8):
            u, v, color = get(a + 16*j + 8, "HHI")
            assert color == 0x01020304
            assert u == 8192 + 256 * ((j % 4 in (0, 3)) ^ bool(flip & 2))
            assert v == 8192 + 512 * ((j % 4 < 2) ^ bool(flip & 1))

    for angle in (-90, 0, 30, 90, 180):
        put(a, "3f", 1, 2, 3)
        put(b, "3f", -2, 1, 0)
        put(c, "3f", 0, 8, 0)
        run(0x1508EF80, a, b, struct.unpack(">I", struct.pack(">f", angle))[0], c)
        x, y, z = get(c, "3f")
        r = angle * get(0x9DC80, "f")[0]
        assert abs(x - (3 * (math.sin(r) + math.cos(r)) - 2)) < 1e-5
        assert y == 8 and abs(z - 3 * (math.cos(r) - math.sin(r))) < 1e-5

    # Model the sampler returning 1.5 and the notification and RNG callbacks.
    put(0x151CC1D4, "3I", 0x3C023FC0, 0x03E00008, 0x44820000)
    put(a + 0x88, "fff", 1, 0, 1)
    for mode, expected in ((3, 1), (4, -129.5), (5, 129.5)):
        put(a + 0x7D, "B", mode)
        put(a + 20, "f", 1)
        run(0x151CD224, a)
        assert get(a + 20, "f")[0] == expected

    put(0x150CDB6C, "2I", 0x03E00008, 0)
    put(0x150ADA20, "2I", 0x03E00008, 0x24020007)
    for intensity in (0, 1, 127, 255):
        put(0xBE4E0, "I", b)
        run(0x150C851C, intensity)
        for j in range(10):
            assert get(b + 10*j + 8, "h")[0] == (intensity * 300 >> 8) + 7


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("330 raw words, 17 relocations, 297 guest cases per image")
