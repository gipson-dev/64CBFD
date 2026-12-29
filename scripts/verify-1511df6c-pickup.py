#!/usr/bin/env python3
"""Compare scene action 40 before word patches, directly and through the scene dispatcher."""
from pathlib import Path
import csv
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

ENTRY, DISPATCH = 0x1511DF6C, 0x15113E54
RECORD, STATE, OBJECT = 0x80110000, 0x80111000, 0x80112000
ACTORS, INFO = 0x800CC2D0, 0x80116000
SP, EXIT = 0x801F0000, 0x15001000
OFFSET = ENTRY - 0x15000000 + 0x2D4B0
LIBRARY = {"cosf": 0x15047C00, "allocate_memory": 0x10003C40, "bzero": 0x100226F0}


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
            address = LIBRARY[name] if name in LIBRARY else int(name.split("_")[1], 16)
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
    assert count == 60
    return bytes(code)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10003000, 0x1000)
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

    def call(uc, pc, size, user):
        if pc == LIBRARY["allocate_memory"]:
            assert tuple(arg(i) for i in range(4)) == (16, 1, 0, 0)
            result = STATE
            calls.append((pc,))
        elif pc == LIBRARY["bzero"]:
            assert (arg(0), arg(1)) == (STATE, 16)
            write(STATE, "IIII", 0, 0, 0, 0)
            calls.append((pc,))
            return
        elif pc == 0x1509B570:
            assert arg(0) == 0xBA
            result = OBJECT if present else 0
            calls.append((pc,))
        elif pc == 0x1503195C:
            assert (arg(1), arg(2)) == (23, 0)
            calls.append((pc, arg(0)))
            result = int(excluded and arg(0) == ACTORS)
        elif pc == 0x1507C3E0:
            calls.append((pc, arg(0)))
            for i, value in enumerate((height, 20, 30), 1):
                write(arg(i), "h", value)
            return
        else:
            calls.append((pc, arg(0), arg(1)))
            return
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    for pc in [LIBRARY["allocate_memory"], LIBRARY["bzero"], 0x1509B570,
               0x1503195C, 0x1507C3E0, 0x1511DD98, 0x151D6970]:
        write(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, call, begin=pc, end=pc)

    write(0x800DBEF0, "II", 1, RECORD)
    write(0x800DBF98, "I", 0)
    write(0x80087380, "I", 0)
    for n in range(2112):
        calls = []
        indirect = n >= 1024
        stage = (n // 16) % 5
        fresh = n % 19 == 0
        kind = (0x54, 0x59, 0x5A, 0x39)[n // 4 % 4]
        mode = n % 4
        scene = 45 if n // 80 % 2 else 50
        present = n % 7 != 0
        excluded = n % 3 == 0
        count = (n // 3) % 4
        height = (-10, 0, 30, 100)[n // 11 % 4]
        write(0x800BE9F0, "I", scene)
        write(0x800BE9E4, "I", 1 + n % 4)
        write(0x8008FD8C, "B", count)
        write(OBJECT + 0x1FE4, "i", (n // 17) % 3 - 1)
        cpu.mem_write(RECORD & 0x1FFFFFFF, bytes(160))
        write(RECORD, "fff", -1, 6, 9)
        write(RECORD + 16, "hhh", -20, 10, 25)
        write(RECORD + 44, "fff", 2, 1, (n % 9) * 0.25)
        write(RECORD + 56, "I", ENTRY)
        write(RECORD + 84, "H", kind)
        write(RECORD + 110, "BB", int(indirect and n % 53 == 0), 64)
        write(RECORD + 124, "III", 0 if fresh else STATE, 0xFFFFFFFF, mode)
        write(STATE, "HHHHff", 65530 - n, n * 23, stage, 65432, (n % 6) * 0.02, 2)
        for j in range(3):
            actor = ACTORS + j * 0x32C
            info = INFO + 512 * j
            gate = (n // 13 + j) % 11
            write(actor, "I", int(gate != 0))
            write(actor + 20, "fff", -20 + (0, 99, 100, 101)[(n + j) % 4],
                  (n % 13) * 12 - 70, 25)
            write(actor + 59, "B", 10 + j)
            write(actor + 0x127, "BB", 255 if gate == 1 else 0, (n // 7 + j) % 4)
            write(actor + 0x17C, "f", 10 if gate == 2 else 100)
            write(actor + 0x1CA, "B", int(gate != 3))
            write(actor + 0x300, "B", int(gate != 4))
            write(actor + 0x31C, "I", info)
            write(info + 0x84, "B", (n // 29 + j) % 2)
            write(info + 0x1AF, "B", (0, 32, 64, 128, 255)[(n // 9 + j) % 5])
        if n >= 2048:
            # Cross each filter and actor flag with the strict radial and vertical bounds.
            mode, flag, boundary = n // 16 % 4, n // 4 % 4, n % 4
            height = 30
            write(0x8008FD8C, "B", 1)
            write(RECORD + 84, "H", 0x59)
            write(RECORD + 110, "B", 0)
            write(RECORD + 124, "III", STATE, 0xFFFFFFFF, mode)
            write(STATE + 4, "H", 2)
            write(ACTORS, "I", 1)
            write(ACTORS + 20, "fff", 80 if boundary == 1 else 79,
                  (10, 10, 110, -120)[boundary], 25)
            write(ACTORS + 0x127, "BB", 0, flag)
            write(ACTORS + 0x17C, "f", 150)
            write(ACTORS + 0x1CA, "B", 1)
            write(ACTORS + 0x300, "B", 1)
            write(INFO + 0x84, "B", 0)
            write(INFO + 0x1AF, "B", 64)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0 if indirect else RECORD)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, EXIT)
        cpu.emu_start(DISPATCH if indirect else ENTRY, EXIT, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EXIT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        if n >= 2048:
            allowed = (True, flag == 0, flag != 0, flag % 2 == 0)[mode]
            expected_id = 10 if allowed and boundary == 0 else 0xFFFFFFFF
            assert read(RECORD + 128, 4) == pack("I", expected_id), n
        yield calls, read(RECORD, 160), read(STATE, 16)


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    assert image[0x22D930:0x22D934] == pack("I", ENTRY)
    raw = compile_raw(GAME / "src/game/generated_142560.c", "func_1511DF6C", 517 * 4)
    retail_body = image[OFFSET:OFFSET + len(raw)]
    linked = (GAME / "build/conker.us.bin").read_bytes()
    assert linked[OFFSET:OFFSET + len(raw)] == retail_body
    # Only the overlap and scale blocks still require register guards.
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == "func_1511DF6C"]
    assert len(guards) == 62 and min(guards) == 308 * 4
    assert [i for i in range(0, len(raw), 4)
            if raw[i:i+4] != retail_body[i:i+4]] == guards
    direct = (404, 406, 409, 432, 444, 447, 460, 490, 502, 505)
    assert all(i * 4 not in guards for i in direct)
    expected = execute(image, image[OFFSET:OFFSET + 517 * 4])
    hits = [0, 0]
    for n, (retail, candidate) in enumerate(zip(expected, execute(image, raw), strict=True)):
        assert retail == candidate, n
        if any(call[0] == 0x1511DD98 for call in retail[0]):
            hits[int(n >= 1024)] += 1
    assert all(hits)
    print(f"Action 40 passed {n + 1} retail comparisons before patches, collections {hits}.")
