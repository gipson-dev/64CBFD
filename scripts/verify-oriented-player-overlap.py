"""Exercise both oriented overlap callbacks with the retail angle helpers."""
import itertools
from pathlib import Path
import runpy
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler

BASE, WALK, TEST, UPDATE = 0x15000000, 0x15044A28, 0x15044B78, 0x15044CE4
RECORD, PLAYER, DIMENSIONS = 0x100000, 0xCC2D0, 0x110000


def exercise(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)

    def put(addr, fmt, *values):
        cpu.mem_write(addr, struct.pack(">" + fmt, *values))

    def cosine(index):
        # Reflect the retail quarter-wave table for an unsigned byte angle.
        index &= 255
        distance = min(index, 256 - index)
        sample, = struct.unpack_from(">f", data, 0x9A220 - 0x82B20 + 4 * min(distance, 128 - distance))
        return -sample if distance > 64 else sample

    def single(x):
        return struct.unpack(">f", struct.pack(">f", x))[0]

    assert struct.unpack_from(">II", data, 0x85E80 - 0x82B20) == (TEST, UPDATE)
    put(0xCBE00, "I", RECORD)
    put(PLAYER + 0x31C, "I", DIMENSIONS)
    put(0x120000, "hhhh", 3, -5, 7, 32 * 4)
    secondary = BASE + 0x2000
    put(0x85E8C, "I", secondary)
    path = []

    def trace(machine, pc, size, user):
        path.append(pc)
        if pc == secondary:
            machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))
        else:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == RECORD

    for pc in (TEST, UPDATE, secondary):
        cpu.hook_add(UC_HOOK_CODE, trace, begin=pc, end=pc)
    count = 0
    # Both table entries run the same geometry. Entry 1 first fills the record.
    for angle, kind, (x, y, z, h, dz, dx) in itertools.product(range(256), range(2), (
            (0, 0, 0, 3, 1, 2), (0, 4, 0, 3, 1, 2), (0, -6, 0, 3, 1, 2),
            (5, 0, 0, 0, 1, 2), (0, 0, -6, 0, 1, 2), (3, 1, -4, -3, 0, -1),
            (0, 0, 0, -9, 1, 2), (1, 1, 1, 2, -32768, 32767))):
        path.clear()
        put(PLAYER + 0x14, "fff", x + 3, y - 5, z + 7)
        put(DIMENSIONS + 0x114, "hhh", h, dz, dx)
        fields = (3, -5, 7) if not kind else (0, 0, 0)
        scale = 0 if kind else 4
        fmt = ">IhhhhBBBBhhhBBII"
        initial = struct.pack(fmt, 0, -1, *fields, kind, 0, 0, 0, scale, scale, scale,
                              angle, 0, 0x120000, 0x120006)
        cpu.mem_write(RECORD, initial)
        cpu.reg_write(reg.UC_MIPS_REG_RA, BASE)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
        cpu.emu_start(WALK, BASE, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == BASE
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
        s, c = cosine(angle - 64), cosine(angle)
        rx = single(single(z * c) + single(x * s))
        rz = single(single(x * c) - single(z * s))
        half = h >> 1
        hit = abs(y + half) < 4 + half and abs(rz) < 4 + dz and abs(rx) < 4 + dx
        expected = ([UPDATE] if kind else []) + [TEST] + ([secondary] if hit else [])
        assert path == expected, (angle, kind, x, y, z, path, expected)
        assert cpu.mem_read(RECORD, 32) == struct.pack(
            fmt, 0, -1, 3, -5, 7, kind, 0, 0, 0, 4, 4, 4, angle, 0, 0x120000, 0x120006)
        count += 1
    return count


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_71820.c.o": [
        ("func_15044B78", 364, 4), ("func_15044CE4", 92, 1)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == retail
    assert exercise(*retail) == exercise(*linked) == 4096
    print("4096 oriented overlap dispatch cases per image")
