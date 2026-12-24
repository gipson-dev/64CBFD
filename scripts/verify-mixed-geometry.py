#!/usr/bin/env python3
"""Check the two private geometry helpers through their original MIPS call sites."""
import itertools
from pathlib import Path
import runpy
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / 'conker'
MASK = 0x150AA470
TEST = 0x150AA814
EDGE = 0x150AA778
MASK_CALLS = (0x150AA668, 0x150AAA30, 0x150AAA58, 0x150AAA80,
              0x150AAE18, 0x150AAE40, 0x150AAE68)
TEST_CALLS = (0x150AAC94, 0x150AACD8, 0x150AAD1C, 0x150AAD60,
              0x150AB07C, 0x150AB0C0, 0x150AB104, 0x150AB148)


def exercise(code, data):
    for target, sites in ((MASK, MASK_CALLS), (TEST, TEST_CALLS)):
        jal = 0x0C000000 | ((target >> 2) & 0x03FFFFFF)
        assert tuple(0x15000000 + i * 4 for i, (word,) in
                     enumerate(struct.iter_unpack(">I", code)) if word == jal) == sites

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    # Load all 32 single registers through guest instructions so odd registers
    # have the same pairing rules as the original caller.
    setup = 0x110000
    cpu.reg_write(reg.UC_MIPS_REG_A0, setup + 256)
    cpu.mem_write(setup, struct.pack(">32I", *(0xC4800000 | i << 16 | i*4 for i in range(32))))
    visits = []

    stops = {setup + 128, *(site + 8 for site in MASK_CALLS + TEST_CALLS)}

    def stop(uc, pc, size, user):
        uc.emu_stop()

    for pc in stops:
        cpu.hook_add(UC_HOOK_CODE, stop, begin=pc, end=pc)

    def trace(uc, pc, size, user):
        visits.append(pc)

    for pc in (MASK, TEST, EDGE, 0x150AA97C, 0x150AA984):
        cpu.hook_add(UC_HOOK_CODE, trace, begin=pc, end=pc)

    def call(site, registers, expected, path):
        cpu.mem_write(setup + 256, struct.pack(">32f", *registers))
        cpu.emu_start(setup, 0, count=40)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == setup + 128, hex(cpu.reg_read(reg.UC_MIPS_REG_PC))
        visits.clear()
        cpu.reg_write(reg.UC_MIPS_REG_V0, 0xBAD)
        cpu.reg_write(reg.UC_MIPS_REG_T9, 0)
        cpu.emu_start(site, 0, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site + 8
        assert visits == path, (hex(site), visits, path)
        result = cpu.reg_read(reg.UC_MIPS_REG_V0)
        assert result == expected, (hex(site), registers, expected, result)
        if site in TEST_CALLS:
            assert cpu.reg_read(reg.UC_MIPS_REG_T9) == site + 8

    count = 0
    for site in MASK_CALLS:
        for point in itertools.product((-3, -2, 0, 2, 3), repeat=3):
            f = [0.0]*32
            f[:3] = [2]*3
            f[3:6] = point
            # The first caller adds f11 to f5. The others move one vertex Z.
            for z in (25, 28, 31):
                f[z] = point[2]
            expected = sum((1 if v > 2 else 2 if v < -2 else 0) << (2*i)
                           for i, v in enumerate(point))
            call(site, f, expected, [MASK])
            count += 1

    # Axis-aligned right triangles make the signed edge test independent of
    # the production implementation. Exclude points exactly on an edge.
    tests = 0
    for site in TEST_CALLS:
        word, = struct.unpack_from(">I", code, site + 4 - 0x15000000)
        assert word in (0, 0x46002947, 0x46002107)
        for axis, reverse in itertools.product(range(3), (False, True)):
            def rotate(x, y, z):
                xyz = [x, y, z]
                return xyz[axis:] + xyz[:axis]

            vertices = [rotate(0, 0, 0), rotate(8, 0, 0), rotate(0, 8, 0)]
            if reverse:
                vertices.reverse()
            for x, y, z in ((2, 2, 0), (6, 6, 0), (2, 2, 0.004), (2, 2, 0.006),
                            (-1, 2, 0), (2, 9, 0), (2, 2, -0.006)):
                f = [0.0]*32
                f[3:6] = rotate(x, y, z)
                if word:
                    index = (word >> 6) & 31
                    f[index] = -f[index]
                f[23:32] = sum(vertices, [])
                clipped = x < 0 or y > 8 or abs(z) > 0.005
                reject = int(clipped or x + y > 8)
                path = [TEST] + ([] if clipped else [EDGE]*3)
                call(site, f, reject, path + [0x150AA984 if reject else 0x150AA97C])
                tests += 1
    return count, tests


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        assert exercise(*pair) == (875, 336)
    print("875 mask and 336 triangle cases per image across 15 call sites")
