"""Check actor motion rate, including the mode re-read after clip selection."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                                UC_MIPS_REG_A3, UC_MIPS_REG_PC, UC_MIPS_REG_SP,
                                UC_MIPS_REG_S0, UC_MIPS_REG_F0)

NAME = 'func_1505841C'
ENTRY = 0x1505841C
OBJ = 'build/src/game_83300.c.o'


def guest(rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, rom[0x2275E0:0x255880])
    cpu.mem_write(0x1505E650, bytes.fromhex('03e0000800000000'))
    actor, motion, stack = 0x120000, 0x130000, 0x180000
    read, write = cpu.reg_read, cpu.reg_write
    calls = []

    def clip(uc, pc, size, data):
        assert read(UC_MIPS_REG_A0) == actor
        assert uc.mem_read(read(UC_MIPS_REG_SP)+16, 12) == bytes(12)
        calls.append((read(UC_MIPS_REG_A1), read(UC_MIPS_REG_A2), read(UC_MIPS_REG_A3)))
        uc.mem_write(actor+0x246, bytes([after]))

    cpu.hook_add(UC_HOOK_CODE, clip, begin=0x1505E650, end=0x1505E650)
    rows = []
    for i in range(2048):
        site = (0x15056C50, 0x15058318)[i % 2]
        mode = (i // 2) % 256
        after = (mode, 255, 0, mode)[i // 512]
        timer = (-1, 0, 8192, 32768, 49152)[i % 5]
        index = (i // 5) % 3
        speed = (0, 1, 2, 15, 47)[i % 5]
        flags = 16 if i % 7 < 3 else 0
        height = i % 3
        special = 13 if i % 11 == 0 else 0
        buf = bytearray(812)
        buf[0x246], buf[0x249], buf[0x223], buf[0x250] = mode, 37, special, 0x85
        buf[0x1D0] = 0xFC
        struct.pack_into('>H', buf, 0x244, 0xFEDC)
        struct.pack_into('>H', buf, 0x22C, flags)
        for offset, value in ((0x28, height), (0x3C, speed), (0x14C, 2)):
            struct.pack_into('>f', buf, offset, value)
        struct.pack_into('>I', buf, 0x2D0, motion)
        cpu.mem_write(actor, bytes(buf))
        cpu.mem_write(motion+8, struct.pack('>f', -3))
        cpu.mem_write(motion+24, struct.pack('>f', 16))
        cpu.mem_write(0x419A0, bytes([index]))
        cpu.mem_write(0x418B0, bytes(192))
        cpu.mem_write(0x418B0+64*index, struct.pack('>i', timer))
        cpu.mem_write(stack+0x158, struct.pack('>f', 1.75))
        write(UC_MIPS_REG_A0, actor)
        write(UC_MIPS_REG_A1, 0)
        write(UC_MIPS_REG_S0, actor)
        write(UC_MIPS_REG_F0, struct.unpack('>I', struct.pack('>f', speed))[0])
        write(UC_MIPS_REG_SP, stack)
        calls.clear()
        cpu.emu_start(site, site+8, count=200)
        assert read(UC_MIPS_REG_PC) == site+8 and read(UC_MIPS_REG_SP) == stack
        assert len(calls) == 1
        buf[0x246] = after
        assert cpu.mem_read(actor, len(buf)) == buf
        result, = struct.unpack('>I', cpu.mem_read(motion+8, 4))
        rows.append((mode, after, timer, index, speed, flags, height, special, i % 2,
                     *calls[0], result))
    return rows


HARNESS = """
#include <ultra64.h>
#include "structs.h"
static const u32 rows[][13] = {
#include "rows.inc"
};
static struct127 actor;
static struct197 motion;
static u32 calls, error;
static const u32 *r;
u8 D_800419A0;
s32 D_800418B0[48];
f32 D_80099468=0.000390625f,D_8009946C=0.1f,D_80099470=0.4f,D_80099474=0.1f;
static u32 bits(f32 x) { union {f32 f; u32 u;} v; v.f=x; return v.u; }
void func_1505E650(struct127 *a,u16 clip,f32 rate,f32 blend,f32 x,f32 y,s32 z) {
    calls++;
    if (a!=&actor || clip!=r[9] || bits(rate)!=r[10] || bits(blend)!=r[11] || x || y || z) error=1;
    a->unk246=r[1];
}
BODY
__attribute__((force_align_arg_pointer)) void _start(void) {
    u32 i,j;
    for(i=0;i<sizeof(rows)/sizeof(rows[0]);i++) {
        r=rows[i]; calls=0;
        actor.unk246=r[0]; actor.unk249=37; actor.unk244=-292; actor.unk1D0=-4;
        actor.unk223=r[7]; actor.unk250=0x85; actor.unk22C=r[5]; actor.unk28=r[6];
        actor.xz_velocity=r[4]; actor.xz_scale=2; actor.unk2D0=&motion;
        motion.unk8=-3; motion.unk18=16;
        for(j=0;j<48;j++) D_800418B0[j]=0;
        D_800419A0=r[3]; D_800418B0[16*r[3]]=r[2];
        func_1505841C(&actor,r[8]?1.75f:0.0f);
        if (calls!=1 || bits(motion.unk8)!=r[12]) error=1;
    }
    __asm__ volatile("int $0x80"::"a"(1),"b"(error):"memory");
    __builtin_unreachable();
}
"""


def verify():
    check_compiler({OBJ: [(NAME, 468, 13)]})
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    for pc, size in ((ENTRY, 468), (0x15056C50, 8), (0x15058318, 8)):
        pos = elf_slot_offset(elf, pc, size)
        start = pc - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == rom[start:start+size]
    rows = guest(rom)
    src = (GAME / 'src/game_83300.c').read_text()
    body = src[src.index('void func_1505841C(struct127 *actor'):].split('\n}', 1)[0] + '\n}'
    with tempfile.TemporaryDirectory(dir='/tmp') as td:
        d = Path(td)
        (d/'rows.inc').write_text(''.join('{' + ','.join(map(str, row)) + '},\n' for row in rows))
        for opt in ('-O0', '-O2', '-O3'):
            variants = [body]
            if opt == '-O2':
                variants.extend([body.replace('10.0f', '9.0f'), body.replace('[16]', '[15]'),
                                 body.replace('>= 0.0f', '> 0.0f')])
            for i, variant in enumerate(variants):
                (d/'test.c').write_text(HARNESS.replace('BODY', variant))
                subprocess.run(native_command(opt)+[d/'test.c', '-o', d/'native'], cwd=GAME.parent, check=True)
                assert subprocess.run([d/'native']).returncode == int(i != 0), (opt, i)
    print(len(rows), 'cases per profile, three negative controls, zero guards')


if __name__ == '__main__':
    verify()
