"""Check both projectile-release calls and animation event 155 with modeled helpers."""

import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import (
    UC_MIPS_REG_A0, UC_MIPS_REG_FP, UC_MIPS_REG_PC, UC_MIPS_REG_S0, UC_MIPS_REG_S1,
    UC_MIPS_REG_SP, UC_MIPS_REG_T4, UC_MIPS_REG_T8, UC_MIPS_REG_V0,
)

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

ENTRY = 0x15073FA0
DIRECT = (0x15069F78, 0x150F40E4)
EVENT = 0x1506AEB0
OWNER, STATE, SOUND = 0x80110000, 0x80111000, 0x80112000
SHOT = 0x800CC2D0 + 3 * 0x32C
SP = 0x801F0000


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
            code[offset:offset+4] = struct.pack(">I", word)
            count += 1
    assert count == 73
    return bytes(code)


def verify(image):
    code = image[0x2D4B0:0x2275E0]
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert tuple(0x15000000 + i for i in range(0, len(code), 4) if code[i:i+4] == jal) == DIRECT
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def put(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr & 0x1FFFFFFF, struct.calcsize(">" + fmt)))

    assert get(0x800863FC + 155 * 4, "I") == (ENTRY,)
    trace = []

    def helper(c, pc, size, data):
        a, b, d, e = [c.reg_read(UC_MIPS_REG_A0 + i) for i in range(4)]
        trace.append(pc)
        if pc == 0x15083E0C:
            assert a == command & 255
            result = -1 if failure == 1 else 2
        elif pc == 0x15082A44:
            assert (a, b, d, e) == (0x80130060, 2, 0, 0)
            assert get(c.reg_read(UC_MIPS_REG_SP) + 16, "I") == (0,)
            result = 0 if failure == 2 else 4
        elif pc == 0x15143134:
            assert (a, b, d) == (0, SHOT + 20, 0x80140000 + joint * 64)
            put(b, "fff", 4, 5, 6)
            result = 0
        elif pc == 0x1505A184:
            trace.append((a, b, d))
            z, y = get(c.reg_read(UC_MIPS_REG_SP) + 16, "II")
            for addr, value in zip((e, z, y), (7, 8, 9)):
                put(addr, "f", value)
            result = 0
        elif pc == 0x1503195C:
            assert (a, b, d) == (OWNER, 100 if actor == 0x75 else 44, 0)
            result = SOUND if audio else 0
        elif pc == 0x100100E0:
            assert (a, b, d, e) == (0x15033BDC, SOUND, OWNER, 0x1000EE70)
            assert get(c.reg_read(UC_MIPS_REG_SP) + 16, "II") == (SHOT, 152)
            result = 0
        elif pc == 0x150ADA20:
            result = (3, 6)[trace.count(pc) - 1]
        elif pc == 0x150F16DC:
            assert (a, b, d, e) == (OWNER, 1, 2, 255)
            result = 0
        else:
            assert a == SHOT
            if pc == 0x1506AC8C:
                assert (b, d) == (12, 0)
            else:
                assert pc == 0x151A3390 and b == 255
            result = 0
        c.reg_write(UC_MIPS_REG_V0, result & 0xFFFFFFFF)

    for pc in (0x15083E0C, 0x15082A44, 0x15143134, 0x1505A184, 0x1503195C,
               0x100100E0, 0x150ADA20, 0x150F16DC, 0x1506AC8C, 0x151A3390):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    results = []
    for start in (*DIRECT, EVENT):
        for n in range(256):
            trace.clear()
            actor = (0x75, 0x80, 0x5A, 0x4A, 0x7B, 0x7B, 0x7B, 0x9A)[n % 8]
            low = (16, 10, 6)[(n % 8 - 4) % 3] if start == EVENT else 6
            command = low | ((2 + ((n >> 3) & 1)) << 16) if start == EVENT else low + (65536 if start == DIRECT[0] else 0)
            joint = {0x75: 4, 0x80: 4, 0x5A: 19}.get(actor, command >> 16 if actor == 0x7B and low == 16 else None)
            matrix, multi, aim, audio = (bool(n & bit) for bit in (16, 32, 64, 128))
            failure = n + 1 if n < 2 else 0
            put(SHOT, "812x")
            put(OWNER, "812x")
            put(0x800D154C, "I", OWNER)
            put(0x800D1580, "I", 0 if start == DIRECT[0] else command)
            put(0x800D20FC, "I", 0x80130000)
            put(0x800D2104, "I", 0x80150000)
            put(0x80150000, "I", 0x80151000)
            put(0x80151008, "hhh", -1, -2, -3)
            put(0x800CC2E4, "fff", 33.5, 0, -66.5)
            put(0x800D210C, "I", 0x80160000)
            put(0x80160002, "B", 9)
            put(0x800C3E78, "B", 2)
            put(0x800BE616, "B", multi)
            put(OWNER + 4, "B", actor)
            put(OWNER + 20, "fff", 10, 20, 30)
            put(OWNER + 0x7A, "H", 4)
            put(OWNER + 0x31C, "I", STATE if multi or aim else 0)
            put(OWNER + 0x1D4, "I", 0x80140000 if matrix else 0)
            put(STATE + 0x12, "h", 9)
            put(STATE + 0x78, "B", 5)
            put(STATE + 0x170, "f", 61.5 if aim else 0)
            put(STATE + 0x198, "B", aim)
            put(STATE + 0x19B, "BH", 8, 120)
            put(SOUND + 0x3C, "I", 0x12345678)
            for reg, value in ((UC_MIPS_REG_SP, SP), (UC_MIPS_REG_S0, OWNER), (UC_MIPS_REG_S1, 0x800D1580),
                               (UC_MIPS_REG_T4, 4), (UC_MIPS_REG_T8, command), (UC_MIPS_REG_FP, 0x800863FC), (UC_MIPS_REG_A0, 155)):
                cpu.reg_write(reg, value)
            end = start + (24 if start == EVENT else 8)
            cpu.emu_start(start, end, count=1000)
            assert cpu.reg_read(UC_MIPS_REG_PC) == end and cpu.reg_read(UC_MIPS_REG_SP) == SP
            assert cpu.reg_read(UC_MIPS_REG_S0) == OWNER
            assert get(OWNER + 0x103, "B") == (4 if start == DIRECT[1] else 0,)
            assert get(0x80160002, "B") == (9 if failure == 1 else 0,)
            if failure:
                assert len(trace) == failure and not any(cpu.mem_read(SHOT & 0x1FFFFFFF, 812))
            else:
                assert (0x15143134 in trace) == (matrix and joint is not None)
                assert get(SHOT + 0x76, "H") == get(SHOT + 0x7A, "H") == (65531 if multi or aim else 4,)
                assert get(SHOT + 0x1CC, "f") == (5 if matrix and joint is not None else 120,)
                assert get(SHOT + 0x1CA, "B") == (128,)
                mode = {0x4A: 5, 0x9A: 7, 0x7B: {16: 7, 10: 14, 6: 4}[low]}.get(actor, 5 if multi else 1)
                if actor == 0x4A or (actor == 0x7B and low == 16):
                    assert get(0x80151008, "hhh") == (33, -2 if actor == 0x4A else 980, -66)
                else:
                    assert get(0x80151008, "hhh") == (-1, -2, -3)
                if actor in (0x75, 0x80, 0x5A):
                    speed = 0 if command & 0x10000 else 70
                    assert get(SHOT + 0x3C, "f") == (speed if multi else 40,)
                    assert get(SHOT + 0x20, "f") == ((-8 if aim else 50) if multi else 0,)
                assert get(SHOT + 0x232, "B") == (mode,)
                assert get(SHOT + 0x2E4, "I") == (120 if multi else 0,)
                assert get(SHOT + 0x8E, "H") == (0x5678 if multi and audio else 0,)
                assert get(STATE + 0x19B, "B") == (0 if multi else 8,)
                assert get(STATE + 0x78, "B") == (0 if multi else 5,)
            results.append((tuple(trace), bytes(cpu.mem_read(SHOT & 0x1FFFFFFF, 812)), get(0x80151008, "hhh")))
    return results


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    start = ENTRY - 0x15000000 + 0x2D4B0
    end = start + 425*4
    assert linked[start:end] == retail[start:end]
    raw = compile_raw(GAME / "src/game_981E0.c", "func_15073FA0", 425*4)
    # Only transform scheduling and the command register still need guards.
    pending = [87, 88, 89, 90, 91, 92, 95, 96, 97, 122, 131, 140, 178, 179]
    with (GAME / "retail_word_patches.us.csv").open() as fp:
        offsets = [int(row["offset"], 0) for row in csv.DictReader(fp)
                   if row["function"] == "func_15073FA0"]
    assert offsets == [i * 4 for i in pending]
    assert [i for i in range(0, len(raw), 4)
            if raw[i:i+4] != retail[start+i:start+i+4]] == offsets
    candidate = bytearray(retail)
    candidate[start:end] = raw
    reference = verify(retail)
    assert len(reference) == 768
    assert verify(bytes(candidate)) == reference
    assert verify(linked) == reference
    # Perturb the owner offset, the stationary flag and the final health mask.
    for index in (44, 141, 417):
        candidate[start:end] = raw
        candidate[start+index*4+3] ^= 1
        try:
            if verify(bytes(candidate)) != reference:
                continue
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at word {index}")
    print(len(reference), "projectile release cases each for retail, raw IDO and linked")
