#!/usr/bin/env python3
"""Verify the trailing record scan and the packed-row type 3 call on US MIPS."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (
    UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
ENTRY, CALLER, CLEAR = 0x1503DDD0, 0x1508EE0C, 0x1508EDBC
NAME = "func_1503DDD0"
SOURCE = "src/game/generated_6B280.c"


def verify_native():
    harness = r"""
s32 D_800C6654;
static struct160 records[10];
struct160 *D_800C6650 = records;

_Static_assert(sizeof(struct160) == 20 && __builtin_offsetof(struct160, unk6) == 6, "layout");

static int run(void) {
    for (int n = 0; n <= 8; n++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            for (int j = -1; j <= n; j++) {
                int count = n;
                for (int i = 0; i < 10; i++)
                    records[i].unk6 = (s16)(0x8001 | ((mask >> i & 1) << 1));
                D_800C6654 = n;
                func_1503DDD0(j);
                if (j >= 0 && j < n) {
                    while (count && (count - 1 == j || (mask >> (count - 1) & 1)))
                        count--;
                }
                if (D_800C6654 != count) return 1;
                for (int i = 0; i < 10; i++) {
                    u16 original = 0x8001 | ((mask >> i & 1) << 1);
                    if ((u16)records[i].unk6 != (i == j && j < n ? 2 : original)) return 2;
                }
            }
        }
    }
    return 0;
}

void _start(void) {
    int status = run();
    asm volatile("int $0x80"::"a"(1),"b"(status));
    __builtin_unreachable();
}
"""
    flags = """
        -m32 -nostdlib -static -fno-builtin -fno-stack-protector -fno-pie -no-pie
        -fsanitize=undefined -fsanitize-undefined-trap-on-error
        -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -Iinclude -Iinclude/2.0L -Iinclude/2.0L/PR -Iinclude/libc
        -Isrc/libultra/os -Isrc/libultra/audio -Isrc/libultra/io
    """.split()
    source = (GAME / SOURCE).read_text()
    # A cursor at the count must be rejected even with a spare backing record.
    mutant = source.replace("index >= (u32)D_800C6654", "index > (u32)D_800C6654")
    assert mutant != source
    with tempfile.TemporaryDirectory() as temp:
        binary = Path(temp) / "check"
        for opt in ("-O0", "-O2", "-O3"):
            for body, expected in ((source, 0), (mutant, 2)):
                subprocess.run(["gcc", *flags, opt, "-x", "c", "-", "-o", binary],
                               input=(body + harness).encode(), cwd=GAME, check=True)
                assert subprocess.run([binary], timeout=10).returncode == expected
    print("SDK32 passed 4,608 cases and rejected the bounds mutation at each of -O0, -O2 and -O3")


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 160)
    assert slot[148:] == bytes(12)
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
    assert len(raw) == 148 and len(refs) == 4
    assert (raw, refs) == payload(GAME / "build" / (SOURCE + ".o"), NAME)
    symbols = {"D_800C6650": 0x800C6650, "D_800C6654": 0x800C6654}
    code = struct.pack(">37I", *bound_blob(raw, refs, symbols))
    assert code == slot[:148]

    guest = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    guest.mem_map(0, 0x200000)
    guest.mem_map(0x15000000, 0x100000)
    guest.mem_write(ENTRY, code)
    guest.mem_write(CALLER, linked(CALLER, 372))
    guest.mem_write(CLEAR, linked(CLEAR, 80))
    guest.mem_write(0x87380, struct.pack(">I", 1))
    guest.mem_write(0xD23C0, struct.pack(">I", 0x80110000))
    stop = 0x15090000
    direct = packed = 0
    for size in range(9):
        for mask in range(1 << size):
            initial = bytearray(b"\xA5" * 200)
            for i in range(size):
                struct.pack_into(">H", initial, 20*i + 6, 0x8001 | ((mask >> i & 1) << 1))
            for index in range(-1, size + 1):
                expected = initial.copy()
                remaining = size
                if 0 <= index < size:
                    struct.pack_into(">H", expected, 20*index + 6, 2)
                    while remaining and expected[20*(remaining - 1) + 7] & 2:
                        remaining -= 1
                for start in ([ENTRY, CALLER] if index >= 0 else [ENTRY]):
                    guest.mem_write(0x100000, bytes(initial))
                    guest.mem_write(0xC6650, struct.pack(">II", 0x80100000, size))
                    if start == CALLER:
                        row = struct.pack(">HHIH14x", 1, 1, 7, 0x3000 | index)
                        guest.mem_write(0x110000, row)
                        packed += 1
                    else:
                        direct += 1
                    guest.reg_write(UC_MIPS_REG_A0, 3 if start == CALLER else index & 0xFFFFFFFF)
                    guest.reg_write(UC_MIPS_REG_A1, index & 0xFFF)
                    guest.reg_write(UC_MIPS_REG_RA, stop)
                    guest.reg_write(UC_MIPS_REG_SP, 0x180000)
                    guest.emu_start(start, stop, count=500)
                    assert guest.reg_read(UC_MIPS_REG_PC) == stop
                    assert guest.mem_read(0x100000, len(initial)) == expected
                    assert guest.mem_read(0xC6650, 8) == struct.pack(">II", 0x80100000, remaining)
                    if start == CALLER:
                        assert guest.mem_read(0x110000, 24) == bytes(8) + row[8:]
    print(f"{NAME} 37 direct words, 3 padding words, {direct} direct and {packed} caller cases")


if __name__ == "__main__":
    verify()
    verify_native()
