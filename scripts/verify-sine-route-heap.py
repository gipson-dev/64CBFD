"""Check the route lookup, byte sine and cosine and heap tag through retail callers."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
COSINE, SINE, LOOKUP, TAG = 0x150489B0, 0x15048A40, 0x15086D48, 0x100043B4
TARGETS = {
    "build/src/game_75E60.c.o": [("func_150489B0", 144, 8), ("func_15048A40", 48, 1)],
    "build/src/game/generated_B3020.c.o": [("func_15086D48", 76, 4)],
    "build/src/init_3C40.c.o": [("func_100043B4", 88, 2)],
}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    def put(addr, fmt, *values):
        cpu.mem_write(addr, struct.pack(">" + fmt, *values))

    def run(pc, arg, second=0, stop=STOP):
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, arg & 0xFFFFFFFF)
        write(reg.UC_MIPS_REG_A1, second)
        cpu.emu_start(pc, stop, count=5000)
        assert read(reg.UC_MIPS_REG_PC) == stop
        if stop == STOP:
            assert read(reg.UC_MIPS_REG_SP) == SP
        return read(reg.UC_MIPS_REG_V0)

    for angle in range(256):
        for target, phase in ((COSINE, angle), (SINE, (angle - 64) & 255)):
            run(target, 0xA5A50000 | angle)
            bits = expected_cosine(data, phase)
            assert read(reg.UC_MIPS_REG_F0) & 0xFFFFFFFF == bits, (target, angle, hex(bits))

    table = 0x110000
    keys = bytes((i * 17 + 7) & 255 for i in range(260))
    rows = bytearray(16 * len(keys))
    rows[7::16] = keys
    cpu.mem_write(table, bytes(rows))
    for count, key in itertools.product((-32768, -1, 0, 1, 64, 255, 260), range(-1, 257)):
        put(0x87290, "h", count)
        put(0xD2350, "I", table if count > 0 else 0xDEAD0000)
        active = keys[:max(count, 0)]
        want = active.index(key) if 0 <= key <= 255 and key in active else 255
        assert run(LOOKUP, key) == want
        # Execute the route builder through the actual JAL and its return.
        assert run(0x150870D0, key, stop=0x15087110) == want
    assert cpu.mem_read(table, len(rows)) == rows

    payload = 0x120010
    masks = []

    def interrupt(machine, pc, size, user):
        masks.append((read(reg.UC_MIPS_REG_A0), bytes(cpu.mem_read(payload - 4, 4))))
        for index in range(14):
            write(reg.UC_MIPS_REG_V0 + index, 0xBAD00000 + index)
        write(reg.UC_MIPS_REG_V0, saved)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, interrupt, begin=0x10024880, end=0x10024880)
    for tag, saved, length in itertools.product(range(256), (0, 0x12345678), (0, 0x123456, 0xFFFFFF)):
        masks.clear()
        initial = b"\xA5" * 12 + struct.pack(">I", 0xCE000000 | length) + b"\x5A" * 32
        cpu.mem_write(payload - 16, initial)
        run(TAG, payload, 0xAABBCC00 | tag)
        result = struct.pack(">I", (tag << 24) | length)
        assert masks == [(1, initial[12:16]), (saved, result)]
        assert cpu.mem_read(payload - 16, 48) == initial[:12] + result + initial[16:]

    # Expiring the only list entry tags its payload for deferred release.
    masks.clear()
    put(0xCBE00, "I", payload)
    put(0xBE9E4, "I", 0x00010001)
    put(payload - 4, "IIh", 0xAB000020, 0, 1)
    put(payload + 14, "B", 3)
    run(0x15044A28, 0)
    assert masks == [(1, bytes.fromhex("ab000020")), (saved, bytes.fromhex("02000020"))]
    assert cpu.mem_read(0xCBE00, 4) == bytes(4)


def expected_cosine(data, phase):
    distance = min(phase, 256 - phase)
    offset = 0x9A220 - 0x82B20 + 4 * min(distance, 128 - distance)
    bits, = struct.unpack_from(">I", data, offset)
    return bits ^ 0x80000000 if 65 <= phase <= 192 else bits


def native(data):
    samples = [expected_cosine(data, i) for i in range(65)]
    expected = [expected_cosine(data, i) for i in range(256)]
    assert samples[0] == 0x3F800000 and samples[64] == 0 and expected[192] == 0x80000000
    source = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static s16 D_80087290;
static u8 rows[260 * 16], *D_800D2350 = rows;
static f32 D_8009A220[65];
static const u32 samples[65] = { @samples };
static const u32 expectedBits[256] = { @expected };
static u32 asBits(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}
static struct54 block;
static int stage, bad;
static u32 expected;
OSIntMask osSetIntMask(OSIntMask mask) {
    if (stage++ == 0) {
        if (mask != 1 || block.unk8 != 0xAB123456u) bad = 1;
    } else if (mask != 0x4321 || block.unk8 != expected) bad = 1;
    return 0x4321;
}
"""
    source = source.replace("@samples", ", ".join(map(hex, samples)))
    source = source.replace("@expected", ", ".join(map(hex, expected)))
    for obj, targets in TARGETS.items():
        unit = (GAME / obj.removeprefix("build/").removesuffix(".o")).read_text()
        for name, _, _ in targets:
            source += re.search(r"^\w+ " + name + r"\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0] + "\n"
    source += r"""
static int run(void) {
    __builtin_memcpy(D_8009A220, samples, sizeof(samples));
    for (int i = 0; i < 260; i++) rows[16*i+7] = (u8)(255-i);
    for (int i = 0; i < 256; i++) {
        if (asBits(lookupQuarterWaveCosine(i)) != expectedBits[i]) return 4;
    }
    for (int i = 0; i < 256; i++) {
        if (asBits(lookupSineByByteAngle(i)) != expectedBits[(i+192)&255]) return 1;
        D_80087290 = -1;
        if (findRouteNodeByKey(i) != 255) return 2;
        D_80087290 = 260;
        if (findRouteNodeByKey(i) != 255-i) return 2;
        stage = 0;
        block.unk8 = 0xAB123456u;
        expected = ((u32)i << 24) | 0x123456;
        setHeapBlockTag(&block.unkC, 0xFFFF0000u | i);
        if (stage != 2 || bad || block.unk8 != expected) return 3;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new, code in [("angle <= 192", "angle < 192", 4),
                               ("angle - 0x40", "angle + 0x40", 1),
                               ("0x10 + 7", "0x10 + 6", 2),
                               ("tag << 24", "tag << 16", 3)]:
            assert old in source and run("-O2", source.replace(old, new)) == code


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == retail
    guest(*retail)
    guest(*linked)
    native(retail[1])
    print("256 cosine, 256 sine, 3612 route and 1537 heap checks per image, three profiles and controls")
