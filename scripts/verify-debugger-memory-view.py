"""Verify Debugger stack colors, scrolling, address checks and row output."""

import csv
import re
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_1600078C"
BASE = 0x16000000
ENTRY = BASE + 0x78C
SOURCE = "src/debugger/debugger.c"


def bind(code, refs):
    # This slot uses zero addends and address-named symbols only.
    words = list(struct.unpack(">180I", code))
    for off, items in refs.items():
        ((kind, name),) = items
        target = int(name.split("_")[1], 16)
        assert BASE <= target < BASE + 0x4D58 or target in (0x8002D4B0, 0x8002D8B0)
        value = {
            "R_MIPS_HI16": (target + 0x8000) >> 16,
            "R_MIPS_LO16": target & 65535,
            "R_MIPS_26": (target >> 2) & 0x3FFFFFF,
        }[kind]
        assert words[off // 4] & (0x3FFFFFF if kind == "R_MIPS_26" else 65535) == 0
        words[off // 4] |= value
    return struct.pack(">180I", *words)


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = shlex.split(
        next(
            l
            for l in plan.splitlines()
            if "/cc -c " in l and " -o " + obj + ".compact " in l
        )
    )
    raw = tmp / "display.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(refs) == len(bindings) == 38 and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == 13
    diffs = {
        i
        for i in range(0, 720, 4)
        if code[i : i + 4] != fitted[i : i + 4] or refs.get(i) != bindings.get(i)
    }
    assert diffs == {int(row["offset"], 16) for row in rows}
    for row in rows:
        i = int(row["offset"], 16)
        for field, data, rel in [
            ("expected", code, refs),
            ("replacement", fitted, bindings),
        ]:
            assert int(row[field], 16) == struct.unpack_from(">I", data, i)[0]
            assert row[field + "_relocations"] == (
                "|".join(":".join(item) for item in rel.get(i, [])) or "-"
            )
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    linked = sections[".debugger"][1]
    rom = (GAME / "conker.us.bin").read_bytes()[0x255880 : 0x255880 + len(linked)]
    assert linked == rom and bind(fitted, bindings) == rom[0x78C:0xA5C]
    assert struct.unpack_from(">I", linked, 0x3B04)[0] == ENTRY
    return linked, bind(code, refs)


def guest(image, body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x10000)
    # Synthetic memory includes the final accepted start and its 21 following words.
    cpu.mem_map(0, 0x801000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(ENTRY, body)
    ctx = 0x12000
    cpu.mem_write(BASE + 0x389C, struct.pack(">I", ctx))
    trace = []
    color, text, number = 0x1338, 0x12B0, 0x1044

    def hook(cpu, pc, size, user):
        t = pc - BASE
        trace.append(
            (
                t,
                *(
                    cpu.reg_read(reg.UC_MIPS_REG_A0 + i)
                    for i in range(2 if t == text else 3)
                ),
            )
        )
        for i in [2, 3, *range(4, 16), 24, 25]:
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xDEAD0000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for t in (color, text, number):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=BASE + t, end=BASE + t)
    red = (color, 255, 0, 0)
    blue = (color, 128, 128, 255)
    white = (color, 255, 255, 255)

    def shade(p):
        if 0x8002D4B0 <= p < 0x8002D8B0:
            return blue
        if 0x8002D8B0 <= p < 0x800318B0:
            return (color, 255, 128, 128)
        return white

    count = 0
    for address in (
        0x7FFFFFFC,
        0x80000000,
        0x8002A960,
        0x8002D4AC,
        0x8002D4B0,
        0x8002D4B1,
        0x8002D8AC,
        0x8002D8B0,
        0x800318AC,
        0x800318B0,
        0x80800000,
        0x80800004,
    ):
        for offset in (0, 1, 17, 199, 200):
            trace.clear()
            cpu.mem_write(ctx + 0xF4, struct.pack(">I", address - 4 * offset))
            cpu.mem_write(BASE + 0x3B4C, struct.pack(">I", offset))
            want = [(color, 0, 255, 0), (text, 11, BASE + 0x47B0)]
            if address % 4 == 0 and 0x80000000 <= address <= 0x80800000:
                want.append(red if not offset else shade(address))
                for i in range(22):
                    p = address + 4 * i
                    row = 97 + 32 * i
                    high = [0x80, 0x15, 0x16, 0x10, 0, 0xFF][i % 6]
                    value = (high << 24) + i + offset
                    cpu.mem_write(p & 0x1FFFFFFF, struct.pack(">I", value))
                    ink = {
                        0x80: blue,
                        0x15: red,
                        0x16: (color, 128, 255, 128),
                        0x10: red,
                    }.get(high, white)
                    want.extend(
                        [
                            (number, row, 0, p),
                            (text, row + 8, BASE + 0x47BC),
                            ink,
                            (number, row + 12, 0, value),
                            (text, row + 22, BASE + 0x47C0),
                            white,
                            (number, row + 22, 1, value),
                            shade(p),
                        ]
                    )
            sp = 0x4FF00
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
            for i in range(8):
                cpu.reg_write(reg.UC_MIPS_REG_S0 + i, 0xABCD0000 + i)
            cpu.emu_start(ENTRY, 0x20000, count=5000)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            )
            assert all(
                cpu.reg_read(reg.UC_MIPS_REG_S0 + i) == 0xABCD0000 + i for i in range(8)
            )
            assert trace == want, (hex(address), offset, trace[:6], want[:6])
            count += 1
    print(count, "MIPS cases passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
static s32 ram[0x20000/4] __attribute__((section(".ram"),aligned(4096)));
#define D_8002D4B0 ram[0xd4b0/4]
#define D_8002D8B0 ram[0xd8b0/4]
static u32 context[64];
static u32 *D_1600389C=context;
static s32 D_16003B4C;
static u8 D_160047B0,D_160047BC,D_160047C0;
static int colors[80],nc,nt,nn,err;
static u32 start;
static void func_16001338(u8 r,u8 g,u8 b){colors[nc++]=(r<<16)|(g<<8)|b;}
static void func_160012B0(s32 pos,u8 *s){
    if(!nt){if(pos!=11 || s!=&D_160047B0)err=1;}
    else if(pos!=97+32*((nt-1)/2)+(nt%2?8:22)||s!=(nt%2?&D_160047BC:&D_160047C0))err=1;
    nt++;
}
static void func_16001044(s32 pos,s32 mode,s32 n){
    int i=nn/3,k=nn%3;
    if(pos!=97+32*i+(k==0?0:k==1?12:22)||mode!=(k==2))err=1;
    if((u32)n!=(k==0?start+4*i:0x80000000U+i))err=1;
    nn++;
}
@source
static int shade(u32 p){
    return p>=0x8002d4b0 && p<0x8002d8b0?0x8080ff:
           p>=0x8002d8b0 && p<0x800318b0?0xff8080:0xffffff;
}
static int run(void){
    u32 addresses[]={0x8002a960,0x8002d4ac,0x8002d4b0,0x8002d8ac,0x8002d8b0,0x800318ac,0x800318b0};
    if((u32)ram!=0x80020000)return 2;
    for(int j=0;j<7;j++)for(int offset=0;offset<=200;offset+=100){
        start=addresses[j];
        context[61]=start-4*offset;
        D_16003B4C=offset;
        for(int i=0;i<22;i++)ram[(start-0x80020000)/4+i]=0x80000000U+i;
        nc=nt=nn=err=0;
        func_1600078C();
        if(err||nc!=68||nt!=45||nn!=66||colors[0]!=0xff00)return 1;
        if(colors[1]!=(offset?shade(start):0xff0000))return 1;
        for(int i=0;i<22;i++){
            if(colors[2+i*3]!=0x8080ff||colors[3+i*3]!=0xffffff||colors[4+i*3]!=shade(start+4*i))return 1;
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    body = re.search(r"^void func_1600078C\(void\) \{.*?^}", source, re.M | re.S)[0]
    path = tmp / "viewer.c"
    exe = path.with_suffix("")
    wrong = body.replace(
        "(u32)&D_8002D4B0", "((u32)&D_8002D4B0 - (D_16003B4C ? 0x2B50 : 0))"
    )
    for n, variant in enumerate(
        [
            body,
            wrong,
            body.replace("i != 22", "i != 21"),
            body.replace("prefix == 0x80", "prefix == 0x81"),
        ]
    ):
        path.write_text(DRIVER.replace("@source", variant) + START)
        for opt in ("-O0", "-O2"):
            subprocess.run(
                native_command(opt)
                + [
                    "-mstackrealign",
                    "-Wl,--section-start=.ram=0x80020000",
                    str(path),
                    "-o",
                    str(exe),
                ],
                cwd=GAME.parent,
                check=True,
            )
            assert subprocess.run([exe], timeout=5).returncode == int(n != 0)
    print("21 SDK32 cases and three controls per profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as path:
        tmp = Path(path)
        image, raw = images(tmp)
        guest(image, raw)
        guest(image, image[0x78C:0xA5C])
        native(tmp)
