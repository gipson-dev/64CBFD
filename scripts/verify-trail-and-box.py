"""Verify box dimension setup and timed trail sampling through retail callers."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

TRAIL, BOX, DISPATCH = 0x151BD750, 0x150492CC, 0x15134E48
SP, STOP = 0x801F0000, 0x151FFF00
SITES = [0x15002078, 0x150022C8, 0x150AB498, 0x150AB538]
OWNER = "src/game/generated_1E73B0.c"


def bits(x):
    return struct.unpack(">I", struct.pack(">f", x))[0]


def single(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    game = rom[0x2D4B0:0x2275E0]
    cpu.mem_write(0x15000000, game)
    cpu.mem_write(0x82B20, rom[0x2275E0:0x255880])
    jal = 0x0C000000 | ((BOX >> 2) & 0x3FFFFFF)
    assert [0x15000000 + i*4 for i, (w,) in enumerate(struct.iter_unpack(">I", game))
            if w == jal] == SITES
    for addr, size in [(BOX, 132), (TRAIL, 76), (DISPATCH, 0x4A4)] + [(s, 8) for s in SITES]:
        offset = elf_slot_offset(elf, addr, size)
        assert elf[offset:offset+size] == cpu.mem_read(addr, size)
    assert cpu.mem_read(0x89B5C + 12, 4) == struct.pack(">I", TRAIL)
    read, write = cpu.reg_read, cpu.reg_write
    fallback, = struct.unpack(">f", cpu.mem_read(0x99080, 4))
    factor, bias = struct.unpack(">ff", cpu.mem_read(0xAA860, 8))
    count = 0
    for site, x, y, z in product(SITES, (-32., -0., 0., 0.125, 77.),
                                  (-1., 0., 32000.), (-14., 0., 3.75)):
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_F12, bits(x))
        write(reg.UC_MIPS_REG_F14, bits(y))
        write(reg.UC_MIPS_REG_A2, bits(z))
        cpu.mem_write(0xCC21C, b"\xA5"*40)
        cpu.emu_start(site, site + 8, count=64)
        assert read(reg.UC_MIPS_REG_PC) == site + 8 and read(reg.UC_MIPS_REG_SP) == SP
        divisor = x or fallback
        values = struct.pack(">8f", x, y, z, x/2, y/2, z/2, y/divisor, z/divisor)
        assert cpu.mem_read(0xCC21C, 40) == b"\xA5"*4 + values + b"\xA5"*4
        count += 1
    print("box calls", count, flush=True)
    seen = []

    def enter(cpu, pc, *_):
        assert read(reg.UC_MIPS_REG_A0) == 0x80120000
        seen.append(pc)

    cpu.hook_add(UC_HOOK_CODE, enter, begin=TRAIL, end=TRAIL)
    actor = bytearray(0x200)
    struct.pack_into(">I", actor, 0, 1)
    struct.pack_into(">I", actor, 0x1D4, 0x80140000)
    cpu.mem_write(0x130000, bytes(actor))
    count = 0
    for ticks, step in product((-32768, -32767, -1, 0, 1, 32765, 32767), (-4, 0, 1, 3, 7)):
        trail = bytearray(0x90)
        struct.pack_into(">I", trail, 0x10, 1)
        struct.pack_into(">I", trail, 0x1C, 0x80130000)
        trail[0x48], trail[0x51] = 3, 255
        struct.pack_into(">h", trail, 0x54, 100)
        struct.pack_into(">h", trail, 0x80, ticks)
        cpu.mem_write(0x120000, bytes(trail))
        cpu.mem_write(0xBE9E4, struct.pack(">i", step))
        cpu.mem_write(0xBE9A4, struct.pack(">f", 1.))
        for i in range(3):
            seen.clear()
            write(reg.UC_MIPS_REG_A0, 0x80120000)
            write(reg.UC_MIPS_REG_SP, SP)
            write(reg.UC_MIPS_REG_RA, STOP)
            cpu.emu_start(DISPATCH, STOP, count=512)
            assert seen == [TRAIL] and read(reg.UC_MIPS_REG_PC) == STOP
            assert read(reg.UC_MIPS_REG_SP) == SP
            struct.pack_into(">h", trail, 0x54, 100 - (i+1)*step)
            struct.pack_into(">f", trail, 0x74, single(ticks * 2 * factor) + bias)
            ticks = (ticks + step + 32768) % 65536 - 32768
            struct.pack_into(">h", trail, 0x80, ticks)
            actual = cpu.mem_read(0x120000, len(trail))
            assert actual == trail, [j for j, v in enumerate(actual) if v != trail[j]]
            count += 1
    print("trail ticks", count, flush=True)


def native():
    src = (GAME / OWNER).read_text()
    trail = src[src.rindex("typedef struct {", 0, src.index("} TimedTrail151BD750;")):
                src.index("\n}", src.index("f32 func_151BD750("))+2]
    src = (GAME / "src/game_76710.c").read_text()
    box = src[src.index("void func_150492CC("):src.index("\n}", src.index("void func_150492CC("))+2]
    code = r"""
#include "game/trail.h"
f32 D_800AA860 = 0.001f, D_800AA864 = 0.04000000283122063f, D_80099080 = 0.001f;
s32 D_800BE9E4;
f32 D_800CC220, D_800CC224, D_800CC228, D_800CC22C;
f32 D_800CC230, D_800CC234, D_800CC238, D_800CC23C;
""" + trail + "\n" + box + r"""
_Static_assert(__builtin_offsetof(TimedTrail151BD750, ticks) == 0x80, "counter");
static int run(void) {
    TimedTrail151BD750 t = {0};
    for (int i = -32768; i <= 32767; ++i) {
        t.ticks = i;
        D_800BE9E4 = (i & 1) ? 4 : -3;
        f32 expected = (i + i) * D_800AA860 + D_800AA864;
        if (func_151BD750(&t.trail) != expected || t.ticks != (s16)(i + D_800BE9E4)) return 1;
    }
    for (int i = -128; i <= 128; ++i) {
        f32 x = i * 0.25f, y = 32000, z = 11 - i;
        f32 d = x == 0 ? D_80099080 : x;
        func_150492CC(x, y, z);
        if (D_800CC220 != x || D_800CC224 != y || D_800CC228 != z ||
            D_800CC22C != x * 0.5f || D_800CC230 != y * 0.5f || D_800CC234 != z * 0.5f ||
            D_800CC238 != y/d || D_800CC23C != z/d) return 2;
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path, exe = Path(folder)/"test.c", Path(folder)/"test"

        def run(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(code, opt) == 0
        for old, new, result in [("ticks * 2", "ticks * 3", 1), ("width / 2", "width / 4", 2),
                                 ("width = D_80099080", "width = 1.0f", 2)]:
            assert old in code and run(code.replace(old, new), "-O2") == result
    print("native 65536 counters and 257 boxes per profile, three controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_151BD750", 76, 6)],
                    "build/src/game_76710.c.o": [("func_150492CC", 132, 18)]})
    guest()
    native()
