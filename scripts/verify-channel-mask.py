"""Exercise the channel mask filter, its four call sites and the real state query."""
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

BASE, STOP, SP = 0x10000000, 0x10001000, 0x180000
TARGETS = {"build/src/init_B1B0.c.o": [("func_1000CDA0", 268, 9)]}
SITES = [(0xD35C, 0x23), (0xD404, 0x1B), (0xD5D4, 0x1B), (0xD67C, 0x1F)]


def guest(init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x30000)
    cpu.mem_write(BASE + 0x1000, init)
    read, write = cpu.reg_read, cpu.reg_write
    record, player, entry = 0x101000, 0x102000, 0x103000
    calls = []

    def observe(cpu, pc, size, context):
        calls.append((pc, read(reg.UC_MIPS_REG_A0)))

    for address in (BASE + 0x853C, BASE + 0x17A80):
        cpu.hook_add(UC_HOOK_CODE, observe, begin=address, end=address)

    def put(addr, value):
        cpu.mem_write(addr, struct.pack(">I", value & 0xFFFFFFFF))

    put(0x3C900 + 4, player)
    for mask in range(256):
        for case in range(8):
            pointer = 0 if case == 0 else record
            put(record, -1 if case == 1 else 1)
            put(record + 4, 0 if case == 3 else 2)
            put(0x417B0 + 4, 0 if case == 2 else entry)
            put(player + 0x2C, 3 if case == 4 else 1)
            put(0x2B078 + 32, 0x20 if case == 5 else 0)
            initial = 0xFF if case == 7 else 0x54
            after = initial | 3 if mask and case >= 6 else initial
            expected = int(case < 5 or (mask & ~after) == 0)
            queries = [(BASE + 0x853C, 1), (BASE + 0x17A80, player)] if mask and case >= 4 else []
            for site, offset in [(None, 0), *SITES]:
                calls.clear()
                cpu.mem_write(0x418AC, bytes([0xBA, initial, 0xDC]))
                write(reg.UC_MIPS_REG_SP, SP)
                write(reg.UC_MIPS_REG_RA, STOP)
                if site is None:
                    write(reg.UC_MIPS_REG_A0, 0xABCD0000 | mask)
                    write(reg.UC_MIPS_REG_A1, pointer)
                    start, end = BASE + 0xCDA0, STOP
                else:
                    put(entry + 16, pointer)
                    cpu.mem_write(entry + offset, bytes([mask]))
                    write(reg.UC_MIPS_REG_S0, entry)
                    write(reg.UC_MIPS_REG_V0, entry)
                    start, end = BASE + site - 4, BASE + site + 8
                cpu.emu_start(start, end, count=150)
                assert read(reg.UC_MIPS_REG_PC) == end and read(reg.UC_MIPS_REG_SP) == SP
                assert read(reg.UC_MIPS_REG_V0) == expected and calls == queries, (site, mask, case, calls)
                assert cpu.mem_read(0x418AC, 3) == bytes([0xBA, after, 0xDC])


def native():
    unit = (GAME / "src/init_B1B0.c").read_text()
    source = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct151 slot, *D_800417B0[3];
static u8 D_800418AC[3];
static s32 D_8002B078[3][4];
static struct137 record;
static int state, calls, redirect;
static s32 func_1000853C(u8 index) {
    calls += index == 1 ? 1 : 100;
    if (redirect) {
        record.unk0 = 2;
        record.unk4 = 1;
    }
    return state;
}
"""
    source += re.search(r"^s32 func_1000CDA0\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0] + "\n"
    source += r"""
static int run(void) {
    for (int mask = 0; mask < 256; mask++) {
        for (int c = 0; c < 9; c++) {
            record.unk0 = c == 1 ? -1 : 1;
            record.unk4 = c == 3 ? 0 : 2;
            D_800417B0[1] = c == 2 ? 0 : &slot;
            state = c == 4 ? 3 : 1;
            calls = 0;
            redirect = c == 8;
            D_8002B078[2][0] = c == 5 || redirect ? 32 : 0;
            int before = c == 7 ? 255 : 84;
            D_800418AC[1] = before;
            D_800418AC[2] = 8;
            int result = isChannelMaskCleared(mask, c ? &record : 0);
            int flags = mask && c >= 6 ? (redirect ? 11 : before | 3) : before;
            if (result != (c < 5 || !(mask & ~flags))) return 1;
            if (calls != (mask && c >= 4)) return 1;
            if (D_800418AC[1] != (redirect ? before : flags)) return 1;
            if (D_800418AC[2] != (redirect && mask ? 11 : 8)) return 1;
        }
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new in [("mask &= ~", "mask &= "), ("|= 3;", "|= 1;"), ("== 3)", "== 2)")]:
            assert source.count(old) == 1
            assert run("-O2", source.replace(old, new)) == 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x1000:0x1000+164048]
    linked = sections[".init"][1]
    assert linked == retail
    guest(retail)
    guest(linked)
    native()
    print("2048 direct and 8192 caller cases per image, 2304 per native profile, three controls")
