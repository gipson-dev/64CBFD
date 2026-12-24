#!/usr/bin/env python3
"""Compare the sampled trail renderer with a private, unpatched IDO build."""
import argparse
import itertools
import math
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from collections import Counter

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.check_record_display_list_renderer_151582c8_pool import _sections
from tools.pad_generated_object import parse_object

BASE = 0x151067B8
OFFSET = 0x133C68
SIZE = 0x6C0
END = 0x151FFF00
ALLOC = 0x10003C40
EYE = 0x15144B34
SETUP = (0x15142E24, 0x15142C10, 0x15142B7C, 0x1513F4E4, 0x15142FBC)
CALLS = [0x151D5D60, EYE, 0x151061EC, *SETUP]
GLOBALS = (0x80090D70, 0x800A4AC8, 0x800D2C9C, 0x800A2418, 0x800A241C)
RECORD, CAMERA, VERTICES, LIST, STACK = 0x110000, 0x120000, 0x130000, 0x140000, 0x1F0000


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def bind(path):
    text, functions, refs = parse_object(path)
    fn = functions["func_151067B8"]
    start = fn["value"]
    code = bytearray(text[start:start + fn["size"]])
    # The two interpolation fractions precede the two thresholds in IDO's pool.
    sections, chunk = _sections(path.read_bytes())
    pool, = [chunk(section[4], section[5]) for _, name, section in sections if name == ".rodata"]
    offset = 0x2275E0 + 0x800A2418 - 0x80082B20
    literals = (ROOT / "conker/conker.us.bin").read_bytes()[offset:offset+16]
    assert pool == literals[8:] + literals[:8]
    thresholds = {8: 0x800A2418, 12: 0x800A241C}
    next_offset = 8
    calls, pairs = [], Counter()
    for i in range(0, len(code), 4):
        for kind, symbol in refs.get(start + i, []):
            word = int.from_bytes(code[i:i+4], "big")
            if symbol == ".rodata":
                if kind == "R_MIPS_HI16":
                    addr = thresholds[next_offset]
                else:
                    assert kind == "R_MIPS_LO16"
                    assert word & 0xFFFF == next_offset
                    addr = thresholds[next_offset]
                    next_offset += 4
                    word &= 0xFFFF0000
            else:
                addr = int(symbol.split("_")[1], 16)
            assert not word & 0xFFFF
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                calls.append(addr)
                word |= (addr >> 2) & 0x3FFFFFF
            else:
                pairs[kind, addr] += 1
                word |= {"R_MIPS_HI16": (addr + 0x8000) >> 16, "R_MIPS_LO16": addr & 65535}[kind]
            code[i:i+4] = pack("I", word)
    assert calls == CALLS
    assert pairs == Counter(itertools.product(("R_MIPS_HI16", "R_MIPS_LO16"), GLOBALS))
    return bytes(code)


def f32(x):
    return struct.unpack(">f", pack("f", x))[0]


def geometry(points, eye, spread, base, threshold):
    """Calculate a strip from forward-facing segment directions at both ends."""
    vertices = bytearray(b"\xA5" * (48 * len(points)))
    commands = bytearray()
    for i, center in enumerate(points):
        j = max(i, 1)
        delta = [f32(a - b) for a, b in zip(points[j], points[j-1])]
        sight = [f32(a - b) for a, b in zip(center, eye)]
        side = [f32(f32(delta[a] * sight[b]) - f32(delta[b] * sight[a]))
                for a, b in ((1, 2), (2, 0), (0, 1))]
        x, y, z = (f32(v * v) for v in side)
        length_sq = f32(f32(x + y) + z)
        scale = f32(spread / f32(math.sqrt(length_sq))) if length_sq > threshold else 0
        for edge in range(3):
            offset = i * 48 + edge * 16
            xyz = [int(f32(a + (1 - edge) * f32(b * scale))) for a, b in zip(center, side)]
            struct.pack_into(">3h", vertices, offset, *xyz)
            struct.pack_into(">2h", vertices, offset + 8, edge * 512, 0)
        if i:
            commands += pack("II", 0x0100600C, base + (i - 1) * 48)
            for tri in (0x05000206, 0x05020806, 0x0502040A, 0x05020A08):
                commands += pack("II", tri, 0)
    return vertices, commands


def evaluate(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(BASE, code)
    # Run the real double-buffer selector and variable-length point accessor.
    for addr, size in ((CALLS[0], 208), (CALLS[2], 40)):
        offset = addr - 0x15000000 + 0x2D4B0
        cpu.mem_write(addr, image[offset:offset+size])
    cpu.mem_write(0xA4AD0, pack("II", 0x1234, 0x80000000))
    cpu.mem_write(0xD2C9C, pack("I", 0x20000000))
    at = 0x2275E0 + 0xA2418 - 0x82B20
    cpu.mem_write(0xA2418, image[at:at+8])
    threshold, other = struct.unpack_from(">ff", image, at)
    assert threshold == other == f32(0.0001)

    def hook(u, addr, size, user):
        nonlocal sync
        sp = u.reg_read(reg.UC_MIPS_REG_SP)
        args = [u.reg_read(reg.UC_MIPS_REG_A0 + j) for j in range(4)]
        args += list(struct.unpack(">7I", u.mem_read(sp + 16, 28)))
        trace.append(addr)
        if addr == ALLOC:
            assert args[:4] == [2 * capacity, 1, 2, 1]
            result = 0 if mode == "failed" else VERTICES
        elif addr == EYE:
            assert args[0] == view
            result = CAMERA
        else:
            k = SETUP.index(addr)
            if k == 0:
                sync = args[9]
                assert u.mem_read(sync, 1) == b"\x01"
            expected = [
                [0x80090D70, 0, 0, 0, 0, 44, 0, 0, sync, 3],
                [17, 64, 129, 255, sync],
                [0x200005, 0x1F0600],
                [68, sync],
                [0x20082CA0, 0x80001234, sync],
            ][k]
            assert args[0] == LIST + k * 8 and args[1:1+len(expected)] == expected, (k, args)
            result = args[0] + 8
        u.reg_write(reg.UC_MIPS_REG_V0, result)
        u.reg_write(reg.UC_MIPS_REG_PC, u.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (ALLOC, EYE, *SETUP):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    cases = itertools.product((0, 1, 3, 9), range(4), (0, 1), ("failed", "fresh", "cached"),
                              (0.0, 0.75, 7.25), range(7))
    for count, (pieces, view, phase, mode, width, shape) in enumerate(cases, 1):
        trace, sync = [], None
        eye = (1.75, -3.25, 5.5) if shape == 6 else (0.0, 0.0, 0.0)
        points = []
        for i in range(pieces + 2):
            points.append([(2.0, 3.0, -5.0), (i, i*2, -i), (i, 0.0, f32(0.0099)),
                           (i, 0.0, f32(0.0101)), (i*2.25-7.5, (i%3)*4.75-3, 4.5-i),
                           (i, 0.0, f32(0.01)), (2*i-4.25, 7.0-i*i, i+0.75)][shape])
        capacity = len(points) * 48
        record = bytearray(0x88 + 52 * pieces)
        struct.pack_into(">i", record, 0x48, pieces)
        struct.pack_into(">f", record, 0x50, width)
        record[0x58:0x5C] = bytes((17, 64, 129, 255))
        struct.pack_into(">I", record, 0x84, capacity)
        slot = 0x74 + view * 4
        if mode == "cached":
            struct.pack_into(">I", record, slot, VERTICES)
        record += b"".join(pack("fff", *p) for p in points)
        cpu.mem_write(RECORD, bytes(record))
        cpu.mem_write(CAMERA, pack("fff", *eye))
        cpu.mem_write(0xBE9C0, bytes([phase]))
        vertices = bytearray(b"\xA5" * (capacity * 2 + 32))
        commands = bytearray(b"\xCC" * (40 * len(points) + 32))
        cpu.mem_write(VERTICES - 16, bytes(vertices))
        cpu.mem_write(LIST - 16, bytes(commands))
        sp = STACK + 8 * (view & 1)
        for key, value in ((reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, END),
                           (reg.UC_MIPS_REG_A0, LIST), (reg.UC_MIPS_REG_A1, RECORD),
                           (reg.UC_MIPS_REG_A2, view)):
            cpu.reg_write(key, value)
        saved = {reg.UC_MIPS_REG_S0 + j: 0xA0010000 + j for j in range(8)}
        for key, value in saved.items():
            cpu.reg_write(key, value)
        cpu.emu_start(BASE, END, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert all(cpu.reg_read(key) == value for key, value in saved.items())
        calls = [] if mode == "cached" else [ALLOC]
        result = LIST
        if mode != "failed":
            calls += [EYE, *SETUP]
            struct.pack_into(">I", record, slot, VERTICES)
            offset = 0 if phase else capacity
            v, dl = geometry(points, eye, width, VERTICES + offset, threshold)
            vertices[16+offset:16+offset+capacity] = v
            commands[56:56+len(dl)] = dl
            result += 40 + len(dl)
        assert trace == calls and cpu.reg_read(reg.UC_MIPS_REG_V0) == result, count
        assert cpu.mem_read(RECORD, len(record)) == record, count
        assert cpu.mem_read(VERTICES - 16, len(vertices)) == vertices, count
        assert cpu.mem_read(LIST - 16, len(commands)) == commands, count
    return count


def compile_candidate(mutation=None):
    """Build only the compact object, leaving the production tree untouched."""
    game = ROOT / "conker"
    source = (game / "src/game/generated_133190.c").read_text()
    start = source.index("#define TRAIL_SIDE")
    end = source.index("#undef TRAIL_SIDE", start)
    processor = [sys.executable, "-B", "../tools/asm-processor/asm_processor.py", "-O2", "-g3"]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    assembler = "mips-linux-gnu-as -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include"
    with tempfile.TemporaryDirectory(dir=game / "build") as temp:
        work = Path(temp).relative_to(game)
        src = work / "trail.c"
        pre = work / "pre.c"
        obj = work / "trail.o"
        body = source[start:end]
        if mutation:
            old, new = mutation
            assert body.count(old) == 1
            body = body.replace(old, new)
        (game / src).write_text(source[:start] + body + source[end:])
        with (game / pre).open("wb") as output:
            subprocess.run([*processor, src], cwd=game, stdout=output, check=True)
        compiler = subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, pre],
                                  cwd=game, stderr=subprocess.PIPE, text=True)
        if compiler.returncode:
            sys.stderr.write(compiler.stderr)
            compiler.check_returncode()
        if compiler.stderr and not mutation:
            print("IDO diagnostics for the full owner:", file=sys.stderr)
            sys.stderr.write(compiler.stderr)
        subprocess.run([*processor, src, "--post-process", obj, "--assembler", assembler,
                        "--asm-prelude", "include/asm_processor_prelude.inc"], cwd=game, check=True)
        return bind(game / obj)


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("object", nargs="?", type=Path, help="Override the production source with a compact IDO object")
    parser.add_argument("--controls", action="store_true", help="Check six compiled mutations of the production source")
    args = parser.parse_args()
    if args.controls and args.object:
        parser.error("--controls requires the production source")
    game = ROOT / "conker"
    image = (game / "conker.us.bin").read_bytes()
    retail = image[OFFSET:OFFSET + SIZE]
    assert image.count(pack("I", BASE)) == 1 and image[0x230C70:0x230C74] == pack("I", BASE)
    assert pack("I", 0x0C000000 | ((BASE >> 2) & 0x3FFFFFF)) not in image[0x2D4B0:0x2275E0]
    assert (game / "build/conker.us.bin").read_bytes()[OFFSET:OFFSET+SIZE] == retail
    code = bind(args.object) if args.object else compile_candidate()
    equal = sum(code[i:i+4] == retail[i:i+4] for i in range(0, SIZE, 4))
    print(len(code)//4, "candidate words,", equal, "of", SIZE//4, "match after binding", flush=True)
    for label, routine in (("retail", retail), ("candidate", code)):
        passed = evaluate(image, routine)
        assert passed == 2016
        print(label, passed, "cases passed", flush=True)
    if args.controls:
        for old, new in [
            ("> (threshold)", ">= (threshold)"),
            ("cursor - 6", "cursor - 5"),
            ("point->x - eye[0]", "point->x"),
            ("packet.spread", "packet.width"),
            ("1, 5, 4, 0", "1, 5, 3, 0"),
            ("cursor->v.tc[1] = 0", "cursor->v.tc[1] = 1"),
        ]:
            changed = compile_candidate((old, new))
            assert changed != code
            try:
                evaluate(image, changed)
            except AssertionError as error:
                print("Rejected", old, "at case", error)
            else:
                raise AssertionError("Undetected mutation of " + old)


if __name__ == "__main__":
    main()
