#!/usr/bin/env python3
"""Compare the raw sky setup and its scene caller with the US image."""
import csv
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

ENTRY, CALL = 0x15000AD0, 0x15007F78
TABLE, SP, HEAP = 0x80091A50, 0x801F0000, 0x80130000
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
        pre = obj.with_suffix(".c")
        with (GAME / pre).open("wb") as out:
            subprocess.run(["python3", "-B", "../tools/asm-processor/asm_processor.py",
                            "-O2", "-g3", source.relative_to(GAME)], cwd=GAME, stdout=out, check=True)
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, pre],
                       cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)
        rodata = subprocess.check_output(["mips-linux-gnu-objcopy", "-O", "binary",
                                          "-j", ".rodata", obj, "/dev/stdout"], cwd=GAME)
    fn = functions[name]
    start = fn["value"]
    assert fn["size"] == size
    cases = tuple(x - start + ENTRY for x in struct.unpack_from(">39I", rodata))
    code = bytearray(text[start:start+size])
    count = 0
    for offset in range(0, size, 4):
        for kind, name in refs.get(start+offset, []):
            if name == ".rodata":
                address = TABLE
            elif name == "allocate_memory":
                address = 0x10003C40
            else:
                address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            if name == ".rodata" and kind == "R_MIPS_LO16":
                assert word & 65535 in (0, 52, 104)
                address += word & 65535
                word &= 0xFFFF0000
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
    assert count == 72
    return bytes(code), cases


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_write(ENTRY, code)
    def write(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, pack(fmt, *values))

    def read(addr, size):
        return bytes(cpu.mem_read(addr & 0x1FFFFFFF, size))

    def hook(uc, pc, size, data):
        nonlocal cursor
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        calls.append((pc, args if pc != 0x15111858 else ()))
        result = 0
        if pc == 0x10003C40:
            result = cursor
            cursor += args[0]
            assert cursor <= HEAP + 65536
        elif pc == 0x1502B7F0:
            write(args[0], "I", 0x80160000)
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for target in (0x10003C40, 0x1502B7F0, 0x1510D0EC, 0x15111858):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)
    for scene in range(-1, 65):
        for mode in (0, 1, 2, 3, 4, 5):
            # Mode 5 exercises the multiplayer downgrade of type 4.
            calls, cursor = [], HEAP
            cpu.mem_write(HEAP & 0x1FFFFFFF, b"\xAC" * 65536)
            cpu.mem_write(0xDBE80, b"\xCD" * 52)
            write(0x800B0DF0, "I", 0x80110000)
            write(0x80110005, "5B", 91, 137, 231, min(mode, 4), 3)
            write(0x800D2E4C, "I", 0x80111000)
            write(0x80111014, "B", scene & 255)
            write(0x800BE616, "B", int(mode == 5))
            write(0x800BE9F0, "i", scene)
            write(0x80082FA0, "I", scene % 4)
            write(0x80038080, "B", int(scene in (0, 43, 60)))
            write(0x800891BC + 12, "I", 0x80112000)
            write(0x80112000, "I", 500)
            cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
            cpu.emu_start(CALL - 4, CALL + 8, count=100000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALL + 8
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
            yield calls, read(0x800DBE80, 52), read(0x80110000, 32), read(HEAP, 65536)


def check_schedule(raw, image):
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == "func_15000AD0"]
    offsets = {int(r["offset"], 0) for r in guards}
    assert len(offsets) == len(guards) <= 128
    assert all(0 <= off < len(raw) and off % 4 == 0 for off in offsets)
    # The bound raw code already resolves the three table bases.
    # Every instruction outside the guarded schedule must match independently.
    for off in range(0, len(raw), 4):
        if off not in offsets:
            assert raw[off:off+4] == image[OFFSET+off:OFFSET+off+4], hex(off)
    print(f"{len(raw)//4 - len(offsets)} unguarded sky words match retail")


if __name__ == "__main__":
    image = (GAME / "conker.us.bin").read_bytes()
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else GAME / "src/game_2DF70.c"
    raw, tables = compile_raw(source.resolve(), "func_15000AD0", 2448)
    if len(sys.argv) == 1:
        check_schedule(raw, image)
    assert tables == struct.unpack_from(">39I", image, 0x2275E0 + TABLE - 0x80082B20)
    game = image[0x2D4B0:0x2275E0]
    assert game.count(pack("I", 0x0D4002B4)) == 1
    assert game[CALL-0x15000004:CALL-0x15000000+8] == pack("3I", 0x3C04800C, 0x0D4002B4, 0x8C84E9F0)
    retail = execute(image, image[OFFSET:OFFSET+2448])
    warmups = 0
    for i, (expected, actual) in enumerate(zip(retail, execute(image, raw), strict=True)):
        assert expected == actual, (i // 6 - 1, i % 6)
        warmups += sum(pc == 0x1510D0EC for pc, args in actual[0])
    assert warmups == 1080
    print(f"{i+1} raw sky comparisons passed")
