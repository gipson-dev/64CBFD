#!/usr/bin/env python3
"""Verify the six HUD sprite kind clears and cooldown reset on US MIPS."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_HOOK_MEM_WRITE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_RA

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
ENTRY = 0x1508F060
NAME = "func_1508F060"
SOURCE = "src/game_BC510.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 68)
    assert linked(0x150236E4, 4) == struct.pack(">I", 0x0C000000 | (ENTRY >> 2 & 0x03FFFFFF))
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
    assert (raw, refs) == payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == 68 and len(refs) == 8
    symbols = {"D_800D2460": 0x800D2460, "D_800D24C0": 0x800D24C0}
    assert struct.pack(">17I", *bound_blob(raw, refs, symbols, elf_order=True)) == slot

    guest = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    guest.mem_map(0, 0x200000)
    guest.mem_map(0x15000000, 0x100000)
    guest.mem_write(ENTRY, slot)
    writes = []

    def record(uc, access, address, size, value, data):
        writes.append((address & 0x1FFFFFFF, size, value))

    guest.hook_add(UC_HOOK_MEM_WRITE, record)
    base = 0xD2460
    stores = [(base + 16 * i + 13, 1, 0) for i in (0, 1, 3, 4, 5, 2)]
    stores.append((base + 96, 4, 0))
    for seed in range(256):
        expected = bytearray((seed + i * 37) & 255 for i in range(144))
        guest.mem_write(base - 16, bytes(expected))
        expected[29:125:16] = bytes(6)
        expected[112:116] = bytes(4)
        writes.clear()
        guest.reg_write(UC_MIPS_REG_RA, ENTRY + 68)
        guest.emu_start(ENTRY, ENTRY + 68, count=24)
        assert writes == stores and guest.mem_read(base - 16, 144) == expected
    print(f"{NAME} 17 direct words, 256 MIPS cases")


def verify_native():
    harness = r"""
u8 D_800D2460[6][16];
s32 D_800D24C0;

static int run(void) {
    for (int seed = 0; seed < 256; seed++) {
        D_800D24C0 = seed;
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 16; j++)
                D_800D2460[i][j] = seed + i * 16 + j;
        func_1508F060();
        if (D_800D24C0) return 1;
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 16; j++)
                if (D_800D2460[i][j] != (j == 13 ? 0 : (u8)(seed + i * 16 + j))) return 2;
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
    start = source.index("void func_1508F060(void) {")
    source = "#include <ultra64.h>\nextern u8 D_800D2460[6][16];\nextern s32 D_800D24C0;\n" + source[start:source.index("\n}", start) + 2]
    mutant = source.replace("i < 6", "i < 5")
    assert mutant != source
    with tempfile.TemporaryDirectory() as temp:
        binary = Path(temp) / "check"
        for opt in ("-O0", "-O2", "-O3"):
            for body, expected in ((source, 0), (mutant, 2)):
                subprocess.run(["gcc", *flags, opt, "-x", "c", "-", "-o", binary],
                               input=(body + harness).encode(), cwd=GAME, check=True)
                assert subprocess.run([binary], timeout=10).returncode == expected
    print("SDK32 passed 256 cases and rejected the short loop at each of -O0, -O2 and -O3")


if __name__ == "__main__":
    verify()
    verify_native()
