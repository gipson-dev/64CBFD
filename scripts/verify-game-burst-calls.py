"""Compare retail MIPS burst, camera, matrix and direction calls with native32 C."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command


def guest():
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
    from unicorn import mips_const as m

    rom = (ROOT / "conker/conker.us.bin").read_bytes()
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    u.mem_map(0, 0x100000)
    u.mem_map(0x15000000, 0x200000)
    u.mem_write(0x15000000, rom[0x2D4B0:0x22D4B0])
    u.mem_write(0x82B20, rom[0x2275E0:0x2575E0])
    u.reg_write(m.UC_MIPS_REG_CP0_STATUS, u.reg_read(m.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    base, target, sp = 0x20000, 0x30000, 0x60000
    values = []
    calls = []

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    def word(addr):
        return int.from_bytes(u.mem_read(addr, 4), "big")

    def observe(cpu, pc, size, user):
        calls.append(pc)
        stack = cpu.reg_read(m.UC_MIPS_REG_SP)
        args = [cpu.reg_read(m.UC_MIPS_REG_A0 + i) for i in range(4)]
        args.extend(word(stack + i*4) for i in range(4, 16))
        if pc == 0x15152190:
            values.extend(struct.unpack(">15I", cpu.mem_read(args[0], 60)))
            values.extend(args[1:8])
        elif pc == 0x15157DEC:
            values.extend(struct.unpack(">5I", cpu.mem_read(args[1], 20)))
            values.extend(struct.unpack(">3I", cpu.mem_read(args[0]+0x54, 12)))
        elif pc == 0x15124AB4:
            values.extend([word(args[0]+0x3A0), word(args[0]+0x398)])
        elif pc == 0x151239CC:
            values.append(args[1])
        elif pc == 0x150ADA68:
            cpu.reg_write(m.UC_MIPS_REG_F0, bits(0.25 if len(calls) == 1 else 0.75))
        elif pc == 0x150ADA20:
            cpu.reg_write(m.UC_MIPS_REG_V0, (0x80000000 + seed * 73 + len(calls)) & 0xffffffff)
        elif pc == 0x151D9014:
            values.extend(struct.unpack(">3I", cpu.mem_read(args[1], 12)))
            values.extend(args[2:])

    for pc in [0x15152190, 0x15157DEC, 0x15124AB4, 0x151239CC, 0x150ADA68, 0x150ADA20, 0x151D9014]:
        u.mem_write(pc, struct.pack(">II", 0x03e00008, 0))
        u.hook_add(UC_HOOK_CODE, observe, begin=pc, end=pc)

    def run(entry, *args):
        calls.clear()
        u.reg_write(m.UC_MIPS_REG_RA, 0x15000000)
        u.reg_write(m.UC_MIPS_REG_SP, sp)
        for i, value in enumerate(args):
            if i < 4:
                u.reg_write(m.UC_MIPS_REG_A0+i, value & 0xffffffff)
            else:
                u.mem_write(sp+4*i, struct.pack(">I", value & 0xffffffff))
        u.emu_start(entry, 0x15000000, count=256)
        if u.reg_read(m.UC_MIPS_REG_PC) != 0x15000000:
            raise ValueError("Guest did not return")

    for seed in range(64):
        xyz = (seed-31., seed+0.5, -seed-1.)
        u.mem_write(base, struct.pack(">fff", *xyz))
        for entry in (0x1513A48C, 0x151DCDE0):
            run(entry, base, seed*4+3, -seed)
        u.mem_write(base+0x380, struct.pack(">fff", xyz[0], 0., xyz[1]))
        u.mem_write(base+0x3D4, struct.pack(">I", target))
        u.mem_write(base+0x670, b"ABCD")
        u.mem_write(base+0x73C, b"AB")
        u.mem_write(target+0x198, b"A")
        run(0x151254F4, base, seed % 26)
        values.extend([word(base+0x3D0)-0x800CC2D0, word(base+0x670),
                       int.from_bytes(u.mem_read(base+0x73C, 2), "big"), u.mem_read(target+0x198, 1)[0]])
        run(0x150FB188, base)
        values.append(u.reg_read(m.UC_MIPS_REG_V0))
        run(0x151B4EA4, base, *map(bits, xyz), seed, 255-seed)
        if calls != [0x150ADA68, 0x150ADA20, 0x150ADA20, 0x150ADA68, 0x150ADA20, 0x151D9014]:
            raise ValueError("Random draw order mismatch")
    return values

def native(values):
    harness = """
#include <ultra64.h>
#include "game/actor_parts.h"
#include "translation_units/camera_target.c"
#include "resource_matrix.c"
#include "reversed_direction.c"

static const u32 expected[] = {VALUES};
static u32 cursor, error, seed, draw;
static struct108 camera;
struct127 D_800CC2D0[26];
s32 D_800A4260, D_800AB550;
f32 D_800A4264, D_800AB554;
f32 D_800A4954=-1.0040000677f, D_800A4958=0.2540000081f, D_800A495C=23.44600105f;
f32 D_800AB55C=-0.6930000186f, D_800AB560=0.3040000200f, D_800AB564=25.7140007f;
f32 D_800AA3D8=1.7f, D_800AA3DC=0.4970000088f;

void func_1513A48C(Position161520 *, u8, s32);
void func_151DCDE0(Position161520 *, u8, s32);
static void check(u32 x) {
    if (cursor >= sizeof(expected)/4 || expected[cursor]!=x) error=cursor%77+1;
    ++cursor;
}
static void number(f32 f) { union {f32 f; u32 i;} v={f}; check(v.i); }
static u32 pair(s16 high, s16 low) { return ((u32)(u16)high<<16)|(u16)low; }
void func_15152190(Configuration161520 *p,s32 *id,f32 *scale,s32 n,f32 h,u8 mode,u8 channel,s32 ctx) {
    check(p->count); check(p->countRange);
    number(p->position.x); number(p->position.y); number(p->position.z);
    check(pair(p->angle,p->angleRange)); check(pair(p->pitch,p->pitchRange));
    number(p->speed); number(p->speedRange); number(p->vertical); number(p->verticalRange);
    check(pair(p->lifetime,p->lifetimeRange));
    number(p->scale); number(p->scaleRange); number(p->spread);
    check(id==&D_800A4260 ? 0x800A4260 : id==&D_800AB550 ? 0x800AB550 : 0);
    check(scale==&D_800A4264 ? 0x800A4264 : scale==&D_800AB554 ? 0x800AB554 : 0);
    check(n); number(h); check(mode); check(channel); check(ctx);
}
void func_15124AB4(struct108 *c) { number(c->unk3A0); number(c->unk398); }
s32 func_151239CC(struct108 *c, s32 index) { check(index); return 0; }
void func_15157DEC(u8 *object,void *packet) {
    for(int i=0;i<5;i++) number(((f32 *)packet)[i]);
    for(int i=0;i<3;i++) number(((f32 *)(object+0x54))[i]);
}
f32 func_150ADA68(void) { return ++draw==1 ? 0.25f : 0.75f; }
s32 func_150ADA20(void) { return (s32)(0x80000000u+seed*73+(++draw)); }
void *func_151D9014(f32 *pos,f32 *v,u8 selector,f32 x,s16 t,u8 alpha,f32 y,u8 kind,
                   f32 a,f32 b,u8 c,s32 d,u8 e,u8 f,u8 mode,s32 g) {
    for(int i=0;i<3;i++) number(v[i]);
    check(selector); number(x); check(t); check(alpha); number(y); check(kind);
    number(a); number(b); check(c); check(d); check(e); check(f); check(mode); check(g);
    return 0;
}
static int exercise(void) {
    for(seed=0;seed<64;seed++) {
        Position161520 pos={(s32)seed-31,seed+0.5f,-(s32)seed-1};
        func_1513A48C(&pos,seed*4+3,-(s32)seed);
        func_151DCDE0(&pos,seed*4+3,-(s32)seed);
        camera.unk380=pos.x; camera.unk388=pos.y; camera.unk3D4=D_800CC2D0;
        camera.unk3D4->unk198=65; camera.unk73C=1; camera.unk670=1;
        func_151254F4(&camera,seed%26);
        check((u32)camera.unk3D0-(u32)D_800CC2D0); number(camera.unk670);
        check(camera.unk73C); check(camera.unk3D4->unk198);
        check(func_150FB188((u8 *)&camera));
        draw=0;
        func_151B4EA4(&pos.x,pos.x,pos.y,pos.z,seed,255-seed);
        if (draw!=5) return 90;
        if (error) return error;
    }
    return cursor==sizeof(expected)/4 ? 0 : 91;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(exercise()) : "memory");
}
"""
    game = ROOT / "conker/src/game"
    with tempfile.TemporaryDirectory() as folder:
        src = Path(folder) / "calls.c"
        exe = src.with_suffix(".out")
        src.write_text(harness.replace("VALUES", ",".join(map(hex, values))))
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", "-I", game, src,
                game / "translation_units/actor_point_burst.c", game / "generated_20A290.c",
                "-o", exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    results = guest()
    native(results)
    print(f"{len(results)} retail observations matched across three native profiles")
