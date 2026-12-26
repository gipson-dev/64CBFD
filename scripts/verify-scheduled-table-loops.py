"""Check IDO loop scheduling, retail MIPS behavior and SDK32 boundaries."""

import re
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SLOTS = {
    "game/generated_F21D0": ("func_150C522C", 84, 5),
    "game_83300": ("func_15063168", 236, 11),
    "game/generated_142560": ("func_1511A494", 616, 13),
    "game/generated_1A89B0": ("func_1517CFC4", 176, 8),
    "game_439B0": ("func_15016588", 220, 6),
    "init_B1B0": ("func_1000B294", 96, 4),
}


def guest():
    check_compiler(
        {"build/src/" + path + ".c.o": [slot] for path, slot in SLOTS.items()}
    )
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    for section, base, offset in [
        (".game", 0x15000000, 0x2D4B0),
        (".init", 0x10001000, 0x1000),
    ]:
        code = sections[section][1]
        assert code == rom[offset : offset + len(code)]
        cpu.mem_map(base, 0x200000)
        cpu.mem_write(base, code)

    def put(p, x, n=4):
        cpu.mem_write(p & 0x1FFFFFFF, x.to_bytes(n, "big"))

    def get(p, n=4):
        return int.from_bytes(cpu.mem_read(p & 0x1FFFFFFF, n), "big")

    sp = 0x1FF000
    trace = []

    def hook(cpu, pc, size, ctx):
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        if pc == 0x100226F0:
            assert (a, b) == (0x800BE580, 8)
            put(a, 0, 8)
        elif pc == 0x1502B020:
            i = get(cpu.reg_read(reg.UC_MIPS_REG_SP) + 16)
            assert (b, c, d, i) == (3, 26, seed, len(trace))
            put(a, int(i % 8 == seed % 8))
            trace.append(i)
        elif pc == 0x15194FF4:
            trace.append((a, b, c))
        elif pc == 0x10006240:
            trace.append((a, b, c))
        elif pc == 0x1510D0EC:
            trace.append((a, c, d))
            put(b, 128)
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0x123400)
        elif pc == 0x1510D874:
            trace.append((a, b, c, d, get(cpu.reg_read(reg.UC_MIPS_REG_SP) + 16)))
        else:
            trace.append(a)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in [
        0x100226F0,
        0x1502B020,
        0x15194FF4,
        0x10006240,
        0x10004074,
        0x1516972C,
        0x1510D0EC,
        0x1510D874,
    ]:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def run(entry, *args):
        trace.clear()
        for i, v in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, v)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x180000)
        cpu.emu_start(entry, 0x180000, count=12000)
        assert (
            cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x180000
            and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        )

    for seed in range(48):
        expected = []
        for i in range(4):
            v = 0x10100 + i * 16 if seed & (1 << i) else 0
            put(0xD98D0 + 4 * i, v)
            if v:
                expected.append(v)
        run(0x150C522C)
        assert trace == expected and get(0xD98D0, 16) == 0

        put(0xBE580, 0xFFFFFFFFFFFFFFFFA0, 9)
        put(0xBEAAB, seed, 1)
        run(0x15016588)
        bit = 1 << (seed % 8)
        assert len(trace) == 67 and get(0xBE588, 1) == (160 | (bit & 7))
        assert all(get(0xBE580 + i, 1) == bit for i in range(8))

        put(0x3809C, seed)
        expected = []
        for i in range(15):
            p = 0x11000 + i * 16 if (seed + i) % 3 else 0
            dest = 0x12000 + i * 16 if (seed + i) % 2 else 0
            put(0xDDA98 + i * 16, p)
            put(0xDD478 + i * 104, dest)
            if p and dest:
                expected.extend([(p, dest, seed), p])
        run(0x1517CFC4)
        assert trace == expected and all(get(0xDDA98 + i * 16) == 0 for i in range(15))

        base = 0x800CC2D0
        count = seed % 12
        put(0x8FD8C, count, 1)
        mask = 0x55555555 if seed & 1 else 0xFFFFFFFF
        put(0xCC268, mask)
        owner = base + 812 * (seed % 7)
        expected = []
        for i in range(count):
            actor = base + 812 * i
            link = 0x20000 + i * 512 if (seed + i) % 3 else 0
            put(actor + 0x31C, link)
            if link:
                put(link + 0x1AC, int(i % 5 == 1), 1)
            if actor != owner and mask >> i & 1 and link and i % 5 != 1:
                expected.append((owner, actor, 1))
        run(0x15063168, owner)
        assert trace == expected

        expected = {}
        for i in range(3):
            p = 0x30000 + i * 512
            put(0x417B0 + i * 4, p if seed >> i & 1 else 0)
            put(p + 96, p + 256 if seed & 8 else 0)
            for j in range(2):
                q = p + j * 256
                ref = 0x10000 if (seed + i + j) % 3 else 0x11000
                put(q + 16, ref)
                expected[q + 16] = (
                    q
                    if ref == 0x10000 and seed >> i & 1 and (not j or seed & 8)
                    else ref
                )
        run(0x1000B294, 0x10000)
        assert all(get(p) == v for p, v in expected.items())

        # Select each of the 24 entries with both wrapping and bouncing playback.
        record = 0x50000
        put(0xBE9F0, 6 if seed & 1 else 2)
        for i in range(24):
            p = 0x89324 + 12 * i
            put(p, 0x52000)
            cpu.mem_write(p + 4, bytes([3, i, 255, 2, seed // 24]))
        for i in range(3):
            put(0x52000 + 4 * i, 100 + i)
        put(record + 84, seed % 24, 2)
        put(record + 128, 0x10001)
        put(record + 132, 0x10005)
        run(0x1511A494, record, record + 128, record + 132)
        assert get(record + 132) == (0xFFFF0004 if seed >= 24 else 0x10000)
        assert trace == [
            (102 if seed >= 24 else 100, 3 if seed & 1 else 62, 0),
            (record, 0x123400, 0x123460, 4, 5),
        ]
    print("48 guest cases per function")


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
#include "resource_slots.h"
@material
MaterialAnimationEntry1511A494 D_80089324[24];
extern u8 D_80089444[];
void *D_800D98D0[4];
extern void *D_800D98E0;
struct151 *D_800417B0[3];
extern u32 D_800417BC;
/* Model linker end labels as one-past pointers into the actual SDK32 arrays. */
#define D_800D98E0 D_800D98D0[4]
#define D_800417BC D_800417B0[3]
#define D_80089444 (D_80089324+24)
ResourceSlot D_800DDA90[15];
void *D_800DD478[15*26];
u32 D_8003809C=8;
u8 D_800BE580[9],D_800BEAAB;
s32 D_800CC268,D_800BE9F0;
s8 D_8008FD8C;
struct127 D_800CC2D0[12];
typedef struct { struct126 header; u8 blocked; } Attachment;
_Static_assert(__builtin_offsetof(Attachment,blocked)==0x1ac,"attachment flag");
static Attachment links[12];
static struct151 channels[6];
static s32 count,query,peer,freed,copied,loaded,queued,errors;
void func_1516972C(void *p){count++;}
void func_15194FF4(struct127 *a,struct127 *b,u8 mode){
    if(a==b || mode!=1) errors++;
    peer|=1<<(b-D_800CC2D0);
}
s32 func_10006240(void *a,void *b,u32 size){copied++; return 0;}
void func_10004074(void *a){freed++;}
void bzero(void *p,int n){while(n)((u8*)p)[--n]=0;}
u32 func_1502B020(u32 *size,u32 depth,...){
    *size=(query++%8==D_800BEAAB);
    return 0;
}
s32 func_1511A410(s8 *p,s32 *second){*second=1;return 3;}
u32 func_1510D0EC(s32 id,s32 *extent,s32 priority,s32 retain){
    *extent=128;
    loaded=id;
    return 0x123400;
}
void func_1510D874(s32 record,s32 address,s32 palette,s32 bank,s32 paletteBank){
    if(address!=0x123400 || palette!=0x123460 || bank!=4 || paletteBank!=5) errors++;
    queued++;
}
@bodies
static int run(void){
    s32 i,seed,owner,other,expected;
    s32 resources[]={100,101,102};
    u32 words[40]={0};
    u8 *record=(u8 *)words;
    for(seed=0;seed<48;seed++){
        count=query=peer=freed=copied=loaded=queued=expected=0;
        for(i=0;i<4;i++){
            D_800D98D0[i]=seed&(1<<i)?&owner:NULL;
            if(D_800D98D0[i])expected++;
        }
        func_150C522C();
        if(count!=expected)return 1;
        for(i=0;i<4;i++)if(D_800D98D0[i])return 1;

        D_800BEAAB=seed%8;
        D_800BE580[8]=160;
        func_15016588();
        if(query!=67 || D_800BE580[8]!=(160|((1<<(seed%8))&7)))return 2;
        for(i=0;i<8;i++)if(D_800BE580[i]!=(1<<(seed%8)))return 2;

        expected=0;
        for(i=0;i<15;i++){
            D_800DDA90[i].pending=(seed+i)%3?&owner:NULL;
            D_800DD478[i*26]=(seed+i)%2?&other:NULL;
            if(D_800DDA90[i].pending && D_800DD478[i*26])expected++;
        }
        func_1517CFC4();
        if(copied!=expected || freed!=expected)return 3;
        for(i=0;i<15;i++)if(D_800DDA90[i].pending)return 3;

        D_800CC268=seed&1?0x5555:0xffff;
        D_8008FD8C=seed%12;
        expected=0;
        for(i=0;i<12;i++){
            D_800CC2D0[i].unk31C=(i+seed)%3?&links[i].header:NULL;
            links[i].blocked=i%5==1;
            if(i<D_8008FD8C && i!=seed%7 && (i+seed)%3 && i%5!=1)
                expected|=D_800CC268&(1<<i);
        }
        func_15063168(&D_800CC2D0[seed%7]);
        if(peer!=expected)return 4;

        for(i=0;i<3;i++){
            D_800417B0[i]=seed&(1<<i)?&channels[i]:NULL;
            channels[i].unk10=&owner;
            channels[i].unk60=(struct00*)&channels[i+3];
            channels[i+3].unk10=seed&8?&owner:&other;
        }
        func_1000B294(&owner);
        for(i=0;i<3;i++){
            if(channels[i].unk10!=(D_800417B0[i]?(s32*)&channels[i]:&owner))return 5;
            if(channels[i+3].unk10!=(seed&8?(D_800417B0[i]?(s32*)&channels[i+3]:&owner):&other))return 5;
        }

        for(i=0;i<24;i++)
            D_80089324[i]=(MaterialAnimationEntry1511A494){resources,3,i,-1,2,seed/24,{0}};
        *(u16*)(record+84)=seed%24;
        s32 mat=0,anim=0x10005;
        func_1511A494(record,&mat,&anim);
        if(mat!=0x10003 || (u32)anim!=(seed>=24?0xffff0004:0x10000) ||
            loaded!=(seed>=24?102:100) || queued!=1 || errors)return 6;
    }
    return 0;
}
"""


def native():
    bodies = []
    for path, (name, _, _) in SLOTS.items():
        text = (GAME / "src" / (path + ".c")).read_text()
        bodies.append(
            re.search(r"^void " + name + r"\([^;]*?\) \{.*?^}", text, re.M | re.S)[0]
        )
        if name == "func_1511A494":
            end = text.index("} MaterialAnimationEntry1511A494;") + len(
                "} MaterialAnimationEntry1511A494;"
            )
            material = text[text.rindex("typedef struct {", 0, end) : end]
    program = (
        DRIVER.replace("@material", material).replace("@bodies", "\n".join(bodies))
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path = Path(folder) / "loops.c"
        exe = path.with_suffix("")
        for mutant in (False, True):
            path.write_text(
                program.replace("index != 67", "index != 66") if mutant else program
            )
            for opt in ("-O0", "-O2"):
                # Index zero initializes mask before any shift. Keep the GCC diagnostic visible.
                subprocess.run(
                    native_command(opt)
                    + [
                        "-Wno-error=maybe-uninitialized",
                        "-fno-strict-aliasing",
                        "-mstackrealign",
                        str(path),
                        "-o",
                        str(exe),
                    ],
                    cwd=GAME.parent,
                    check=True,
                )
                result = subprocess.run([exe], timeout=10)
                assert result.returncode == (2 if mutant else 0), (
                    opt,
                    result.returncode,
                )
    print("SDK32 loops and bitmap negative control passed at both profiles")


if __name__ == "__main__":
    native()
    guest()
