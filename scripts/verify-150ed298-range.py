#!/usr/bin/env python3
"""Verify the projectile range error through the three US caller JALs."""
import argparse
import csv
import itertools
from pathlib import Path
import struct
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
BASE, OFFSET, SIZE = 0x150ED298, 0x11A748, 736
SITES = (0x150EE34C, 0x150EE728, 0x150EEB60)
ACTOR, JOINTS, STACK = 0x80130000, 0x80140000, 0x801F0000
MATH = ("func_150484A0", "cosf", "sinf", "func_15048408")
CALLS = ["guMtxL2F", "func_150A7960", *MATH]
POOL = 0x2275E0 + 0x800A1590 - 0x80082B20


def pack(fmt, *args):
    return struct.pack(">" + fmt, *args)


def bits(value):
    return int.from_bytes(pack("f", value), "big")


def bind(obj, image):
    text, functions, refs = parse_object(obj)
    fn = functions["func_150ED298"]
    start = fn["value"]
    code = bytearray(text[start:start + fn["size"]])
    with (GAME / "progress.csv").open() as stream:
        addresses = {r["function"]: int(r["offset"]) for r in csv.DictReader(stream)
                     if r["function"] in CALLS}
    calls, data = [], []
    for off in range(0, len(code), 4):
        for kind, name in refs.get(start + off, []):
            word = int.from_bytes(code[off:off+4], "big")
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                calls.append(name)
                word |= (addresses[name] >> 2) & 0x3FFFFFF
            else:
                assert not word & 65535
                address = int(name.removeprefix("D_"), 16)
                data.append((address, kind))
                word |= {"R_MIPS_HI16": (address + 32768) >> 16, "R_MIPS_LO16": address & 65535}[kind]
            code[off:off+4] = pack("I", word)
    assert calls == CALLS
    assert data == list(itertools.product(range(0x800A1590, 0x800A15AC, 4), ("R_MIPS_HI16", "R_MIPS_LO16")))
    assert image[POOL:POOL+28] == pack("7f", 57.2957763671875, 5000, 0.01745329238474369,
                                      148.25, 148.25, 0.006745362654328346, 57.2957763671875)
    return bytes(code), addresses


def cases():
    # Without joints, exercise the first caller's adjustable pitch and offset.
    # The two later sites supply zero for both. All sites can use joint 3.
    for site in SITES:
        pitches = (-90, -45, -1, 0, 1, 15, 30, 45, 75, 90) if site == SITES[0] else (0,)
        origins = [(p, None) for p in pitches]
        origins += [(0, axis) for axis in [(0, 0, 1), (0, 1, 0), (0, -1, 0),
                                          (0.5, 0.25, 0.5), (0.25, -0.75, 0.5)]]
        for (pitch, axis), height, radius in itertools.product(
                origins, (-500, -1, 0, 1, 250, 1000, 4395.6125, 5000), (0, 99, 100, 1500)):
            offset = 20 if site == SITES[0] and radius == 1500 else 0
            yield site, pitch, axis, (radius*0.6, height, radius*0.8), offset


def matrix(axis, origin):
    values = [1, 0, 0, 0, 0, 1, 0, 0, *axis, 0, *origin, 1]
    fixed = [int(x*65536) for x in values]
    return pack("16h", *(x >> 16 for x in fixed)) + pack("16H", *(x & 65535 for x in fixed))


def execute(image, routine, addresses):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, image[0x1000:0x2D4B0])
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    assert len(routine) <= SIZE and len(routine) % 4 == 0
    cpu.mem_write(BASE, routine + pack("I", 13)*((SIZE-len(routine))//4))
    trace, inputs = [], []

    def arguments(machine, pc, size, name):
        inputs.append((name, machine.reg_read(reg.UC_MIPS_REG_F12),
                       machine.reg_read(reg.UC_MIPS_REG_F14) if name == MATH[0] else 0))

    for name in MATH:
        cpu.hook_add(UC_HOOK_CODE, arguments, name, addresses[name], addresses[name])

    def capture(machine, pc, size, name):
        trace.append((name, machine.reg_read(reg.UC_MIPS_REG_F0)))

    for i in range(0, len(routine), 4):
        word, = struct.unpack_from(">I", routine, i)
        for name in MATH:
            if word == 0x0C000000 | ((addresses[name] >> 2) & 0x3FFFFFF):
                cpu.hook_add(UC_HOOK_CODE, capture, name, BASE+i+8, BASE+i+8)

    def write(ptr, data):
        cpu.mem_write(ptr & 0x1FFFFFFF, data)

    def read(ptr, length):
        return bytes(cpu.mem_read(ptr & 0x1FFFFFFF, length))

    rows = []
    origin = (12.5, -25.0, 50.25)
    for site, pitch, axis, delta, offset in cases():
        trace.clear()
        inputs.clear()
        actor = bytearray(0x340)
        actor[20:32] = pack("3f", *((0, 0, 0) if axis else origin))
        actor[0x1D4:0x1D8] = pack("I", JOINTS if axis else 0)
        write(ACTOR, bytes(actor))
        transform = matrix(axis or (0, 0, 1), origin)
        write(JOINTS+192, transform)
        write(STACK-1024, b"\xA5"*1088)
        x, y, z = [a+b for a, b in zip(origin, delta)]
        write(STACK+16, pack("f", z))
        for i, arg in enumerate((ACTOR, bits(pitch), bits(x), bits(y))):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        # The first delay slot stores f8. Both later slots store f4 or f6.
        cpu.reg_write(reg.UC_MIPS_REG_F0 + (8, 4, 6)[SITES.index(site)], bits(offset))
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.emu_start(site, site+8, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        assert read(STACK+16, 8) == pack("ff", z, offset)
        assert read(ACTOR, len(actor)) == actor and read(JOINTS+192, 64) == transform
        assert read(STACK-1024, 32) == read(STACK+24, 32) == b"\xA5"*32
        assert [name for name, value in trace if name != MATH[-1]] == list(MATH[0 if axis else 1:3])
        rows.append((cpu.reg_read(reg.UC_MIPS_REG_F0), tuple(trace), tuple(inputs)))
    return rows


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--controls", action="store_true", help="Require four mutated builds to diverge")
    args = parser.parse_args()
    image = (GAME / "conker.us.bin").read_bytes()
    jal = pack("I", 0x0C000000 | ((BASE >> 2) & 0x3FFFFFF))
    assert tuple(0x15000000+i-0x2D4B0 for i in range(0x2D4B0, 0x2275E0, 4)
                 if image[i:i+4] == jal) == SITES
    assert pack("I", BASE) not in image
    retail = image[OFFSET:OFFSET+SIZE]
    assert (GAME / "build/conker.us.bin").read_bytes()[OFFSET:OFFSET+SIZE] == retail
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        source = (GAME / "src/game/generated_11A680.c").read_text()
        obj, diagnostics = compile_owner(ROOT, Path(temp), source, "range")
        if diagnostics:
            sys.stderr.write(diagnostics)
        code, addresses = bind(obj, image)
    expected = execute(image, retail, addresses)
    actual = execute(image, code, addresses)
    for case, result, reference in zip(cases(), actual, expected):
        assert result == reference, (case, result, reference)
    assert len(actual) == len(expected) == 864
    print(len(actual), "cases passed through all three caller sites,", len(code)//4, "raw words")
    if args.controls:
        start = source.index("f32 func_150ED298(struct127 *actor")
        end = source.index("\n}", start) + 2
        body = source[start:end]
        for old, new in [("other > time", "other < time"), ("range = 100.0f", "range = 99.0f"),
                         ("1000.0f", "500.0f"), ("0xC0", "0x80")]:
            assert body.count(old) == 1
            mutation = source[:start] + body.replace(old, new) + source[end:]
            with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
                obj, _ = compile_owner(ROOT, Path(temp), mutation, "control")
                changed, symbols = bind(obj, image)
            assert changed != code and symbols == addresses
            results = execute(image, changed, symbols)
            differences = sum(a != b for a, b in zip(results, expected))
            assert differences > 0, old
            print("Rejected", old, "in", differences, "cases")


if __name__ == "__main__":
    main()
