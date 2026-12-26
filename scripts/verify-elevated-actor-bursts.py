"""Exercise elevated bursts and the actor impact dispatcher."""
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

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {"build/src/game/generated_11C2B0.c.o": [("func_150F1D10", 992, 35)]}
ENTRY, CALLER, ACTOR = 0x150F1D10, 0x1507D754, 0x120000
CALLS = [0x151D5404, 0x151D5334, 0x151D5514, 0x150ADA20, 0x10010F88, 0x151D3FF4,
         0x150ADA68, 0x150ADA20, 0x151541B8, 0x1515080C, 0x15152190]


def bits(value):
    return int.from_bytes(struct.pack(">f", value), "big")


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    def provider(machine, pc, size, unused):
        assert pc == CALLS[len(calls)]
        calls.append(pc)
        a, b, c, d = [read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                       reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)]
        stack = read(reg.UC_MIPS_REG_SP)
        args = struct.unpack(">11I", cpu.mem_read(stack+16, 44))
        if pc == 0x150ADA20:
            write(reg.UC_MIPS_REG_V0, sound if len(calls) == 4 else radius)
        elif pc == 0x150ADA68:
            write(reg.UC_MIPS_REG_F0, bits(sample))
        elif pc == 0x10010F88:
            assert a == 0x2B6 + (sound & 8)
            assert args[1:4] == (11, 22, 33)
        elif pc in (0x1515080C, 0x15152190):
            point = pc == 0x1515080C
            assert cpu.mem_read(a+8, 12) == origin
            assert struct.unpack(">ii", cpu.mem_read(a, 8)) == ((3, 0) if point else (5, 3))
            assert d == (3 if point else 2)
            assert (args[9:11] if point else args[2:4]) == (channel, context)
            if point:
                assert cpu.mem_read(a+48, 8) == struct.pack(">ff", 2.0, 0.0)
                assert cpu.mem_read(a+64, 1) == b"\x0c"
        else:
            assert cpu.mem_read(a, 12) == origin
            if pc == 0x151541B8:
                assert b == bits(sample*4+12) and d == bits(200+radius % 56)
                assert args[1:3] == (channel, context)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for pc in set(CALLS):
        cpu.hook_add(UC_HOOK_CODE, provider, begin=pc, end=pc)
    origin = struct.pack(">fff", 11.5, 22.25, 33.75)
    actor = bytearray(0x32C)
    actor[4] = 74
    struct.pack_into(">fff", actor, 20, 11.5, 2.25, 33.75)
    struct.pack_into(">ff", actor, 0x14C, 1.0, 3.0)
    cpu.mem_write(ACTOR, bytes(actor))
    for route, sound, radius, sample in product(
            range(3), (0, 8), (0, 55, 56, 0x80000000, 0xFFFFFFFF), (0.0, 0.25, 0.75, 1.0)):
        channel, context = (255, 1) if route == 2 else (19, 7)
        calls = []
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, ACTOR if route else 0)
        write(reg.UC_MIPS_REG_A1, channel)
        write(reg.UC_MIPS_REG_A2, context)
        cpu.emu_start(CALLER if route == 2 else ENTRY, STOP, count=700)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        assert calls == (CALLS if route else [])
        assert cpu.mem_read(ACTOR, len(actor)) == actor
        if route == 2:
            assert read(reg.UC_MIPS_REG_V0) == 0
    print("80 direct including null and 40 dispatch cases")


HARNESS = r"""
static struct127 actor;
static u32 radius;
static int step, failed;
static f32 sample;
s32 D_800A18C0[3], D_800A18D8[2];
f32 D_800A18CC[3], D_800A18E0[2];
f32 D_800A18FC, D_800A1900, D_800A1904, D_800A1908;
f32 D_800A190C, D_800A1910, D_800A1914, D_800A1918;
static void check(int n) { if (++step != n) failed = 1; }
s32 func_150ADA20(void) {
    if (step == 3) { check(4); return 8; }
    check(8); return (s32)radius;
}
f32 func_150ADA68(void) { check(7); return sample; }
void func_151D5404(f32 *p,f32 a,f32 b,f32 c,s32 d,s32 e,u8 f,s32 g) {
    check(1); if (p[1] != 22) failed = 1; p[1] += 1;
}
void func_151D5334(f32 *p,f32 a,f32 b,f32 c,s32 d,u8 f,s32 g) { check(2); }
void func_151D5514(f32 *p,u8 f,s32 g) { check(3); }
u16 func_10010F88(s32 id,u16 a,s16 b,u8 c,s32 d,s16 x,s16 y,s16 z,s16 e,s16 f) {
    check(5); if (id != 0x2BE || y != 23) failed = 1; return 0;
}
void func_151D3FF4(f32 *p,u8 f,s32 g) { check(6); }
u8 *func_151541B8(f32 *p,f32 size,f32 b,f32 range,f32 c,u8 channel,s32 context) {
    check(9);
    if (size != sample*4+12 || range != 200+radius%56 || channel != 255 || context != 1) failed = 1;
    return 0;
}
void func_1515080C(ExtendedPointConfiguration161520 *p,s32 *a,f32 *b,s32 n,
    PointModifier161520 *m,s32 c,u8 d,u8 e,s8 f,void *g,f32 h,u8 i,u8 j,u8 k,s32 l) {
    check(10); if (p->identity != 12 || p->scale != 2 || n != 3 || p->position.unk4 != 23) failed = 1;
}
void func_15152190(BurstConfiguration15152190 *p,s32 *a,f32 *b,s32 n,f32 c,u8 d,u8 e,s32 f) {
    check(11); if (p->count != 5 || n != 2 || p->position.unk4 != 23) failed = 1;
}
static int run(void) {
    actor.y_position = 2; actor.xz_scale = 1; actor.y_scale = 3;
    func_150F1D10(0, 0, 0);
    if (step) return 1;
    for (int i=0; i<4096; i++) {
        radius = i & 1 ? ~((u32)i >> 1) : (u32)i >> 1;
        sample = (i % 257) / 256.0f;
        step = 0;
        func_150F1D10(&actor, 255, 1);
        if (failed || step != 11) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_11C2B0.c").read_text()
    start = source.index("void func_150F1D10(")
    body = source[start:source.index("\n}", start)+2]
    header = '#include <ultra64.h>\n#include "structs.h"\ns32 func_150ADA20(void);\nf32 func_150ADA68(void);\n'
    header += source[source.rindex("typedef struct {", 0, source.index("} ExtendedPointConfiguration161520;")):start]

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("MIN_RADIUS = 200", "MIN_RADIUS = 201"), ("RADIUS_COUNT = 56", "RADIUS_COUNT = 55"),
                     ("20.0f", "21.0f"), ("randomScale * 4.0f", "randomScale * 3.0f")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("4096 native bursts and null per profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    guest(text, data)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
