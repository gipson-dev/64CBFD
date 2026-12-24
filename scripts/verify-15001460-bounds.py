#!/usr/bin/env python3
"""Trace triangle bounds through all three display-list calls in func_15003668."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

BUILD, TRIANGLES, ALLOC = 0x15003668, 0x15001460, 0x10003C40
SP, STOP = 0x801F0000, 0x15000000
ARENA, RECORD, LIST, POINTS = 0x80110000, 0x80120000, 0x80130000, 0x80140000
FRAME = SP - 0x38 - 0x138
CORNERS = ((-10, 4, 33), (9, -8, 2), (7, 11, -30))


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def batch(address, opcode):
    # Load all three slots before any triangle. The 4-triangle packet packs
    # indices across two words, including a split index for the last corner.
    indices = (0, 1, 2) * 4
    if opcode == 5:
        command = pack("II", 0x05000204, 0)
    elif opcode == 6:
        command = pack("II", 0x06000204, 0x00000204)
    else:
        first = (0x10000000 | indices[6] << 10 | indices[7] << 5 | indices[8]
                 | indices[9] << 23 | indices[10] << 18 | (indices[11] & 28) << 13)
        second = sum(indices[i] << (25-5*i) for i in range(6)) | (indices[11] & 3) << 30
        command = pack("II", first, second)
    return pack("II", 0x01003006, address) + command


def run(image, prior, offset, opcode, seed):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(STOP, 0x200000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_write(STOP, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    calls = []

    def hook(cpu, pc, size, user):
        if pc == ALLOC:
            cpu.reg_write(reg.UC_MIPS_REG_V0, ARENA)
            cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))
        else:
            calls.append((cpu.reg_read(reg.UC_MIPS_REG_RA), cpu.reg_read(reg.UC_MIPS_REG_A0)))

    for pc in (ALLOC, TRIANGLES):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    # The caller saves 0x38 bytes. Each of its three calls reuses the same frame.
    # Seed only the six scratch halfwords before the parent runs.
    write(FRAME + 0x70, pack("3h", seed, seed+1, seed+2))
    write(FRAME + 0x68, pack("3h", seed+3, seed+4, seed+5))
    write(0x800DBEF0, pack("II", 1, RECORD))
    write(RECORD + 0x1C, pack("I", LIST))
    write(0x800B0E00, pack("4I", LIST+128 if prior == 1 else 0, 0, 0,
                           LIST+128 if prior == 2 else 0))
    # The object pass must clear the old segment base before resolving the list.
    write(0x800D2C2C, pack("I", 0x12340000))
    end = pack("II", 0xDF000000, 0)
    write(LIST + 128, batch(POINTS, 5) + end)
    write(LIST, batch(0x01000000 + offset, opcode) + end)
    for i, point in enumerate(CORNERS):
        write(POINTS + i*16, pack("3h", *point))
        write(offset + i*16, pack("3h", *(-v for v in point)))
    cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
    cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
    cpu.emu_start(BUILD, STOP, count=20000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
    assert calls == [(0x150036CC, LIST+128 if prior == 1 else 0),
                     (0x150036F4, LIST+128 if prior == 2 else 0), (0x150037C8, LIST)]
    count = {5: 1, 6: 2, 16: 4}[opcode]
    assert read(0x800DBE18, 12) == pack("3I", int(prior == 1), int(prior == 2), count)
    assert read(RECORD + 0x56, 4) == pack("HH", count, 0)
    start = ARENA + 24*int(bool(prior))
    refs = pack("3I", offset, offset+16, offset+32)
    assert read(start, count*12) == refs*count
    bounds = read(start + count*12, count*12)
    if offset > 0x100000:
        expected = (-9, -33, 10, 30, -11, 8)
    elif prior:
        expected = (-10, -30, 9, 33, -8, 11)
    else:
        expected = (seed, seed+2, seed+3, seed+5, seed+1, seed+4)
    assert bounds == pack("4h", *expected[:4])*count + pack("2h", *expected[4:])*count, (
        prior, offset, opcode, seed, bounds.hex())
    return bounds


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    assert retail == linked
    for image in (retail, linked):
        for opcode in (5, 6, 16):
            for prior in (0, 1, 2):
                for offset in (0x1000, 0x100000, 0x100010):
                    a, b = (run(image, prior, offset, opcode, seed) for seed in (-123, 456))
                    assert (a != b) == (not prior and offset <= 0x100000)
    # Changing the comparison from < 0x100001 to < 0x100000 must break equality.
    altered = bytearray(retail)
    index = 0x1500173C - STOP + 0x2D4B0
    assert altered[index:index+4] == pack("I", 0x34210001)
    altered[index+3] = 0
    try:
        run(bytes(altered), 0, 0x100000, 5, 456)
    except AssertionError as error:
        assert error.args and error.args[0][:4] == (0, 0x100000, 5, 456), error
    else:
        raise AssertionError("Incorrect bounds threshold passed")
    print("54 cases per image confirmed conditional scratch reuse via func_15003668")


if __name__ == "__main__":
    main()
