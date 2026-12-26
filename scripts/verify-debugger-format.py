"""Exercise the Debugger formatter through the variadic wrapper and the output callback."""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS64, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


BASE, SP, STOP = 0x16000000, 0x180000, 0x110000
OUT, FMT, STRING = 0x120000, 0x130000, 0x140000
TARGETS = {"build/src/debugger_257350.c.o": [("func_16001BB4", 1608, 14)]}


def guest(debugger, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS64)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(BASE, debugger)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(STRING, b"record\0")
    read, write = cpu.reg_read, cpu.reg_write

    def fail_output(cpu, pc, size, context):
        if not fail:
            return
        lengths.append(read(reg.UC_MIPS_REG_A2))
        if len(lengths) == fail:
            write(reg.UC_MIPS_REG_V0, 0)
            write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, fail_output, begin=BASE + 0x1B8C, end=BASE + 0x1B8C)
    fail = 0

    def run(fmt, args, expected):
        cpu.mem_write(OUT - 1, b"!" * 256)
        cpu.mem_write(FMT, fmt + b"\0")
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, OUT)
        write(reg.UC_MIPS_REG_A1, FMT)
        for i, value in enumerate(args):
            if i < 2:
                write(reg.UC_MIPS_REG_A2 + i, value & 0xFFFFFFFF)
            else:
                cpu.mem_write(SP + 8 + i * 4, struct.pack(">I", value & 0xFFFFFFFF))
        cpu.emu_start(BASE + 0x1B34, STOP, count=50000)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        n = read(reg.UC_MIPS_REG_V0)
        actual = cpu.mem_read(OUT - 1, len(expected) + 4)
        assert actual == b"!" + expected + b"\0\0!" and n == len(expected) + 1, (fmt, args, n, actual, expected)

    run(b"", [], b"")
    run(b"debug", [], b"debug")
    run(b"%%", [], b"%")
    run(b"%c:%s:%d", [65, STRING, -127], b"A:record:-127")
    run(b"%#x", [42], b"0x2a")
    run(b"%lld", [0, 1234], b"1234")
    run(b"%.2f", [0x3FF80000, 0], b"1.50")
    for width in range(-65, 66):
        run(b"<%*c>", [width, 81], b"<%*c>" % (width, 81))
        run(b"%*.*s", [width, 3, STRING], b"%*.*s" % (width, 3, b"record"))
        run(b"%+0*d", [abs(width), -23], b"%+0*d" % (abs(width), -23))

    # The retail literal run includes its NUL. The wrapper appends another.
    run(b"abc%n:", [STRING + 64], b"abc:")
    assert cpu.mem_read(STRING + 64, 4) == struct.pack(">I", 3)

    for fail in range(1, 7):
        lengths = []
        cpu.mem_write(OUT, b"!" * 128)
        cpu.mem_write(FMT, b"A%66cB\0")
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, OUT)
        write(reg.UC_MIPS_REG_A1, FMT)
        write(reg.UC_MIPS_REG_A2, 81)
        cpu.emu_start(BASE + 0x1B34, STOP, count=50000)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        assert lengths == [1, 32, 32, 1, 1, 2][:fail], lengths
        n = sum(lengths[:-1])
        assert read(reg.UC_MIPS_REG_V0) == n
        assert cpu.mem_read(OUT, n + 2) == (b"A" + b" " * 65 + b"QB")[:n] + b"\0!"


def native():
    unit = (GAME / "src/debugger_257350.c").read_text()
    parser = unit[unit.index("#define ATOI"):unit.index("#undef ATOI")]
    source = r"""
#include <ultra64.h>
#include "stdarg.h"
#include "structs.h"
#include "cbfd_function_names.h"
static u8 D_16004804[] = " +-#0", D_16004800[] = "hlL";
static s32 D_1600480C[] = {1, 2, 4, 8, 16};
static u8 D_16003C70[] = "                                ";
static u8 D_16003C94[] = "00000000000000000000000000000000";
static u8 output[160];
static int calls, fail, error;
static char *strchr(const char *p, int c) {
    while (*p && *p != c) p++;
    return *p == c ? (char *)p : 0;
}
static s32 collect(u8 *out, u8 *buf, u32 n) {
    if (++calls == fail) return 0;
    if (n > 32 || out + n > output + sizeof(output)) {error = 1; return 0;}
    while (n--) *out++ = *buf++;
    return (s32)out;
}
/* Bound the native provider to %c. Guest tests execute the full converter. */
static void func_160021FC(struct262 *s, va_list *args, u8 type, u8 *buf) {
    if (type != 'c' || s->width != 3 || s->length) error = 1;
    buf[0] = va_arg(*args, int);
    s->dest = buf;
    s->unkC = 1;
    s->padWidth = s->len = s->unk18 = s->unk1C = s->unk20 = 0;
}
""" + parser + r"""
static int format(u8 *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    calls = 0;
    int n = formatDebuggerText(collect, output, fmt, ap);
    va_end(ap);
    return n;
}
static int run(void) {
    for (int w = -65; w <= 65; w++) {
        int len = w < 0 ? -w : w ? w : 1;
        if (format((u8 *)"A%*.*cB", w, 3, 'Q') != len + 3 || error) return 1;
        if (output[0] != 'A' || output[len+1] != 'B' || output[len+2] != 0) return 1;
        for (int i = 1; i <= len; i++)
            if (output[i] != (i == (w < 0 ? 1 : len) ? 'Q' : ' ')) return 1;
    }
    const int totals[] = {0, 0, 1, 33, 65, 66, 67};
    for (fail = 1; fail <= 6; fail++)
        if (format((u8 *)"A%66.3cB", 'Q') != totals[fail] || calls != fail || error) return 1;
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
        for old, new in [("c = 32;", "c = 31;"), ("st.flags |= 4;", "st.flags |= 2;"),
                         ("st.pad2C += n;", "st.pad2C += n + 1;")]:
            assert parser.count(old) == 1
            assert run("-O2", source.replace(old, new)) == 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x255880:0x25A5D8], rom[0x1000:0x1000+164048]
    linked = sections[".debugger"][1], sections[".init"][1]
    assert linked == retail
    guest(*retail)
    guest(*linked)
    native()
    print("407 formatter cases per image, 137 per native profile, three controls")
