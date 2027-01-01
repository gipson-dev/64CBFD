#!/usr/bin/env python3
"""Compare model geometry expansion at both retail call sites."""
import csv
import itertools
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

ENTRY, SP = 0x150028BC, 0x801F0000
SITES = (0x1503D264, 0x1503DB44)
ALLOC, FREE = 0x10003C40, 0x10004074
LISTS, CMDS, BASE = 0x80110000, 0x80111000, 0x80120000
RUNS, TRIS = 0x80140000, 0x80141000


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def compile_raw(source, name, size):
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "unit.o"
        flags = """
            -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
            -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
            -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
            -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
            -O2 -g3 -mips2 -o32
        """.split()
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source.relative_to(GAME)],
                       cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)
    fn = functions[name]
    start = fn["value"]
    assert fn["size"] == size
    code = bytearray(text[start:start+size])
    count = 0
    for offset in range(0, size, 4):
        for kind, name in refs.get(start+offset, []):
            address = ALLOC if name == "allocate_memory" else int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            assert not word & 0xFFFF
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                word |= (address >> 2) & 0x3FFFFFF
            elif kind == "R_MIPS_HI16":
                word |= (address + 32768) >> 16
            else:
                assert kind == "R_MIPS_LO16"
                word |= address & 65535
            code[offset:offset+4] = pack("I", word)
            count += 1
    assert count == 15
    return bytes(code)


def fixture(seed, mode):
    # Encode a valid cache, including a partial overwrite. Build the expected
    # outputs from logical vertices independently of the packed command parser.
    commands = []
    cache = {}
    runs = []
    triangles = []
    matrix = 0
    loads = 0

    def load(slot, count, vertex):
        nonlocal loads
        commands.append(pack("II", 0x01000000 | count << 12 | (slot+count)*2,
                             0x06000038 + vertex*16))
        loads += 1
        if runs and runs[-1][0]+runs[-1][1]*16 == BASE+vertex*16 and runs[-1][2] == matrix:
            runs[-1][1] += count
        else:
            runs.append([BASE+vertex*16, count, matrix])
        for j in range(count):
            cache[slot+j] = (vertex+j)*16

    if mode == 2:
        return pack("II", 0xDF000000, 0), 0, b"", b""
    load(0, 32, 64)
    commands.append(pack("II", 0xE7000000, 0))
    load(0, 1+seed % 7, 96)
    if mode:
        matrix = 1+seed
        commands.append(pack("II", 0xDA000000, 0x03000000 | matrix*64))
    load(8, 3, 97+seed % 7)
    load(12, 4, 0)
    load(16, 2, 64)
    a, b, c, d, e, f, g, h, i, j, k, l = [(seed+t*5) % 32 for t in range(12)]
    commands.append(bytes([5, a*2, b*2, c*2, 0, 0, 0, 0]))
    triangles.extend([a, b, c])
    commands.append(bytes([6, d*2, e*2, f*2, 0, g*2, h*2, i*2]))
    triangles.extend([d, e, f, g, h, i])
    commands.append(pack("II", 0x10000000 | j << 23 | k << 18 | (l >> 2) << 15 |
                         g << 10 | h << 5 | i,
                         (l & 3) << 30 | a << 25 | b << 20 | c << 15 | d << 10 | e << 5 | f))
    triangles.extend([a, b, c, d, e, f, g, h, i, j, k, l])
    commands.append(pack("II", 0xDF000000, 0))
    ordered = sorted(runs, key=lambda run: run[0])
    return (b"".join(commands), loads, b"".join(pack("III", *run) for run in ordered),
            b"".join(pack("I", cache[x]) for x in triangles))


def exercise(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, size):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, size))

    def word(ptr):
        return int.from_bytes(read(ptr, 4), "big")

    def hook(cpu, pc, size, user):
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0+j) for j in range(4))
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP-0x148
        if pc == ALLOC:
            calls.append(args)
            result = 0 if failure == len(calls) else (RUNS if len(calls) == 1 else TRIS)
            cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        else:
            calls.append(("free", args[0]))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (ALLOC, FREE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    results = []
    for site, identity, seed, mode, failure in itertools.product(
            SITES, (0, 42, 186), range(32), range(3), range(4)):
        if mode == 2 and seed:
            continue  # The empty list has no seed-dependent indices.
        commands, loads, ranges, triangles = fixture(seed, mode)
        calls = []
        run_slot = 0x800C5C08+identity*4
        tri_slot = 0x800C6070+identity*4
        count_slot = 0x800C5EF8+identity*2
        write(0x800C4488+identity*4, pack("I", LISTS))
        write(LISTS, pack("II", CMDS, 0))
        write(CMDS, commands)
        write(0x800D19A0+identity*4, pack("I", BASE))
        write(0x800C5918+identity*2, pack("H", len(triangles)//12))
        write(run_slot, pack("I", RUNS if failure == 3 else 0))
        write(tri_slot, pack("I", 0))
        write(count_slot, pack("H", 65535))
        for ptr in (RUNS, TRIS):
            write(ptr-4, b"\xAA"*100)
        write(SP+120, pack("I", identity))
        cpu.reg_write(reg.UC_MIPS_REG_A0, identity if site == SITES[1] else 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.emu_start(site, site+8, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        status = cpu.reg_read(reg.UC_MIPS_REG_V0)
        assert status == int(failure in (1, 2))
        expected = [(loads*12, 1, 0, 2), (len(triangles), 1, 0, 2)]
        if failure == 2:
            expected.append(("free", RUNS))
        assert calls == expected[:(2, 1, 3, 0)[failure]]
        assert word(run_slot) == (0 if status else RUNS)
        assert word(tri_slot) == (0 if failure else TRIS)
        assert read(count_slot, 2) == pack("H", 65535 if failure else len(ranges)//12)
        for ptr, payload in ((RUNS, ranges), (TRIS, triangles)):
            data = b"" if failure else payload
            assert read(ptr-4, 100) == b"\xAA"*4 + data.ljust(96, b"\xAA")
        results.append((calls, status, read(RUNS, 96), read(TRIS, 96)))
    return results


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    raw = compile_raw(GAME / "src/game_2DF70.c", "func_150028BC", 417*4)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+417*4]
    assert raw == code == linked[offset:offset+417*4]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        assert not any(row["function"] == "func_150028BC" for row in csv.DictReader(ledger))
    expected = exercise(retail, code)
    assert len(expected) == 1560
    assert exercise(retail, raw) == expected
    assert exercise(linked, code) == expected
    # Perturb allocation flags, the vertex base and the matrix shift.
    for index, mask in ((55, 1), (130, 1), (210, 0x40)):
        changed = bytearray(raw)
        changed[4*index+3] ^= mask
        try:
            if exercise(retail, bytes(changed)) != expected:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(expected), "geometry cases each for retail, raw IDO and linked")


if __name__ == "__main__":
    main()
