#!/usr/bin/env python3
"""Check the unpatched motion trail renderer directly and through draw slot 17."""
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

ENTRY, DRAW, COPY = 0x150D9C7C, 0x15147C4C, 0x10022EC0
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
            address = COPY if name == 'memcpy' else int(name.split("_")[1], 16)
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
    assert count == 13
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10022000, 0x1000)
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
    setup = {0x15142E24: (11, 9), 0x15142B7C: (3, None),
             0x1513F4E4: (3, 2), 0x15142FBC: (4, 3)}

    def call(uc, pc, size, user):
        if pc == COPY:
            assert arg(2) == 32
            calls.append((pc, arg(0), arg(1)))
            uc.mem_write(arg(0) & 0x1FFFFFFF, read(arg(1), 32))
            result = arg(0)
        elif pc == 0x151462C8:
            result = arg(0)  # Dispatcher's transform helper.
        elif pc == 0x151D5D60:
            assert (arg(0), arg(1), arg(2), arg(4)) == (OWNER + 132, view, budget, 0)
            calls.append((pc, view, budget))
            write(OWNER + 132 + 4 * view, "I", VERTICES)
            write(arg(3), "I", 0 if fail else VERTICES)
            return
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
            calls.append((pc, *args))
            result = arg(0) + 8
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    for pc in [COPY, 0x151462C8, 0x151D5D60, 0x15144B34, *setup]:
        write(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    write(0x800A4AC8 + 24, "II", 0x110000, 0x2200)
    write(0x800D2C9C, "I", 0x1000000)
    write(EYE, "fff", -2.5, 4.75, 11)

    for n in range(1152):
        calls = []
        capacity = 8 if n < 1024 else 50
        count = n % 8 if capacity == 8 else (2, 3, 48, 49)[n % 4]
        head = (n // 8) % capacity
        view = n // 64 % 4
        fail = n % 19 == 0
        anchored = n // 256 % 2 if capacity == 8 else n // 4 % 2
        indirect = n >= 512 if capacity == 8 else n % 2
        budget = (capacity + 5) * 32
        write(OWNER + 16, "fff", 3, -7, 21)
        write(OWNER + 30, "H", 2 * anchored)
        write(OWNER + 37, "B", capacity)
        write(OWNER + 44, "BBB", count, head, (head + count) % capacity)
        write(OWNER + 49, "B", 17)
        write(OWNER + 148, "II", RING, PAYLOAD)
        write(PAYLOAD + 56, "f", 30700)
        for j in range(capacity):
            k = 0 if n % 7 == 0 else j
            coord = ((n + j * 3) % 7) * 4000.25 if capacity == 8 else (49 - j) * 570.5
            write(RING + j * 36, "fff", 2.25 * k - 9, -7.5 * k + n % 11, 31 - k * k)
            write(RING + j * 36 + 28, "Bxxxf", (j * 39 + n) % 256, coord)
        cpu.mem_write(VERTICES & 0x1FFFFFFF, b"\xa5" * (budget + 32))
        cpu.mem_write(COMMANDS & 0x1FFFFFFF, b"\x5a" * 1280)
        pair = (COMMANDS, OWNER) if indirect else (OWNER, COMMANDS)
        for i, value in enumerate((*pair, view)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(DRAW if indirect else ENTRY, EXIT, count=25000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert read(VERTICES + budget, 32) == b"\xa5" * 32
        end = cpu.reg_read(reg.UC_MIPS_REG_V0)
        length = 0 if fail or count < 2 else 32 + 24 * (count - 1 + anchored)
        assert end == COMMANDS + length, n
        yield calls, end, read(VERTICES, budget), read(COMMANDS, 1280)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    assert image[0x22EDA8:0x22EDAC] == pack("I", ENTRY)
    raw = compile_raw(GAME / "src/game/generated_105FC0.c", "func_150D9C7C", 512 * 4)
    expected = execute(image, image[OFFSET:OFFSET + 514 * 4])
    for n, (retail, candidate) in enumerate(zip(expected, execute(image, raw), strict=True)):
        assert retail == candidate, n
    print(f"Draw slot 17 passed {n + 1} retail comparisons before word patches.")
