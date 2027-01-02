#!/usr/bin/env python3
"""Check func_15145740 on both US images and optionally a raw IDO object."""

import argparse
import csv
import itertools
import math
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as mips


ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
TARGET = 0x15145740
# Caller JAL, delay slot, number of output vectors supplied by this caller.
SITES = [
    (0x150D8B70, 0xE7A00010, 3),
    (0x150F712C, 0xE7B00074, 1),
    (0x150FDDD0, 0xE7A40010, 2),
    (0x150FE350, 0xE7A40010, 2),
    (0x150FE898, 0xE7A40010, 3),
    (0x150FF2BC, 0xE7A40010, 3),
    (0x15199D4C, 0xE7A40010, 2),
    (0x151C08FC, 0xE7B00010, 2),
    (0x151C52B0, 0xE7B20010, 2),
    (0x151C6348, 0xE7A40010, 3),
    (0x151D5A4C, 0xE7A40010, 3),
]
SYMBOLS = {
    "func_1505A184": 0x1505A184,
    "cosf": 0x15047C00,
    "sinf": 0x15047D60,
    "D_800A56B4": 0x800A56B4,
    "D_800A56B8": 0x800A56B8,
}


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def relocated(path):
    sys.path.insert(0, str(ROOT))
    from tools.pad_generated_object import parse_object

    data, functions, relocations = parse_object(path)
    info = functions["func_15145740"]
    start, size = info["value"], info["size"]
    require(0 < size <= 564 and size % 4 == 0, "candidate exceeds the retail slot or is unaligned")
    code = bytearray(data[start:start + size])
    count = 0
    for i in range(0, size, 4):
        for kind, name in relocations.get(start + i, []):
            address = SYMBOLS[name]
            part = {
                "R_MIPS_HI16": (address + 0x8000) >> 16,
                "R_MIPS_LO16": address & 0xFFFF,
                "R_MIPS_26": (address >> 2) & 0x3FFFFFF,
            }[kind]
            word, = struct.unpack_from(">I", code, i)
            require(not word & (0x3FFFFFF if kind == "R_MIPS_26" else 0xFFFF),
                    f"unexpected addend at {i:#x}")
            struct.pack_into(">I", code, i, word | part)
            count += 1
    require(count == 13, f"expected 13 bindings, got {count}")
    return bytes(code)


def single(value):
    return struct.unpack(">f", struct.pack(">f", value))[0]


def signed(value):
    return (value + 32768) % 65536 - 32768


def expected_vectors(kind, angles, offset, outputs):
    facing, tilt, adjustment, matrix_pitch = angles
    yaw = signed(facing + (adjustment if kind == 3 else -adjustment if kind else 0))
    pitch = signed(matrix_pitch + 1024 if kind == 3 else tilt * 200)
    heading = single(yaw * single(math.pi / 32768))
    elevation = single(pitch * 360 / 65536 * single(math.pi / 180))
    axes = [elevation + math.pi / 2, elevation, single(elevation + single(offset))]
    values = []
    for angle in axes[:outputs]:
        radius = 1000 * math.sin(angle)
        values.extend((math.cos(heading) * radius, math.cos(angle) * 1000, -math.sin(heading) * radius))
    return values


def execute(image, candidate=None):
    game = image[0x2D4B0:0x2275E0]
    jal = 0x0C000000 | ((TARGET >> 2) & 0x3FFFFFF)
    sites = [(0x15000000 + i, struct.unpack_from(">I", game, i + 4)[0])
             for i in range(0, len(game), 4) if struct.unpack_from(">I", game, i)[0] == jal]
    require(sites == [(site, delay) for site, delay, _ in SITES], "caller or delay slot changed")
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, game)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    if candidate is not None:
        cpu.mem_write(TARGET, candidate.ljust(564, b"\0"))
    stack, actor, state, dest = 0x801F0000, 0x80110000, 0x80110400, 0x80110A00
    trace = []

    def record(cpu, pc, size, data):
        trace.append(pc)

    def write(ptr, fmt, value):
        cpu.mem_write(ptr & 0x1FFFFFFF, struct.pack(">" + fmt, value))

    for address in (0x1505A184, 0x15047C00, 0x15047D60):
        cpu.hook_add(UC_HOOK_CODE, record, begin=address, end=address)

    results = []
    samples = [(0, 0, 0, -1024), (65535, -128, -32768, 32767), (32767, 127, 32767, -32768),
               (60000, -20, 358, 0), (256, 69, -512, 511)]
    for site, delay, outputs in SITES:
        # No state, ordinary state, and ID 0x96 with matrix physics off or on.
        for kind, angles, offset in itertools.product(range(4), samples, [0, 1.57, -0.52]):
            facing, tilt, adjustment, matrix_pitch = angles
            write(actor + 4, "B", 150 if kind >= 2 else 3)
            write(actor + 0x7A, "H", facing)
            write(actor + 0x1D1, "b", tilt)
            write(actor + 0x31C, "I", state if kind else 0)
            write(state + 0x12, "h", adjustment)
            write(state + 0x7D, "B", int(kind == 3))
            write(state + 0x80, "h", adjustment)
            write(state + 0x82, "h", matrix_pitch)
            cpu.mem_write(dest & 0x1FFFFFFF, b"Z" * 36)
            # One caller stores the offset before its JAL. Its delay slot saves f16 elsewhere.
            write(stack + 16, "f", offset if (delay & 0xFFFF) == 0x74 else -77)
            reg = mips.UC_MIPS_REG_F0 + ((delay >> 16) & 31)
            cpu.reg_write(reg, struct.unpack(">I", struct.pack(">f", offset))[0])
            cpu.reg_write(mips.UC_MIPS_REG_SP, stack)
            cpu.reg_write(mips.UC_MIPS_REG_A0, actor)
            cpu.reg_write(mips.UC_MIPS_REG_A1, dest)
            cpu.reg_write(mips.UC_MIPS_REG_A2, dest + 12 if outputs >= 2 else 0)
            cpu.reg_write(mips.UC_MIPS_REG_A3, dest + 24 if outputs >= 3 else 0)
            trace.clear()
            cpu.emu_start(site, site + 8, count=4200)
            case = (hex(site), kind, angles, offset)
            require(cpu.reg_read(mips.UC_MIPS_REG_PC) == site + 8 and
                    cpu.reg_read(mips.UC_MIPS_REG_SP) == stack, ("return", case))
            require(trace == [0x1505A184] + [0x15047C00, 0x15047D60] * (2 * (outputs - 1)),
                    ("call sequence", case))
            data = bytes(cpu.mem_read(dest & 0x1FFFFFFF, 36))
            expected = expected_vectors(kind, angles, offset, outputs)
            require(all(abs(a - b) < 0.003 for a, b in zip(struct.unpack(">9f", data), expected)),
                    ("vector", case))
            require(data[outputs * 12:] == b"Z" * (36 - outputs * 12), ("unused output", case))
            results.append(data)
    return results


def check_installed(reference, expected):
    """The early distance insertion shifts the pitch reload by one word."""
    base = GAME / "build/src/game_16EE20.c.o"
    target = str(base.relative_to(GAME))
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and f" -o {target}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "axes.o"
        subprocess.run([*command[:-2], obj, command[-1]], cwd=GAME, check=True)
        raw = relocated(obj)
    fitted = relocated(base)
    start = TARGET - 0x15000000 + 0x2D4B0
    require(fitted == reference[start:start + 564], "fitted slot differs from retail")
    require(len(raw) == 560, "review raw layout and pitch reload offsets")
    require(raw[0x114:0x120] == fitted[0x118:0x124], "pitch reload or branch drift")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            if row["function"] == "func_15145740":
                require(not 0x114 <= int(row["offset"], 0) < 0x120, "pitch guards returned")
    require(execute(reference, raw) == expected, "installed raw output drift")
    print(f"Installed raw object passed {len(expected)} cases and pitch schedule check")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--object", type=Path, help="also compare a compact or padded MIPS object")
    parser.add_argument("--check-installed", action="store_true",
                        help="check the US compact and fitted actor axis objects")
    args = parser.parse_args()
    reference = (GAME / "conker.us.bin").read_bytes()
    expected = execute(reference)
    require(execute((GAME / "build/conker.us.bin").read_bytes()) == expected, "linked output drift")
    print(f"Retail and linked images passed {len(expected)} cases each")
    if args.check_installed:
        check_installed(reference, expected)
    if args.object:
        code = relocated(args.object)
        require(execute(reference, code) == expected, "candidate output drift")
        start = TARGET - 0x15000000 + 0x2D4B0
        retail = reference[start:start + 564]
        diff = sum(code[i:i+4] != retail[i:i+4] for i in range(0, 564, 4))
        print(f"Candidate passed {len(expected)} cases with {diff} differing or missing words")
