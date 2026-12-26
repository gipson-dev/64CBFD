"""Verify effect callback 20 with its original dispatch window and cosine lookup."""
import itertools
import re
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game_2062D0.c"
CALL, END = 0x1513D074, 0x1513D0A8


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    assert cpu.mem_read(0x89D60 + 20*4, 4) == struct.pack(">I", 0x151DADA0)
    table = struct.unpack(">65f", cpu.mem_read(0x9A220, 260))
    bias, = struct.unpack(">f", cpu.mem_read(0xAB4B0, 4))
    count = 0
    for phase, rate, ticks in itertools.product(range(256), (-128, -1, 0, 1, 127),
                                                 (0, 1, 3, -1, -2147483648, 2147483647)):
        prior = count & 1
        buf = bytearray([0xA5]*0x11C)
        struct.pack_into(">Bb2xff", buf, 0x110, phase, rate, 1.75, -0.625)
        cpu.mem_write(0x100000, bytes(buf))
        cpu.mem_write(0xBE9E4, struct.pack(">i", ticks))
        for r, val in ((reg.UC_MIPS_REG_SP, 0x180000), (reg.UC_MIPS_REG_V0, 20),
                       (reg.UC_MIPS_REG_A0, 0x100000), (reg.UC_MIPS_REG_A3, prior)):
            cpu.reg_write(r, val)
        cpu.emu_start(CALL, END, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x180000
        assert cpu.reg_read(reg.UC_MIPS_REG_A0) == 0x100000
        assert cpu.reg_read(reg.UC_MIPS_REG_A3) == prior
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
        buf[0x110] = (phase + rate*ticks) & 255
        angle = (buf[0x110] - 64) & 255
        x = angle % 128
        wave = table[min(x, 128-x)]
        if 64 <= angle < 192:
            wave = -wave
        struct.pack_into(">ff", buf, 0x4C, f32(1.75*wave)+1, bias-f32(-0.625*wave))
        assert cpu.mem_read(0x100000, len(buf)) == buf, (phase, rate, ticks)
        count += 1
    print(count, "dispatch cases")
    return table, bias


DRIVER = r"""
#include <ultra64.h>
#include "cbfd_function_names.h"
static s32 D_800BE9E4;
static f32 D_800AB4B0 = @bias;
static f32 D_8009A220[] = { @table };
@lookup
@callback
typedef struct {
    u8 head[0x4C];
    f32 x, y;
    u8 pad[0xBC];
    PhaseScaleState state;
} Record;
_Static_assert(__builtin_offsetof(Record, state) == 0x110, "state offset");
static int run(void) {
    static s32 steps[] = {0,1,3,-1,(-2147483647-1),2147483647};
    Record r = {0};
    r.state.firstScale = 1.75f;
    r.state.secondScale = -0.625f;
    for (int i = 0; i < 6; i++) {
        D_800BE9E4 = steps[i];
        for (int rate = -128; rate <= 127; rate++) {
            for (int phase = 0; phase < 256; phase++) {
                r.state.phase = phase;
                r.state.rate = rate;
                int next = (u8)(phase + (long long)rate * steps[i]);
                int angle = (next+192) & 255;
                int index = angle % 128;
                f32 wave = D_8009A220[index > 64 ? 128-index : index];
                if (angle >= 64 && angle < 192) wave = -wave;
                if (updateEffectPhaseScales((u8 *)&r) != 1 || r.state.phase != next) return 1;
                if (r.x != wave*1.75f+1.0f || r.y != D_800AB4B0-wave*(-0.625f)) return 2;
            }
        }
    }
    return 0;
}
"""


def native(table, bias, tmp):
    source = (GAME / SOURCE).read_text()
    start = source.rindex("typedef struct {", 0, source.index("} PhaseScaleState;"))
    callback = source[start:source.index("\n}", source.index("s32 func_151DADA0(", start))+2]
    lookup = re.search(r"^f32 func_151423D8\(u8 angle\) \{.*?^}",
                       (GAME / "src/game_16EE20.c").read_text(), re.M | re.S)[0]
    program = DRIVER.replace("@lookup", lookup).replace("@callback", callback)
    program = program.replace("@bias", bias.hex()).replace("@table", ", ".join(x.hex() for x in table))
    exe = tmp / "check"
    for opt in ("-O0", "-O2", "-O3"):
        for src, expected in ((program, 0), (program.replace("phase - 64", "phase - 63"), 2),
                              (program.replace("phase +=", "phase -="), 1)):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=(src + START).encode(), check=True)
            assert subprocess.run([exe]).returncode == expected
    print("393216 native cases and two controls per profile")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler({"build/" + SOURCE + ".o": [("func_151DADA0", 136, 5)],
                    "build/src/game_16EE20.c.o": [("func_151423D8", 108, 4)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(*guest(text, data), Path(folder))
