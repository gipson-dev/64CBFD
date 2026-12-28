"""Verify the scale matrix ABI, IDO scheduling and the complete retail slot."""
import csv
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                               UC_MIPS_REG_A3, UC_MIPS_REG_RA)

ENTRY = 0x150A7CB0
NAME = "func_150A7CB0"
WORDS = (0, 0x80000000, 1, 0x3f800000, 0xbfa00000, 0x7f7fffff, 0x7f800000, 0x7fc12345)


def check_guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10000, 0x2000)
    cpu.mem_write(0x10000, code)
    for x in WORDS:
        for y in WORDS:
            for z in WORDS:
                cpu.mem_write(0x11000, b"\xa5" * 72)
                for reg, value in zip((UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                                       UC_MIPS_REG_A3, UC_MIPS_REG_RA),
                                      (0x11004, x, y, z, 0x10100)):
                    cpu.reg_write(reg, value)
                cpu.emu_start(0x10000, 0x10100, count=24)
                expected = [0] * 16
                expected[::5] = [x, y, z, 0x3f800000]
                assert cpu.mem_read(0x11000, 72) == (
                    b"\xa5" * 4 + struct.pack(">16I", *expected) + b"\xa5" * 4)


def verify(tmp):
    target = "build/src/game_D5160.c.o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + target + ".compact " in line]
    assert "-O2" in args and "-g3" not in args
    obj = tmp / "scale.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / target, NAME)
    assert not refs and not bindings and len(code) == len(fitted) == 76
    assert code[:64] == fitted[:64]
    assert struct.unpack_from(">3I", code, 64) == (0xac800038, 0x03e00008, 0xe484003c)
    assert struct.unpack_from(">3I", fitted, 64) == (0xe484003c, 0x03e00008, 0xac800038)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [64, 72]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    at = elf_slot_offset(elf, ENTRY, 80)
    assert elf[at:at+80] == fitted + bytes(4) == rom[0xd5160:0xd51b0]
    jal = struct.pack(">I", 0x0c000000 | (ENTRY >> 2 & 0x03ffffff))
    sites = [m.start() for m in re.finditer(re.escape(jal), rom) if m.start() % 4 == 0]
    assert sites == [0x45508, 0x45570, 0x455ec, 0x67c38, 0x6be5c, 0xbd96c,
                     0x1408a0, 0x14092c, 0x141e30, 0x1b2134]
    for pos in sites:
        call = elf_slot_offset(elf, pos + 0x14fd2b50 - 4, 12)
        assert elf[call:call+12] == rom[pos-4:pos+8]
    check_guest(code)
    check_guest(fitted)
    print("10 linked call windows, 512 raw and 512 fitted guest matrices passed", flush=True)


DRIVER = r"""
static int run(void) {
    u32 samples[] = {SAMPLES};
    struct { u32 before; f32 matrix[4][4]; u32 after; } out;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            for (int k = 0; k < 8; k++) {
                __builtin_memset(&out, 0xa5, sizeof(out));
                func_150A7CB0(out.matrix, unpackElementScale(samples[i]),
                              unpackElementScale(samples[j]), unpackElementScale(samples[k]));
                if (out.before != 0xa5a5a5a5 || out.after != out.before) return 1;
                u32 expected[] = {samples[i], samples[j], samples[k], 0x3f800000};
                for (int r = 0; r < 4; r++)
                    for (int c = 0; c < 4; c++) {
                        u32 word;
                        __builtin_memcpy(&word, &out.matrix[r][c], 4);
                        if (word != (r == c ? expected[r] : 0)) return 2;
                    }
            }
    return 0;
}
"""


def native(tmp):
    caller = (GAME / "src/game/generated_6B320.c").read_text()
    helper = re.search(r"static f32 unpackElementScale.*?^}", caller, re.M | re.S)[0]
    header = (GAME / "include/functions.h").read_text()
    prototype, = [line for line in header.splitlines() if NAME in line]
    driver = tmp / "caller.c"
    driver.write_text('#include <ultra64.h>\n#define memcpy __builtin_memcpy\n' +
                      prototype + "\n" + helper + "\n" +
                      DRIVER.replace("SAMPLES", ", ".join(map(hex, WORDS))) + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "native"
        subprocess.run(native_command(opt) + ["-mstackrealign", driver, GAME / "src/game_D5160.c",
                       "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print("512 native matrices at each of -O0, -O2 and -O3 passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
        native(Path(folder))
