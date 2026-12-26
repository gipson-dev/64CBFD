"""Exercise positional sound scaling directly and via the new-handle wrapper."""
from itertools import product
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x10001000, 0x10002000, 0x180000
ENTRY, CALLER, GAIN, DISPATCH = 0x10010E78, 0x10010F88, 0x1000F6B8, 0x10010BE8
TARGETS = {"build/src/init_EB00.c.o": [("func_10010E78", 184, 4)]}


def guest(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(BASE, text)
    read, write = cpu.reg_read, cpu.reg_write
    regs = (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)

    def callback(machine, pc, size, unused):
        args = tuple(read(r) for r in regs)
        other = struct.unpack(">III", cpu.mem_read(read(reg.UC_MIPS_REG_SP)+16, 12))
        calls.append(pc)
        if pc == GAIN:
            assert args == (9, 0xFFFF8000, 123, 32767)
            assert other[1:] == (4000, 6000)
            cpu.mem_write(other[0], struct.pack(">I", packed))
            write(reg.UC_MIPS_REG_V0, gain)
        else:
            assert args == (handle, 0x345, scaled & 65535, packed & 127)
            assert other == (0xFFFFFFFD, (packed & 128) | flags, 0x5A)
            write(reg.UC_MIPS_REG_V0, 0xBEEF)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for pc in (GAIN, DISPATCH):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    cpu.mem_write(0x41FD9, b"\x5A")
    for entry, volume, gain, packed, flags in product(
            (ENTRY, CALLER), (0, 1, 32767, 32768, 65535),
            (0, 1, 32767, 32768, 65536, 0xFFFFFFFF),
            (0, 127, 128, 255, 0xFFFF0141), (0, 5, 128, 255)):
        calls = []
        handle = 0xABCD if entry == ENTRY else 0
        scaled = ((volume * gain) & 0xFFFFFFFF) >> 15
        args = [0x345, volume, 0xFFFFFFFD, flags, 9, 0xFFFF8000, 123, 32767, 4000, 6000]
        if entry == ENTRY:
            args.insert(0, handle)
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        for r, value in zip(regs, args):
            write(r, value)
        cpu.mem_write(SP+16, struct.pack(">"+"I"*(len(args)-4), *args[4:]))
        cpu.emu_start(entry, STOP, count=150)
        assert read(reg.UC_MIPS_REG_SP) == SP and read(reg.UC_MIPS_REG_PC) == STOP
        assert calls == ([GAIN, DISPATCH] if scaled else [GAIN])
        assert read(reg.UC_MIPS_REG_V0) == (0xBEEF if scaled else 0)
    print("600 direct and 600 caller cases")


HARNESS = """
static int run(void) {
    static const u32 gains[] = {0, 1, 32767, 32768, 65536, 0xFFFFFFFF};
    for (int i = 0; i < 6; i++)
    for (u32 volume = 0; volume < 65536; volume++) {
        gain = gains[i];
        packedValue = volume & 255;
        expected = (volume * gain) >> 15;
        calls = 0;
        u16 result = dispatchPositionalSound(17, 42, volume, -3, 5, 9, -10, 20, 30, 4000, 6000);
        if (failed || calls != (expected ? 2 : 1) || result != (expected ? 0xBEEF : 0)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/init_EB00.c").read_text()
    start = source.index("u16 func_10010E78(u16 handle")
    body = source[start:source.index("\n}", start)+2]
    header = """
#include <ultra64.h>
#include "cbfd_function_names.h"
static u8 D_80041FD9 = 90;
static u32 gain, expected;
static int calls, failed, packedValue;
s32 func_1000F6B8(s32 source, s16 x, s16 y, s16 z, void *out, s16 nearRange, s16 farRange) {
    if (++calls != 1 || source != 9 || x != -10 || y != 20 || z != 30 ||
        nearRange != 4000 || farRange != 6000) failed = 1;
    *(s32 *)out = packedValue;
    return (s32)gain;
}
u16 func_10010BE8(u16 handle, s32 sound, u16 volume, u8 pan, s16 pitch, u8 flags, u8 mode) {
    if (++calls != 2 || handle != 17 || sound != 42 || volume != (u16)expected ||
        pan != (packedValue & 127) || pitch != -3 || flags != ((packedValue & 128) | 5) ||
        mode != 90) failed = 1;
    return 0xBEEF;
}
"""

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [(">> 15", ">> 14"), ("scaled != 0", "(u16)scaled != 0"),
                     ("packed & 0x7F", "packed & 0x3F"), ("packed & 0x80", "packed & 0x40")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("393216 native cases per profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text = sections[".init"][1]
    assert text == rom[0x1000:0x1000+164048]
    guest(text)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
