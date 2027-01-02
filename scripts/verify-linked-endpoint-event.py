#!/usr/bin/env python3
"""Check the linked endpoint event against the retail slot, guest model and native harness."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                               UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x151B70B4
NAME = "func_151B70B4"
SOURCE = "src/game/generated_1E37D0.c"


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10000, 0x4000)
    cpu.mem_write(0x10000, code)
    owner, sp, packet = 0x11000, 0x12000, 0x100
    first, second = 0x80001234, 0x80005678
    count = 0
    for command, match, link in itertools.product(range(512), range(4),
                                                  (0x140, 0xFC, 0x100, 0x104, 0x108, 0x30)):
        data = bytearray(b"R"*0x150)
        struct.pack_into(">I", data, 0x98, owner + link)
        struct.pack_into(">IIBB", data, packet, first, first if match == 3 else second, 11, 27)
        struct.pack_into(">I", data, link, (first, second, 0, first)[match])
        cpu.mem_write(owner, bytes(data))
        cpu.mem_write(sp, b"X"*16)
        current = struct.unpack_from(">I", data, link)[0]
        left, right = struct.unpack_from(">II", data, packet)
        if command & 255 == 0 and left == current:
            data[0x30] = 0
            data[0x1F] |= 8
        if command & 255 == 45 and current in (left, right):
            # Read the tag after the store, even if the new identity overlaps it.
            struct.pack_into(">I", data, link, right if left == current else left)
            data[link+4] = data[packet + (9 if left == current else 8)]
        cpu.reg_write(UC_MIPS_REG_A0, owner)
        cpu.reg_write(UC_MIPS_REG_A1, owner + packet if command & 255 in (0, 45) else 0)
        cpu.reg_write(UC_MIPS_REG_A2, command)
        cpu.reg_write(UC_MIPS_REG_SP, sp)
        cpu.reg_write(UC_MIPS_REG_RA, 0x13000)
        cpu.emu_start(0x10000, 0x13000, count=48)
        assert cpu.reg_read(UC_MIPS_REG_PC) == 0x13000
        assert cpu.reg_read(UC_MIPS_REG_SP) == sp
        assert cpu.mem_read(sp, 16) == b"X"*8 + struct.pack(">I", command) + b"X"*4
        assert cpu.mem_read(owner, len(data)) == data, (command, match, link)
        count += 1
    return count


def native(source):
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    head = "#include <ultra64.h>\n"
    harness = """
static u32 arena[84], expected[84];
static int run(void) {
    const u32 offsets[] = {0x140, 0xFC, 0x100, 0x104, 0x108, 0x30};
    u32 command, match, layout, i;
    for (command = 0; command < 512; command++)
    for (match = 0; match < 4; match++)
    for (layout = 0; layout < 6; layout++) {
        u8 *owner = (u8 *)arena;
        u8 *pair = owner + 0x100;
        u32 off = offsets[layout];
        u8 *out = (u8 *)expected;
        u32 current, left, right;
        for (i = 0; i < 84; i++) arena[i] = 0x52525252;
        *(u8 **)(owner + 0x98) = owner + off;
        arena[64] = 0x80001234;
        arena[65] = match == 3 ? arena[64] : 0x80005678;
        pair[8] = 11;
        pair[9] = 27;
        current = arena[off/4] = match == 2 ? 0 : arena[match == 1 ? 65 : 64];
        left = arena[64];
        right = arena[65];
        for (i = 0; i < 84; i++) expected[i] = arena[i];
        if ((u8)command == 0 && left == current) {
            out[0x30] = 0;
            *(u16 *)(out + 0x1E) |= 8;
        }
        if ((u8)command == 45 && (current == left || current == right)) {
            expected[off/4] = current == left ? right : left;
            out[off+4] = out[current == left ? 0x109 : 0x108];
        }
        func_151B70B4(owner, pair, (u8)command);
        for (i = 0; i < 84; i++) if (expected[i] != arena[i]) return 2;
    }
    return 0;
}
void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80" :: "a"(1), "b"(status));
    __builtin_unreachable();
}
"""
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp)/"check"
        for opt in ("-O0", "-O2", "-O3"):
            for code, expected in ((body, 0),
                                   (body.replace(" ^ current", " | current"), 2), (body.replace("|= 8", "|= 4"), 2),
                                   (body.replace("pair[9]", "pair[8]"), 2),
                                   (body.replace("command == 0x2D", "command == 0x2E"), 2)):
                subprocess.run([*native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                                "-x", "c", "-", "-o", exe], cwd=ROOT, check=True,
                               input=head + code + harness, text=True)
                assert subprocess.run([exe]).returncode == expected, opt


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 144)
    table = rom[0x22EE84-24:0x22EE84+28]
    assert struct.unpack_from(">I", table, 24)[0] == ENTRY and table in elf
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert not refs and not bindings and fitted == slot and len(raw) == len(slot)
    changes = [i for i in range(0, 144, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert raw[116:120] == slot[116:120] == bytes.fromhex("15670004")
    assert changes == [24, 32] and changes == [int(row["offset"], 0) for row in guards]
    for row, offset in zip(guards, changes):
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, offset)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", slot, offset)[0]
        assert not row["insert_after"] and row["omit"] == "false"
    assert guest(slot) == guest(raw) == 12288
    native((GAME / SOURCE).read_text())
    print("12,288 cases each for retail, raw and three native profiles. Four controls rejected.")


if __name__ == "__main__":
    verify()
