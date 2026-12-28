#!/usr/bin/env python3
"""Check scene display-list relocation, including the unguarded cursor addition."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_HOOK_MEM_READ, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload

GAME = ROOT / "conker"
ENTRY = 0x15004CE0
NAME = "func_15004CE0"
SOURCE = "src/game_30E90.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 108)
    assert linked(0x150041FC, 4) == struct.pack(">I", 0x0C000000 | (ENTRY >> 2 & 0x03FFFFFF))
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -Wo,-noheurAB -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)
    assert not refs and len(raw) == 108
    assert len(guards) == 9 and raw[84:88] == slot[84:88] == bytes.fromhex("03241821")
    patched = bytearray(raw)
    for row in guards:
        offset = int(row["offset"], 0)
        assert offset != 84 and struct.unpack_from(">I", patched, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, offset, int(row["replacement"], 0))
    assert patched == slot
    assert payload(GAME / "build" / (SOURCE + ".o"), NAME) == (slot, {})

    guest = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    guest.mem_map(0, 0x200000)
    guest.mem_map(0x15000000, 0x100000)
    address = 0x110000
    reads = []

    def record(uc, access, addr, size, value, data):
        if addr == address:
            reads.append(size)

    guest.hook_add(UC_HOOK_MEM_READ, record)
    for code in (raw, slot):
        guest.mem_write(ENTRY, code)
        guest.ctl_remove_cache(ENTRY, ENTRY + len(code))
        for seed in range(256):
            data = bytearray(80)
            count = seed % 9
            base = (0x80400000 + seed * 0x10001) & 0xFFFFFFFF
            for i in range(10):
                op = 0xDF if i == count else (0xDE if (i + seed) % 5 == 0 else 0xDC)
                index = 13 if (i + seed) % 7 == 0 else 14
                word = (0, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, seed)[(i + seed) % 5]
                struct.pack_into(">II", data, i * 8, op << 24 | index, word)
            guest.mem_write(address, bytes(data))
            for i in range(count):
                op, word = struct.unpack_from(">II", data, i * 8)
                if op == 0xDC00000E and word < 0x80000000:
                    struct.pack_into(">I", data, i * 8 + 4, (word + base) & 0xFFFFFFFF)
            reads.clear()
            guest.reg_write(UC_MIPS_REG_RA, ENTRY + 108)
            guest.reg_write(UC_MIPS_REG_A0, address)
            guest.reg_write(UC_MIPS_REG_A1, base)
            guest.emu_start(ENTRY, ENTRY + 108, count=300)
            assert guest.reg_read(UC_MIPS_REG_PC) == ENTRY + 108
            assert reads == ([1, 1] if count else [1])
            assert guest.mem_read(address, 80) == data
    print("256 raw and 256 linked MIPS cases passed")


def verify_native():
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_15004CE0(s8 *commands")
    body = source[start:source.index("\n}", start) + 2]
    types = "typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;\n"
    harness = r"""
static int run(void) {
    struct { u8 op, a, b, index; u32 word; } list[10];
    for (int seed = 0; seed < 256; seed++) {
        int n = seed % 9;
        for (int i = 0; i < 10; i++) {
            list[i].op = i == n ? 0xdf : (i == 2 ? 0xdd : 0xdc);
            list[i].index = i == 3 ? 0xf : 0xe;
            list[i].word = i == 4 ? 0x80000000u : seed + i;
        }
        func_15004CE0((s8 *)list, -32);
        for (int i = 0; i < 10; i++) {
            u32 expected = i == 4 ? 0x80000000u : seed + i;
            if (i < n && i != 2 && i != 3 && i != 4) expected -= 32;
            if (list[i].word != expected) return 1;
        }
    }
    return 0;
}
#ifdef __i386__
void _start(void) {
    int status = run();
    asm volatile("int $0x80"::"a"(1),"b"(status));
    __builtin_unreachable();
}
#else
int main(void) { return run(); }
#endif
"""
    with tempfile.TemporaryDirectory() as temp:
        binary = Path(temp) / "check"
        for flags in (["-m32", "-nostdlib", "-static", "-no-pie", "-fno-pie"], ["-m64"]):
            for opt in ("-O0", "-O2", "-O3"):
                for variant, expected in ((body, 0), (body.replace("0x80000000U", "0x80000001U"), 1)):
                    subprocess.run(["gcc", *flags, opt, "-fsanitize=undefined",
                                    "-fsanitize-undefined-trap-on-error", "-x", "c", "-", "-o", binary],
                                   input=(types + variant + harness).encode(), check=True)
                    assert subprocess.run([binary], timeout=10).returncode == expected
    print("256 native cases and threshold mutation passed per profile on 32-bit and 64-bit hosts")


if __name__ == "__main__":
    verify()
    verify_native()
