"""Verify the splash emitter, all 16 direct caller sites and the owner tail."""

import itertools
import runpy
import struct
import subprocess as sp
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn.mips_const import (
    UC_MIPS_REG_0,
    UC_MIPS_REG_A0,
    UC_MIPS_REG_F0,
    UC_MIPS_REG_PC,
    UC_MIPS_REG_RA,
    UC_MIPS_REG_SP,
    UC_MIPS_REG_V0,
)
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command

if not __debug__:
    raise SystemExit("Enable assertions")
check_compiler(
    {
        "build/src/game_2062D0.c.o": [
            ("func_151D9B8C", 804, 15),
            ("func_151DC484", 536, 12),
        ]
    }
)
read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))[
    "read_elf"
]
sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
text, data = sections[".game"][1], sections[".game_data"][1]

rom = (GAME / "conker.us.bin").read_bytes()
pc = 0x151D9B8C
assert text == rom[0x2D4B0:0x2275E0]
assert data == rom[0x2275E0:0x255880]
assert text[0x1DC69C:0x1DC6A0] == bytes(4)
word = lambda n: struct.pack(">I", n & 0xFFFFFFFF)
sites = [
    i + 0x15000000 - 0x2D4B0
    for i in range(0x2D4B0, 0x2275E0, 4)
    if rom[i : i + 4] == word(0xC000000 | ((pc >> 2) & 0x3FFFFFF))
]

assert [i for i in range(0, len(rom), 4) if rom[i : i + 4] == word(pc)] == []
u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
u.mem_map(0, 0x200000)
u.mem_map(0x15000000, 0x200000)
u.mem_map(0x10000000, 0x30000)
u.mem_write(0x10000000, rom[:0x2D4B0])
u.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
u.mem_write(0x82B20, rom[0x2275E0 : 0x2275E0 + 0x2E2A0])
S = 0x801F0000
P = 0x80110000
state = P + 0x400
obj = P + 0x800
dest = P + 0xA00
pack = struct.pack
put = lambda a, b: u.mem_write(a & 0x1FFFFFFF, b)
get = lambda a, n: bytes(u.mem_read(a & 0x1FFFFFFF, n))


assert len(sites) == 16
rng, spawn, triangle, norm, dot, alloc, copy = (
    0x150ADA20,
    0x1513C650,
    0x15144E80,
    0x15145128,
    0x15144A74,
    0x15149130,
    0x10022EC0,
)
bits = lambda f: int.from_bytes(pack(">f", f), "big")
point = pack(">3f", 3, -4, 5)
put(P, point)


def hook(u, addr, *_):
    a, b, c, e = [u.reg_read(UC_MIPS_REG_A0 + i) & 0xFFFFFFFF for i in range(4)]
    sp = u.reg_read(UC_MIPS_REG_SP)
    assert addr == events.pop(0), (case, hex(addr))
    v = 0
    if addr == rng:
        v = ints.pop(0)
    if addr == spawn:
        assert (b, c, e) == (0, 0, state)
        assert get(sp + 16, 48) == stack, (case, get(sp + 16, 48).hex(), stack.hex())
        data = get(a, 40)
        assert data[:33] + data[34:38] == desc[:33] + desc[34:38], (
            case,
            data.hex(),
            desc.hex(),
        )
        v = obj if j else 0
    if addr == triangle:
        assert a == state
        put(e, pack(">3f", 0, 2, 0))
        v = j != 2
    if addr == norm:
        assert a == b and not c and not e and get(a, 12) == pack(">3f", 0, 2, 0)
        put(a, pack(">3f", 0, 1, 0))
        v = 1
    if addr == dot:
        assert get(a, 12) == pack(">3f", 0, 1, 0) and get(b, 12) == pack(
            ">3f", 0, -1, 0
        )
        u.reg_write(UC_MIPS_REG_F0, bits(-0.5 if j == 3 else 0.1 if j == 4 else -0.75))
    if addr == alloc:
        assert (a, b, c, e) == (duration & 0xFFFFFFFF, 0xFFFFFFFF, 74, 0xFFFFFFFF), case
        assert get(sp + 16, 20) == pack(">5I", life != -1, 0, 24, 222, 0x8ABC0012)
        v = dest if j >= 6 else 0
    if addr == copy:
        assert (a, c) == (dest + 40, 24)
        put(a, get(b, c))
        v = a
    u.reg_write(UC_MIPS_REG_V0, v)
    u.reg_write(UC_MIPS_REG_PC, u.reg_read(UC_MIPS_REG_RA))


for a in (rng, spawn, triangle, norm, dot, alloc, copy):
    u.hook_add(UC_HOOK_CODE, hook, begin=a, end=a)
total = 0
# Enter at each JAL with the prepared argument registers and execute its delay slot.
for case in itertools.product(sites, range(13), range(8)):
    site, k, j = case
    life = [-32768, -1, 0, 32767][(k + j) % 4]
    duration = 300 if life == -1 else life
    variant = (j + k) & 1
    mode = (k >> 1) & 1
    repeat = j != 1 and site != 0x15146FB4
    base = [
        0x350,
        0x378,
        0x384,
        0x36C,
        0x38C,
        0x394,
        0x3A8,
        0x3B4,
        0x3B4,
        0x3BC,
        0x3C8,
        0x3CC,
        0x3D8,
    ][k]
    count = [7, 3, 2, 3, 2, 5, 3, 2, 2, 3, 1, 3, 4][k]
    style = get(0x800AB000 + base + 4 * (j % count) + 3, 1)[0]
    ints = ([j] if k != 10 else []) + [0x134, j, j >> 1]
    events = [rng] * len(ints) + [spawn]
    if j and repeat:
        events.append(triangle)
        if j != 2:
            events.extend([norm, dot])
        if j >= 5:
            events.append(alloc)
        if j >= 6:
            events.append(copy)
    flags = 0xF700 | (life != -1) | (0x20000 if k in (0, 1, 2, 3, 5) else 0)
    desc = pack(
        ">IhBBII8BII Bxhhxx",
        flags,
        duration,
        style,
        0,
        0,
        0,
        211,
        255,
        0,
        0,
        0,
        255,
        0,
        7,
        ((59 if variant else 34) << 16) + (2 if mode else 3),
        0,
        255,
        32,
        7,
    )
    stack = point + pack(
        ">ff7I", 2, 2, 52, j & 3, 3 * variant, 255 * variant, 0, 222, 0x8ABC0012
    )
    put(dest, bytes(72))
    put(
        S + 16,
        pack(">7I", P, life & 0xFFFFFFFF, mode, variant, repeat, 222, 0x8ABC0012),
    )
    u.reg_write(UC_MIPS_REG_SP, S)
    for i, v in enumerate([k, bits(2), 211, state]):
        u.reg_write(UC_MIPS_REG_A0 + i, v)
    delay = int.from_bytes(get(site + 4, 4), "big")
    if delay and delay & 65535 == 40:
        u.reg_write(UC_MIPS_REG_0 + ((delay >> 16) & 31), 0x8ABC0012)
    u.emu_start(site, site + 8, count=500)
    assert (
        not events
        and u.reg_read(UC_MIPS_REG_PC) == site + 8
        and u.reg_read(UC_MIPS_REG_SP) == S
    ), case
    data = get(dest + 40, 24)
    assert data[:2] + data[4:23] == (
        bytes(2) + pack(">f", 9) + point + bytes([211, variant, k])
        if repeat and j >= 6
        else bytes(21)
    ), case
    total += 1
assert total == 1664
print(total, "splash caller cases")
s = (GAME / "src/game_2062D0.c").read_text()
test = (
    """
#include <ultra64.h>
#include "structs.h"
u8 D_800AB330[]={0,1};
s32 func_150ADA20(void);
struct210 *func_1513C650(s32,u8,u8,s32,f32,f32,f32,f32,f32,u8,u8,s32,s32,s32,u8,s32);
struct260 *func_15149130(s16,s8,s8,s8,u8,u8,struct37*,u8,s32);
u8 style(void){return 123;}
u8 (*D_8008FD04[])(void)={style,style};
void *memcpy(void*d,const void*s,u32 n){u8*a=d;const u8*b=s;while(n--)*a++=*b++;return d;}
"""
    + s[
        s.index("typedef struct {\n    u32 flags;\n    s16 lifetime;") : s.index(
            "void func_151D9EB0(u8 *owner) {"
        )
    ]
    + """
int stage,i,bad,life,k,variant,mode,allocs;
u8 dest[68];
s32 func_150ADA20(void){int draws[]={0x15c,2,3};return draws[i++];}
struct210 *func_1513C650(s32 p,u8 a,u8 b,s32 c,f32 x,f32 y,f32 z,f32 w,f32 h,u8 r,u8 q,s32 d,s32 e,s32 f,u8 ch,s32 ctx){
 SplashDescriptor*t=(void*)p;
 if(i!=3||a||b||c!=123||x!=1||y!=2||z!=3||w!=2||h!=2||r!=92||q!=2||d!=variant*3||e!=variant*255||f||ch!=222||ctx!=-77)bad++;
 if(sizeof(*t)!=40||t->flags!=(0xf700U|(k<<17)|(life!=-1))||t->lifetime!=(life==-1?300:life)||t->style!=123||t->effect!=((variant?59:34)<<16)+(mode?2:3)||t->alpha!=211||t->size!=32||t->count!=7)bad++;
 return stage?(void*)dest:0;
}
s32 func_15144E80(s16 *a,struct17*b,struct17*c,struct17*d){if(stage<2||(s32)a!=123)bad++;d->unk4=2;return stage!=2;}
s32 func_15145128(struct17*a,struct17*b,f32*c,f32*d){if(stage<3||a!=b||c||d||a->unk4!=2)bad++;a->unk4=1;return 1;}
f32 func_15144A74(f32*a,f32*b){if(a[1]!=1||b[1]!=-1)bad++;return stage==3?-.5f:-1;}
struct260 *func_15149130(s16 a,s8 b,s8 c,s8 d,u8 e,u8 f,struct37*g,u8 ch,s32 ctx){
 if(a!=(life==-1?300:life)||b!=-1||c!=74||d!=-1||e!=(life!=-1)||f||(s32)g!=24||ch!=222||ctx!=-77)bad++;
 allocs++;return stage==4?0:(void*)dest;
}
int run(void){
 struct17 p={1,2,3};SplashEmitter*x=(void*)(dest+40);
 for(stage=0;stage<6;stage++)for(k=0;k<2;k++)for(mode=0;mode<2;mode++)for(variant=0;variant<2;variant++)for(life=-1;life<=1;life++){
  i=allocs=0;x->alpha=0;
  func_151D9B8C(k,2,211,123,&p,life,mode,variant,stage!=1,222,-77);
  if(bad||allocs!=(stage>=4)||x->alpha!=(stage==5?211:0))return 42;
  if(stage==5&&(x->timer||x->scale!=9||x->point.unk4!=2||x->variant!=variant||x->selector!=k))return 42;
 }
 return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void){
 __asm__ volatile("int $0x80" : : "a"(1),"b"(run()) : "memory");
}
"""
)
with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
    d = Path(tmp)
    for opt in ["-O0", "-O2", "-O3"]:
        for old, new in [
            ("", ""),
            ("DEFAULT_LIFETIME = 300", "DEFAULT_LIFETIME = 301"),
            ("< -0.5f", "<= -0.5f"),
            ("0x28", "0x24"),
            ("4.5f", "4.0f"),
        ]:
            if old:
                assert old in test
            sp.run(
                native_command(opt)
                + ["-fno-math-errno"]
                + ["-x", "c", "-", "-o", d / "native"],
                input=test.replace(old, new, 1) if old else test,
                text=True,
                check=True,
            )
            rc = sp.run([d / "native"]).returncode
            assert rc == (42 if old else 0)

print("144 native splash cases and four controls per profile")
