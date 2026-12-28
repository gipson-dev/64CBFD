#!/usr/bin/env python3
"""Check the packed actor counter event against the retail slot, guest model and native harness."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x1507488C
NAME = "func_1507488C"
SOURCE = "src/game_981E0.c"


def guest(code, event, actor):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10000, 0x4000)
    cpu.mem_map(event & ~0xFFF, 0x1000)
    if actor >> 12 != event >> 12:
        cpu.mem_map(actor & ~0xFFF, 0x1000)
    cpu.mem_write(0x10000, code)
    cpu.mem_write(actor, struct.pack(">I", 0x11000))
    # Padded storage exercises the encoded index width, not a gameplay range.
    for index, mask, gate, word in itertools.product(range(256), (0, 1, 128, 255),
                                                     (0, 1), (0, 0xFFFFFFFF, 85, 170)):
        data = bytearray(b"R" * 0x700)
        struct.pack_into(">I", data, 0x2E4 + index * 4, word)
        data[0x138] = index
        delta = ((index * 73 + 128) % 256) - 128
        cpu.mem_write(event, bytes([delta & 255, index, mask, 0xA4 | gate]))
        cpu.mem_write(0x11000, bytes(data))
        cpu.reg_write(UC_MIPS_REG_RA, 0x13000)
        cpu.reg_write(UC_MIPS_REG_SP, 0x12000)
        cpu.emu_start(0x10000, 0x13000, count=40)
        assert cpu.reg_read(UC_MIPS_REG_PC) == 0x13000
        assert cpu.reg_read(UC_MIPS_REG_SP) == 0x12000
        if bool(word & mask) != bool(gate):
            data[0x138] = (index + delta) & 255
        assert cpu.mem_read(0x11000, len(data)) == data


def native(source):
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    head = """
#include <ultra64.h>
#include "structs.h"
s32 D_800D1580;
struct127 *D_800D154C;
"""
    harness = """
static u32 arena[448], expected[448];
static int run(void) {
    const u32 masks[] = {0, 1, 128, 255}, words[] = {0, ~0u, 85, 170};
    u32 index, m, gate, w, i;
    D_800D154C = (struct127 *)arena;
    for (index = 0; index < 256; index++)
    for (m = 0; m < 4; m++)
    for (gate = 0; gate < 2; gate++)
    for (w = 0; w < 4; w++) {
        u32 delta = index * 73 & 255;
        for (i = 0; i < 448; i++) expected[i] = arena[i] = 0x52525252;
        expected[185 + index] = arena[185 + index] = words[w];
        ((u8 *)arena)[0x138] = ((u8 *)expected)[0x138] = index;
        D_800D1580 = delta << 24 | index << 16 | masks[m] << 8 | 0xA4 | gate;
        if (!!(words[w] & masks[m]) != gate) ((u8 *)expected)[0x138] += delta;
        func_1507488C();
        for (i = 0; i < 448; i++) if (expected[i] != arena[i]) return 2;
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
            for code, expected in ((body, 0), (body.replace("gate ^= 1", "gate ^= 0"), 2),
                                   (body.replace(">> 24", ">> 23"), 2),
                                   (body.replace("index * 4", "index * 0"), 2)):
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

    slot = linked(ENTRY, 104)
    table = rom[0x22B130:0x22B150]
    assert struct.unpack_from(">I", table, 16)[0] == ENTRY and table in elf
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        assert not any(row["function"] == NAME for row in csv.DictReader(f))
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
    assert raw == fitted and refs == bindings == {
        0: [("R_MIPS_HI16", "D_800D1580")], 4: [("R_MIPS_LO16", "D_800D1580")],
        8: [("R_MIPS_HI16", "D_800D154C")], 12: [("R_MIPS_LO16", "D_800D154C")]}
    assert bound_blob(raw, refs, elf_order=True) == list(struct.unpack(">26I", slot))
    guest(slot, 0xD1580, 0xD154C)
    moved = {"D_800D1580": 0x28000, "D_800D154C": 0x27FFC}
    guest(struct.pack(">26I", *bound_blob(raw, refs, moved, elf_order=True)), *moved.values())
    native((GAME / SOURCE).read_text())
    print("8,192 cases each for retail, rebased and three native profiles. Three controls rejected.")


if __name__ == "__main__":
    verify()
