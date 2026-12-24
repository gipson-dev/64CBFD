#!/usr/bin/env python3
"""Check the unpatched phase ribbon directly and through draw slot 1."""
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

ENTRY, DRAW, ALLOC = 0x1514803C, 0x15147C4C, 0x10003C40
OWNER, PAYLOAD, RING = 0x80110000, 0x80111000, 0x80112000
VERTICES, COMMANDS, EYE = 0x80140000, 0x80150000, 0x80160000
SP, EXIT = 0x801F0000, 0x15001000
OFFSET = ENTRY - 0x15000000 + 0x2D4B0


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
            address = int(name.split("_")[1], 16)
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
    assert count == 25
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10003000, 0x1000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_write(ENTRY, code)

    def write(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, pack(fmt, *values))

    def read(addr, size):
        return bytes(cpu.mem_read(addr & 0x1FFFFFFF, size))

    def arg(index):
        if index < 4:
            return cpu.reg_read(reg.UC_MIPS_REG_A0 + index)
        addr = cpu.reg_read(reg.UC_MIPS_REG_SP) + 4 * index
        return int.from_bytes(read(addr, 4), "big")

    # Argument count and optional pointer to the shared graphics sync byte.
    setup = {0x150950D4: (10, None), 0x15142B7C: (3, None),
             0x15142C10: (6, 5), 0x15142CF0: (8, 7),
             0x1513F4E4: (3, 2), 0x15142FBC: (4, 3)}

    def call(uc, pc, size, user):
        if pc == ALLOC:
            args = tuple(arg(i) for i in range(4))
            assert args == (2 * budget, 1, 2, 1)
            calls.append((pc, *args))
            result = 0 if fail else VERTICES
        elif pc == 0x151462C8:
            result = arg(0)
        elif pc == 0x15144B34:
            calls.append((pc, arg(0)))
            result = EYE
        else:
            count, sync = setup[pc]
            args = [arg(i) for i in range(count)]
            if sync is not None:
                addr = args[sync]
                args[sync] = read(addr, 1)
                write(addr, "B", 0)
            if pc == 0x150950D4:
                assert read(args[1], 4) == pack("I", texture)
                assert args[9] == (62 if flags else 3)
            calls.append((pc, *args))
            result = arg(0) + 8
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    # Keep the original buffer, texture lookup and color routines in the path.
    def observe(uc, pc, size, user):
        if pc == 0x151D5D60:
            assert (arg(0), arg(1), arg(2), arg(4)) == (OWNER + 132, view, budget, 0)
            calls.append((pc, view, budget))
        elif pc == 0x1514306C:
            calls.append((pc, *(arg(i) for i in range(4))))
        else:
            calls.append((pc, *(arg(i) for i in range(4, 14))))

    for pc in [ALLOC, 0x151462C8, 0x15144B34, *setup]:
        write(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for pc in [0x151D5D60, 0x1514306C, 0x151441A4, 0x151442FC]:
        cpu.hook_add(UC_HOOK_CODE, observe, begin=pc, end=pc)
    write(0x800A4AC8 + 24, "II", 0x110000, 0x2200)
    write(0x800D2C9C, "I", 0x1000000)
    write(EYE, "fff", -2.5, 4.75, 11)

    for n in range(2304):
        calls = []
        capacity = 8
        count = n % capacity
        head = (n // 8) % capacity
        view = n // 64 % 4
        fail = n % 19 == 0
        cached = n // 256 % 2
        existing = n % 5 == 0 and not fail
        flags = 128 if n % 3 else 0
        kind = n % 11
        texture = 0x80180000 + 256 * kind
        budget = (capacity - 1) * 32
        write(OWNER + 37, "B", capacity)
        write(OWNER + 44, "BBB", count, head, (head + count) % capacity)
        write(OWNER + 49, "B", 1)
        write(OWNER + 132, "IIII", 0, 0, 0, 0)
        write(OWNER + 132 + view * 4, "I", VERTICES if existing else 0)
        write(OWNER + 148, "II", RING, PAYLOAD)
        write(0x800BE9C0, "B", n // 512 % 2)
        write(0x80091564 + 4 * kind, "I", texture)
        write(0x800915A4, "I", 0)
        write(0x800DD1B0, "I", texture if cached else 0)
        write(PAYLOAD, "f", (n % 17) * 0.625)
        write(PAYLOAD + 24, "BBBB", flags, kind, n % 256, (n * 7) % 256)
        write(PAYLOAD + 40, "IIII", 8, 0x11112222, 0x33334444, 3)
        modes = (n % 3, (n // 7) % 4) if n < 2048 else (n & 255, 255 - (n & 255))
        write(PAYLOAD + 59, "BIIBB", 78, 16, 64, *modes)
        for j in range(capacity):
            k = 0 if n % 7 == 0 else j
            write(RING + j * 20, "ffffH", 2.25 * k - 9, -7.5 * k + n % 11,
                  31 - k * k, 0, (n + 9137 * j) & 65535)
        cpu.mem_write(VERTICES & 0x1FFFFFFF, b"\xa5" * (2 * budget + 32))
        cpu.mem_write(COMMANDS & 0x1FFFFFFF, b"\x5a" * 256)
        indirect = n >= 1024
        pair = (COMMANDS, OWNER) if indirect else (OWNER, COMMANDS)
        for i, value in enumerate((*pair, view)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(DRAW if indirect else ENTRY, EXIT, count=25000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert read(VERTICES, budget) == b"\xa5" * budget
        assert read(VERTICES + 2 * budget, 32) == b"\xa5" * 32
        end = cpu.reg_read(reg.UC_MIPS_REG_V0)
        length = 0 if fail or count < 2 else 48 - 8 * cached + 24 * (count - 1)
        assert end == COMMANDS + length, n
        yield (calls, end, read(VERTICES, budget * 2), read(COMMANDS, 256),
               read(0x800DD1B0, 4), read(0x800915A4, 4), read(OWNER + 132, 16))


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    assert image[0x22ED68:0x22ED6C] == pack("I", ENTRY)
    raw = compile_raw(GAME / "src/game/generated_175250.c", "func_1514803C", 547 * 4)
    expected = execute(image, image[OFFSET:OFFSET + 546 * 4])
    for n, (retail, candidate) in enumerate(zip(expected, execute(image, raw), strict=True)):
        assert retail == candidate, n
    print(f"Draw slot 1 passed {n + 1} retail comparisons before word patches.")
