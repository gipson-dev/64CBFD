#!/usr/bin/env python3
"""Compare the projectile trail constructor at both retail call sites."""
import argparse
import csv
import itertools
from pathlib import Path
import struct
import sys
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
BASE, OFFSET, SIZE = 0x150F7470, 0x124920, 1092
SITES = (0x150FF1FC, 0x151C6D58)
STACK, OWNER, RESULT = 0x801F0000, 0x80110000, 0x80120000
ORIGIN, AXIS, END, NORMAL, PREPARED = [OWNER + x for x in (1024, 1040, 1056, 1072, 1088)]
QUERY, IMPACT, SOUND, CREATE = 0x15081690, 0x151C2050, 0x10010F88, 0x1513264C
TRACE = 0x151C4B0C
ORIGIN_XYZ = (12.75, -25.5, 50.25)


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def bits(value):
    return int.from_bytes(pack("f", value), "big")


def bind(obj):
    text, functions, refs = parse_object(obj)
    fn = functions["func_150F7470"]
    start = fn["value"]
    code = bytearray(text[start:start+fn["size"]])
    with (GAME / "progress.csv").open() as stream:
        addresses = {row["function"]: int(row["offset"]) for row in csv.DictReader(stream) if row["section"] in ("game", "init")}
    calls, data = [], []
    for offset in range(0, len(code), 4):
        for kind, name in refs.get(start+offset, []):
            word = int.from_bytes(code[offset:offset+4], "big")
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                calls.append(addresses[name])
                word |= (addresses[name] >> 2) & 0x3FFFFFF
            else:
                assert not word & 65535
                address = int(name.removeprefix("D_"), 16)
                data.append((address, kind))
                word |= {"R_MIPS_HI16": (address+32768) >> 16, "R_MIPS_LO16": address & 65535}[kind]
            code[offset:offset+4] = pack("I", word)
    assert calls == [0x15145128, 0x15145128, TRACE, 0x15146078, 0x15145974, SOUND, CREATE, 0x10022EC0]
    assert data == list(itertools.product((0x800A1BC0, 0x800A5480), ("R_MIPS_HI16", "R_MIPS_LO16")))
    return bytes(code)


def cases():
    paths = ("axis", "miss", "zero-axis", "normal", "unit", "zero-normal", "prepared",
             "refresh", "rebase", "zero-basis", "failed-rebase")
    yield from itertools.product(paths, (149.5, 150.0, 150.5), (0, 1), (0, 1), (0x55, 0xAA))


def execute(image, code, check_flags=True):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x10000000, image[:0x2D4B0])
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    # Mutants may extend into the unused next slot in this isolated guest.\n    assert 0 < len(code) <= SIZE+128 and not len(code) % 4
    cpu.mem_write(BASE, code)

    def read(p, length):
        return bytes(cpu.mem_read(p & 0x1FFFFFFF, length))

    def write(p, data):
        cpu.mem_write(p & 0x1FFFFFFF, data)

    def hook(machine, pc, size, user):
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        extra = struct.unpack(">14I", read(sp+16, 56))
        if pc == TRACE:
            events.append((pc, a, b, c, d, extra))
            assert a == (PREPARED if prepared else 0) and c == ORIGIN
            assert extra[0] == b+104 and extra[5] == b+112
            assert extra[1:4] == (scale, int(not prepared), END if pair else 0)
            assert extra[6:8] == (1, bits(500 if prepared else 300))
            if prepared:
                assert not d and not extra[4]
            elif pair:
                assert not d and read(extra[4], 12) == pack("3f", 0, 0, 1)
            else:
                assert read(d, 12) == pack("3f", 1, 0, 0) and not extra[4]
            assert read(b+112, 1) == bytes([notify | 2])
            assert extra[8:] == (OWNER, 0xFFFFFFFF if prepared else 1, 1, 0, 0, int(prepared))
            return
        result = 0
        if pc == QUERY:
            events.append((pc, a, b, c, d, extra[:11]))
            contact = extra[3]
            write(contact+4, pack("f", distance))
            write(contact+8, pack("3f", 22.75, -25.5, 50.25))
            write(contact+89, bytes([int(path != "miss")]))
            write(contact+92, pack("II", 0, 57))
            if prepared:
                write(contact+44, origin)
                write(contact+56, pack("3f", 1, 0, 0))
        elif pc == IMPACT:
            events.append((pc, a, read(b, 12), read(c, 12), d, extra[0]))
        elif pc == SOUND:
            events.append((pc, a, b, c, d, extra[:6]))
            assert a == sound and b == 18000 and (c & 65535) == 65036 and d == 0
            assert extra[:6] == (0xFFFFFFFF, 12, 0xFFFFFFE7, 50, 1000, 2000)
            result = 0x1234
        elif pc == CREATE:
            desc = read(a, 124)
            events.append((pc, desc, b, c, d, extra[:3]))
            assert (b, c, d, *extra[:3]) == (0, 0, 0, 180, slot, context)
            assert desc[40:52] == origin
            assert desc[80:88] == pack("Ihh", 0x120, 300, 47)
            assert desc[108:113] == pack("IB", OWNER, 0x7B)
            assert desc[120:] == pack("I", 0x1234 if sound else 0)
            result = RESULT if allocate else 0
        else:
            raise AssertionError(pc)
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for address in (QUERY, IMPACT, SOUND, CREATE, TRACE):
        cpu.hook_add(UC_HOOK_CODE, hook, None, address, address)
    rows = []
    origin = pack("3f", *ORIGIN_XYZ)
    for path, distance, notify, allocate, fill in cases():
        events = []
        prepared = path in ("prepared", "refresh", "rebase", "zero-basis", "failed-rebase")
        site = SITES[int(prepared)]
        pair = path in ("normal", "unit", "zero-normal")
        slot, context = (3, 0xABC) if fill == 0x55 else (255, 0xFFFFFFFF)
        sound = 0 if prepared or not notify else 0x327
        speed, scale = struct.unpack_from(">2I", image, 0x2275E0 + (0xAAC08 if prepared else 0xA2114) - 0x82B20)
        write(OWNER+59, bytes([0x7B]))
        write(ORIGIN, origin)
        write(AXIS, pack("3f", 0 if path == "zero-axis" else 3, 0, 0))
        write(NORMAL, pack("3f", 0, 0, {"zero-normal": 0, "normal": 4}.get(path, 1)))
        write(END, pack("3f", 22.75, -25.5, 50.25))
        contact = bytearray(100)
        contact[4:8] = pack("f", distance)
        contact[8:20] = origin if path == "failed-rebase" else read(END, 12)
        contact[44:56] = bytes(12) if "rebase" in path else origin
        contact[56:68] = bytes(12) if path == "zero-basis" else pack("3f", 0, 0, 1)
        contact[89] = 2 if path == "refresh" else 1
        write(PREPARED, bytes(contact))
        write(STACK-2048, bytes([fill])*2160)
        write(RESULT, bytes([0xCC])*576)
        args = (int(path == "unit"), PREPARED if prepared else 0, speed, scale,
                bits(500 if prepared else 300), OWNER, int(not prepared), notify, 1, 0,
                26, 0xFFFFFFFF if prepared else 1, sound, int(prepared), slot)
        write(STACK+16, pack("15I", *args))
        for i, arg in enumerate((ORIGIN, 0 if prepared else AXIS, END if pair else 0, NORMAL if pair else 0)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        cpu.reg_write(reg.UC_MIPS_REG_T1 if prepared else reg.UC_MIPS_REG_T7, context)
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.emu_start(site, site+8, count=20000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == site+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        assert read(STACK+16, 64) == pack("16I", *args, context)
        assert read(STACK-2048, 32) == read(STACK+80, 32) == bytes([fill])*32
        assert read(PREPARED, 100) == contact and read(ORIGIN, 12) == origin
        output = read(RESULT, 576)
        assert output[:368] == bytes([0xCC])*368 and output[548:] == bytes([0xCC])*28
        tail = output[368:548]
        success = path not in ("zero-axis", "zero-normal", "zero-basis", "failed-rebase")
        assert sum(event[0] == CREATE for event in events) == int(success), path
        assert sum(event[0] == SOUND for event in events) == int(success and sound != 0)
        if success and allocate:
            assert tail[100:104] == pack("I", 26) and tail[108:112] == pack("I", speed)
            if path == "miss":
                assert tail[104:108] == pack("f", 300)
            assert tail[152:164] == origin and tail[176] == (255 if prepared else 1)
            assert tail[177:] == bytes([fill])*3
            if path == "prepared" and check_flags:
                assert tail[112] == (2 | notify | int(distance > 150))
        else:
            assert tail == bytes([0xCC])*180
        rows.append((events, tail))
    return rows


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--controls", action="store_true", help="Test four corrupted builds")
    args = parser.parse_args()
    image = (GAME / "conker.us.bin").read_bytes()
    jal = pack("I", 0x0C000000 | ((BASE >> 2) & 0x3FFFFFF))
    assert tuple(i+0x15000000-0x2D4B0 for i in range(0x2D4B0, 0x2275E0, 4)
                 if image[i:i+4] == jal) == SITES
    assert pack("I", BASE) not in image
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == "func_150F7470" for r in csv.DictReader(stream))
    retail = image[OFFSET:OFFSET+SIZE]
    assert (GAME / "build/conker.us.bin").read_bytes()[OFFSET:OFFSET+SIZE] == retail
    source = (GAME / "src/game/generated_124920.c").read_text()

    def compile_code(text):
        with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
            assert "GLOBAL_ASM" not in text and "void func_150F7470(" in text
            work = Path(temp).relative_to(GAME)
            source_file, obj = work / "trail.c", work / "trail.o"
            (GAME / source_file).write_text(text)
            flags = """
                -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
                -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
                -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
                -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
                -O2 -g3 -mips2 -o32
            """.split()
            subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source_file], cwd=GAME, check=True)
            return bind(GAME / obj)

    code = compile_code(source)
    assert len(code) == SIZE and code == retail
    expected = execute(image, retail)
    actual = execute(image, code)
    assert len(actual) == 264 and actual == expected
    print("273 words match without guards,", len(actual), "cases per build")
    if args.controls:
        start = source.index("void func_150F7470(")
        body = source[start:]
        for old, new in [("distance > 150.0f", "distance >= 150.0f"),
                         ("70.0f * scale", "71.0f * scale"),
                         ("desc.value61 = 19", "desc.value61 = 20"),
                         ("tail.direction.unk4 * speed", "tail.direction.unk0 * speed")]:
            assert body.count(old) == 1
            changed = compile_code(source[:start] + body.replace(old, new))
            assert changed != code
            result = execute(image, changed, check_flags=False)
            assert expected != result, old
            print("Rejected", old)


if __name__ == "__main__":
    main()
