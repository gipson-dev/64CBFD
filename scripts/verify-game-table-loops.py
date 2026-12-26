"""Compare Game table loops and team HUD commands with linked retail code."""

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
    "game/generated_49D30": ("func_150233E4", 92, 5),
    "game_3D9A0": ("func_15010600", 124, 18),
    "game/generated_C9EC0": ("func_1509CA98", 208, 2),
    "game/generated_215960": ("func_151E9D18", 1092, 43),
}


def guest():
    check_compiler(
        {"build/src/" + path + ".c.o": [slot] for path, slot in SLOTS.items()}
    )
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code = sections[".game"][1]
    assert code == rom[0x2D4B0:0x2275E0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)

    def put(p, x, n=4):
        cpu.mem_write(p & 0x1FFFFFFF, (x % (1 << (n * 8))).to_bytes(n, "big"))

    def get(p, n=4):
        return int.from_bytes(cpu.mem_read(p & 0x1FFFFFFF, n), "big")

    sp = 0x1FF000
    trace = []
    out = 0x100000

    def hook(cpu, pc, size, ctx):
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        stack = cpu.reg_read(reg.UC_MIPS_REG_SP)
        value = 0
        if pc == 0x1516D2E0:
            trace.append(a)
        elif pc == 0x1510D0EC:
            assert (a, b, c, d) == (0xD10 + resource, 0, 3, 0)
            value = 0x80000000 if fail else 0x123400
        elif pc == 0x151E86E4:
            assert (a, b, c, d) == (
                out + 80 + len(trace) * 16,
                (264, 792)[len(trace)],
                784,
                (328, 856)[len(trace)],
            )
            trace.append(get(stack + 28))
            value = a + 16
        elif pc == 0x1504332C:
            assert (a, b, c, d) == (192, 192, 192, 255)
        elif pc == 0x15042D94:
            assert (a, b, c, d) == (
                (79, 211)[len(trace) - 2],
                197,
                128,
                0x800ABAA0 + (len(trace) - 2) * 4,
            )
            trace.append(get(stack + 16))
        elif pc == 0x150859AC:
            value = (a + 1) * b
        cpu.reg_write(reg.UC_MIPS_REG_V0, value)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x1516D2E0, 0x1510D0EC, 0x151E86E4, 0x1504332C, 0x15042D94, 0x150859AC):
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
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    for mask in range(8):
        for i in range(3):
            put(0xC3CA0 + i * 56, -1 if mask >> i & 1 else 0, 2)
            put(0xC3CD4 + i * 56, 0x1000 + i)
        run(0x150233E4)
        assert trace == [0x1000 + i for i in range(3) if mask >> i & 1]
        for i in range(3):
            assert get(0xC3CA0 + i * 56, 2) == 0
            assert get(0xC3CD4 + i * 56) == (0 if mask >> i & 1 else 0x1000 + i)
    for fill in (1, 0x5A, 0xFF):
        cpu.mem_write(0xD991F, bytes([fill]) * 40)
        run(0x15010600)
        for i in range(-1, 39):
            cleared = i in (0, 1) or 8 <= i < 22 or 24 <= i < 38
            assert get(0xD9920 + i, 1) == (0 if cleared else fill)
    for i in range(204):
        put(0x87430 + 20 * i, 1)
        put(0x87434 + 20 * i, 0xE0000000 + i)
    for i in range(205):
        assert run(0x1509CA98, i + 1) == i
    put(0x87430, 0)
    assert run(0x1509CA98, 1) == 204
    rows = []
    for seed in range(160):
        count = seed % 5
        mode = seed // 5 % 4
        flags = (0, 0x100, 0x4000, 0x40)[mode]
        live = seed // 20 % 2
        fail = seed >= 120
        special = seed // 40 % 2
        resource = 2 if special else int(mode == 2)
        put(0x8FDD4, 0x40000)
        put(0x40042, special * 8, 1)
        put(0x8FDC0, flags, 2)
        put(0x8FD8C, count, 1)
        totals = [13, 17]
        for i, v in enumerate(totals):
            put(0xE0AA0 + 2 * i, v, 2)
        if live and not fail:
            totals = [6, 12] if mode >= 2 else [0, 0]
        for i, v in enumerate([5, -2, 9, 7]):
            team = (seed + i) & 1
            put(0x40046 + i * 2, v, 2)
            put(0xE0C00 + i, team, 1)
            put(0xCC2D0 + 812 * i + 0x128, team, 1)
            if i < count and live and not fail and mode < 2:
                totals[team] += max(v, 0) if mode == 0 else (i + 1) * 3
        cpu.mem_write(out, b"\xa5" * 120)
        result = run(0x151E9D18, out, 800, live)
        t = 512 if live and mode == 0 else 0
        assert result == out + (0 if fail else 112)
        assert trace == (
            [] if fail else [t, t + 512 * bool(resource), totals[1], totals[0]]
        ), (seed, trace, totals)
        assert [get(0xE0AA0 + i * 2, 2) for i in range(2)] == totals
        rows.append([*totals, *struct.unpack(">30I", cpu.mem_read(out, 120))])
    print("Guest checks passed", len(rows))
    return rows


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
@entry
GeneratedC9EC0Entry D_80087430[204];
u8 D_800D9921,D_800D9920,D_800D9928,D_800D9938,D_800D9929,D_800D9939;
u8 D_800D993A[12],D_800D992A[12];
struct163 D_800C3CA0[3];
#define D_800C3D48 D_800C3CA0[3]
u16 D_8008FDC0;
s8 D_8008FD8C, D_800E0C00[4];
s16 D_800E0AA0[2], storage[64];
s8 *D_8008FDD4=(s8 *)storage;
struct127 D_800CC2D0[4];
u8 resources[3],D_800ABAA0,D_800ABAA4;
#define D_D10 resources[0]
static const u32 expected[160][32]=@expected;
static int seed,errors,calls,texts,mask;
static u8 handles[3];
void func_1516D2E0(u8 *p){mask|=1<<(p-handles);}
u32 func_1510D0EC(s32 id,s32 *size,s32 priority,s32 flags){
    if((u8*)id!=resources+(seed/40%2?2:seed/5%4==2))errors++;
    return seed>=120?0x80000000:0x123400;
}
s32 func_150859AC(s16 player,s16 field){return (player+1)*field;}
Gfx *func_151E86E4(Gfx *p,s32 x,s32 y,s32 r,s32 b,s32 tile,s32 s,s32 t,s32 dx,s32 dy){
    if(x!=(calls?792:264)||y!=784||r!=x+64||b!=848)errors++;
    calls++;
    return p+2;
}
void func_1504332C(u8 r,u8 g,u8 b,u8 a){}
void func_15042D94(s32 x,s32 y,u8 flags,u8 *fmt,...){
    __builtin_va_list args;
    __builtin_va_start(args,fmt);
    if(texts>=2 || __builtin_va_arg(args,int)!=(int)expected[seed][1-texts])errors++;
    __builtin_va_end(args);
    texts++;
}
@functions
static int run(void){
    static Gfx out[15];
    const s16 scores[]={5,-2,9,7};
    int i;
    for(seed=0;seed<8;seed++){
        mask=0;
        for(i=0;i<3;i++){
            D_800C3CA0[i].unk0=(seed>>i)&1;
            D_800C3CA0[i].unk34=handles+i;
        }
        func_150233E4();
        if(mask!=seed)return 1;
        for(i=0;i<3;i++)
            if(D_800C3CA0[i].unk0||D_800C3CA0[i].unk34!=((seed>>i)&1?NULL:handles+i))return 2;
    }
    D_800D9921=D_800D9920=D_800D9928=D_800D9938=D_800D9929=D_800D9939=255;
    for(i=0;i<12;i++)D_800D993A[i]=D_800D992A[i]=255;
    func_15010600();
    if(D_800D9921||D_800D9920||D_800D9928||D_800D9938||D_800D9929||D_800D9939)return 3;
    for(i=0;i<12;i++)if(D_800D993A[i]||D_800D992A[i])return 4;
    for(i=0;i<204;i++){
        D_80087430[i].field0=1;
        D_80087430[i].field4=0xe0000000+i;
    }
    for(i=0;i<205;i++)if(func_1509CA98(i+1)!=i)return 5;
    D_80087430[0].field0=0;
    if(func_1509CA98(1)!=204)return 6;
    for(seed=0;seed<160;seed++){
        static const u16 flags[]={0,0x100,0x4000,0x40};
        calls=texts=0;
        D_8008FD8C=seed%5;
        D_8008FDC0=flags[seed/5%4];
        D_8008FDD4[0x42]=8*(seed/40%2);
        D_800E0AA0[0]=13;
        D_800E0AA0[1]=17;
        for(i=0;i<4;i++){
            storage[0x46/2+i]=scores[i];
            ((u8*)&D_800CC2D0[i])[0x128]=D_800E0C00[i]=(seed+i)&1;
        }
        for(i=0;i<15;i++)out[i].words.w0=out[i].words.w1=0xa5a5a5a5;
        if(func_151E9D18(out,800,seed/20%2)!=out+(seed>=120?0:14))return 7;
        if(errors||calls!=(seed>=120?0:2)||calls!=texts)return 8;
        if(D_800E0AA0[0]!=expected[seed][0]||D_800E0AA0[1]!=expected[seed][1])return 9;
        for(i=0;i<15;i++)
            if(out[i].words.w0!=expected[seed][2+i*2]||out[i].words.w1!=expected[seed][3+i*2])return 10;
    }
    return 0;
}
"""


def native(rows):
    bodies = []
    for path, (name, _, _) in SLOTS.items():
        text = (GAME / "src" / (path + ".c")).read_text()
        bodies.append(
            re.search(r"^\w+ [*]?" + name + r"\([^;]*?\) \{.*?^}", text, re.M | re.S)[0]
        )
        if name == "func_1509CA98":
            end = text.index("} GeneratedC9EC0Entry;") + len("} GeneratedC9EC0Entry;")
            entry = text[text.rindex("typedef struct {", 0, end) : end]
    values = "{" + ",\n".join("{" + ",".join(map(str, row)) + "}" for row in rows) + "}"
    program = (
        DRIVER.replace("@entry", entry)
        .replace("@expected", values)
        .replace("@functions", "\n".join(bodies))
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path = Path(folder) / "loops.c"
        exe = path.with_suffix("")
        for mutant in (False, True):
            path.write_text(
                program.replace("if (*team == 0)", "if (*team != 0)")
                if mutant
                else program
            )
            for opt in ("-O0", "-O2"):
                subprocess.run(
                    native_command(opt)
                    + [
                        "-Wno-unused-variable",
                        "-Wno-unused-but-set-variable",
                        "-Wno-sign-compare",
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
                assert result.returncode == (8 if mutant else 0), (
                    opt,
                    mutant,
                    result.returncode,
                )
    print("SDK32 and team reversal controls passed")


if __name__ == "__main__":
    native(guest())
