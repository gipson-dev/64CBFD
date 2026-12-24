#!/usr/bin/env python3
"""Compare raw IDO actor fragment output to retail, including script command 32."""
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

ENTRY, DISPATCH = 0x150D5A6C, 0x1509D180
ACTOR, CAMERA, SCRIPT = 0x80110000, 0x80112000, 0x80113000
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
    assert count == 93
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10010000, 0x1000)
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

    def call(uc, pc, size, user):
        nonlocal seed
        result = 0
        if pc == 0x1505EEF4:
            assert arg(0) == 123
            result = ACTOR
        elif pc in (0x150ADA20, 0x150ADA68):
            seed = (seed * 1664525 + 1013904223) & 0xFFFFFFFF
            events.append((pc, seed))
            if pc == 0x150ADA68:
                uc.reg_write(reg.UC_MIPS_REG_T8, 0x3F000000 | (seed >> 9))
                return
            result = seed
        elif pc == 0x150AC9C8:
            events.append((pc, *(arg(i) for i in range(7)), arg(12), arg(14)))
            tri = (0, 0, 0, 0, 5, 0, 0, 0, -5 if mode == 3 else 5)
            write(arg(7), "9h", *(tri if mode != 4 else (0,) * 9))
            for i in range(8, 12):
                write(arg(i), "f", (12, 23, 34, 397 if mode == 5 else 13)[i-8])
            write(arg(13), "I", material)
            result = int(mode != 1)
        elif pc == 0x15132A4C:
            piece = read(arg(0), 124)
            pieces.append(piece)
            events.append((pc, piece, *(arg(i) for i in range(1, 6))))
        elif pc in (0x150D65F0, 0x151C0360):
            events.append((pc, read(arg(0), 18), read(arg(1), 12), arg(2), arg(3)))
        elif pc == 0x10010630:
            events.append((pc, *(arg(i) for i in range(5))))
        else:
            first = arg(0) if pc == 0x150D66A4 else read(arg(0), 12)
            events.append((pc, first, arg(1), arg(2)))
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    # Marshal o32 floating arguments and random results through real instructions.
    write(0x150AC9C0, "2I", 0x44046000, 0x44057000)
    write(0x150ADA68, "2I", 0x03E00008, 0x44980000)
    for pc in (0x1505EEF4, 0x150ADA20, 0x150ADA68, 0x150AC9C8, 0x15132A4C,
               0x150D65F0, 0x151C0360, 0x10010630, 0x150D66A4, 0x151C05A4,
               0x151C05F0, 0x150D6434, 0x150D6388):
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)
    for n in range(288):
        mode, identity, gate = n % 6, (255, 17, 16, 71)[n // 6 % 4], n // 24 % 6
        material = 46 if (n // 24 + n) % 2 else 3
        events, pieces, seed = [], [], n
        cpu.mem_write((SP - 0x1000) & 0x1FFFFFFF, bytes([n % 256]) * 0x1100)
        write(ACTOR, "IB", 1, identity)
        write(ACTOR + 0x14, "3f", 10, 20, 30)
        write(ACTOR + 0x2C, "3f", 9 if mode else 10, 20, 30)
        write(ACTOR + 0x3B, "B", 97)
        write(ACTOR + 0x74, "B", 15 if gate == 1 else 0)
        write(ACTOR + 0x14C, "2f", 2, 3)
        write(ACTOR + 0x184, "I", material)
        write(ACTOR + 0x1D4, "I", int(gate != 0))
        write(ACTOR + 0x318, "I", CAMERA if gate > 2 else 0)
        write(CAMERA + 0x23D, "B", 41)
        write(0x80082FA0, "I", int(gate == 4))
        write(0x800BE9F0, "I", 51)
        write(SCRIPT + 4, "I", 0xF07B)
        for i, value in enumerate((32, SCRIPT) if n >= 144 else (ACTOR, 77, 9)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(DISPATCH if n >= 144 else ENTRY, EXIT, count=100000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert len(pieces) == (0 if gate < 2 or identity == 255 else {17: 9, 16: 8, 71: 13}[identity]), n
        if pieces:
            assert [int.from_bytes(p[86:88], "big") for p in pieces[:3]] == [108, 109, 110]
        yield events, read(ACTOR, 0x330)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    for pc in (0x150501DC, 0x150504D4, 0x1509D760):
        pos = OFFSET + pc - ENTRY
        assert image[pos:pos+4] == pack("I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    raw = compile_raw(GAME / "src/game/generated_1028F0.c", "func_150D5A6C", 583 * 4)
    retail = execute(image, image[OFFSET:OFFSET+583*4])
    seen = set()
    for n, (expected, actual) in enumerate(zip(retail, execute(image, raw), strict=True)):
        assert expected == actual, n
        seen.update(e[0] for e in expected[0])
    assert {0x150D65F0, 0x151C0360, 0x150D66A4} <= seen
    print(f"{n+1} raw fragment comparisons passed")
