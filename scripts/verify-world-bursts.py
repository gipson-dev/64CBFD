"""Check the world emitter's seven linked calls and native random draw order."""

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

SRC = "src/game/generated_17CAF0.c"
ENTRY, INTEGER, FLOAT, SUBMIT = 0x1514FCE8, 0x150ADA20, 0x150ADA68, 0x151A2A14
SP = 0x1FF000
# JAL, descriptor offset, floating register and offset stored in its delay slot.
CALLS = [
    (0x150D7274, 28, 10, 100),
    (0x150E8348, 40, 4, 112),
    (0x150FCEDC, 88, 6, 108),
    (0x151BA6E8, 396, None, 496),
    (0x151BBCE8, 232, None, 352),
    (0x151C0218, 100, 10, 172),
    (0x151D5630, 28, 10, 100),
]


def bits(x):
    return struct.unpack(">I", struct.pack(">f", x))[0]


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    assert code == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    assert [
        0x15000000 + i * 4
        for i, (w,) in enumerate(struct.iter_unpack(">I", code))
        if w == jal
    ] == [x[0] for x in CALLS]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    samples = (0.125, -0.25, 0.75)

    def hook(cpu, pc, size, ctx):
        index = len(trace)
        trace.append(pc)
        if index == 0:
            assert pc == INTEGER
            cpu.reg_write(reg.UC_MIPS_REG_V0, seed)
        else:
            burst, step = divmod(index - 1, 7)
            assert pc == (INTEGER, INTEGER, FLOAT, FLOAT, FLOAT, INTEGER, SUBMIT)[step]
            yaw, pitch, count = (0xFFFFFFFF - seed, 0x80000000 + burst, seed + burst)
            if pc == INTEGER:
                cpu.reg_write(reg.UC_MIPS_REG_V0, {0: yaw, 1: pitch, 5: count}[step])
                if step == 5 and seed & 1:
                    struct.pack_into(">f", buf, 32, 16.0 + burst)
                    cpu.mem_write(ptr + 32, bytes(buf[32:36]))
            elif pc == FLOAT:
                cpu.reg_write(reg.UC_MIPS_REG_F0, bits(samples[step - 2]))
            else:
                args = [cpu.reg_read(reg.UC_MIPS_REG_A0 + j) for j in range(4)]
                args.extend(
                    struct.unpack(
                        ">16I", cpu.mem_read(cpu.reg_read(reg.UC_MIPS_REG_SP) + 16, 64)
                    )
                )
                expected = [
                    ptr + 16,
                    -31 + yaw % 18,
                    12 + pitch % 23,
                    bits(1 + samples[0] * (16 + burst if seed & 1 else 8)),
                    bits(-2 + samples[1] * 4),
                    bits(3 + samples[2] * 2),
                    7 + count % 9,
                    *map(bits, (4.0, 5.0, -6.0, 7.0)),
                    -1,
                    2,
                    -3,
                    4,
                    -5,
                    6,
                    seed - 128,
                    slot,
                    context,
                ]
                assert args == [x & 0xFFFFFFFF for x in expected], (
                    hex(call),
                    seed,
                    args,
                    expected,
                )
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (INTEGER, FLOAT, SUBMIT):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    total = 0
    for call, offset, freg, delay in CALLS:
        for seed in range(256):
            ptr = SP + offset
            slot = 255 - seed
            context = 0x81ABCDEF
            buf = bytearray(
                struct.pack(
                    ">4h2i9f2i4f6hb3x",
                    -31,
                    17,
                    12,
                    22,
                    0,
                    3,
                    1,
                    2,
                    3,
                    1,
                    8,
                    -2,
                    4,
                    3,
                    2,
                    7,
                    8,
                    4,
                    5,
                    -6,
                    7,
                    -1,
                    2,
                    -3,
                    4,
                    -5,
                    6,
                    seed - 128,
                )
            )
            cpu.mem_write(ptr, bytes(buf))
            cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
            cpu.reg_write(reg.UC_MIPS_REG_A0, ptr)
            cpu.reg_write(reg.UC_MIPS_REG_A1, slot | 0x12340000)
            cpu.reg_write(reg.UC_MIPS_REG_A2, context)
            if freg is None:
                cpu.mem_write(SP + delay - 1, struct.pack(">BI", slot, context))
                start = call - 8
            else:
                cpu.reg_write(
                    reg.UC_MIPS_REG_F0 + freg,
                    struct.unpack_from(">I", buf, delay - offset)[0],
                )
                start = call
            trace = []
            cpu.emu_start(start, call + 8, count=1000)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == call + 8
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
            )
            assert cpu.mem_read(ptr, len(buf)) == buf and len(trace) == 1 + 7 * (
                seed % 4
            )
            total += trace.count(SUBMIT)
    print("1792 linked call cases,", total, "submissions", flush=True)


def native():
    src = (GAME / SRC).read_text()
    start = src.rindex("typedef struct {", 0, src.index("} WorldEmitter17CAF0;"))
    body = src[start : src.index("\n}", src.index("void func_1514FCE8(")) + 2]
    program = (
        """#include <ultra64.h>
#include "structs.h"
s32 func_150ADA20(void);
f32 func_150ADA68(void);
"""
        + body
        + """
static WorldEmitter17CAF0 emitter;
static int step,seed,error;
s32 func_150ADA20(void){
    if(!step++){return seed;}
    switch((step-2)%7){
    case 0:return -1;
    case 1:return 37;
    case 5:emitter.lengthRange=16;return 23;
    default:error=1;return 0;
    }
}
f32 func_150ADA68(void){
    switch((step++-1)%7){
    case 2:return 0.125f;
    case 3:return -0.25f;
    case 4:return 0.75f;
    default:error=2;return 0;
    }
}
void func_151A2A14(void *p,s16 yaw,s16 pitch,f32 length,f32 base,f32 slope,s32 count,
    f32 spread,f32 a,f32 b,f32 c,s16 d,s16 e,s16 f,s16 g,s16 h,s16 i,s8 mode,u8 slot,s32 ctx){
    if((step++-1)%7!=6||p!=&emitter.position||yaw!=-31+(s32)(0xffffffffU%18)||pitch!=26||
       length!=3||base!=-3||slope!=4.5f||count!=12||spread!=4||a!=5||b!=-6||c!=7||
       d!=-1||e!=2||f!=-3||g!=4||h!=-5||i!=6||mode!=(s8)seed||slot!=(u8)(255-seed)||ctx!=seed)error=3;
    emitter.lengthRange=8;
}
static int run(void){
    for(seed=0;seed<8192;seed++){
        emitter=(WorldEmitter17CAF0){-31,17,12,22,0,7,{1,2,3},1,8,-2,4,3,2,7,8,4,5,-6,7,-1,2,-3,4,-5,6,(s8)seed};
        step=0;
        func_1514FCE8(&emitter,255-seed,seed);
        if(error||step!=1+7*(seed%8))return 42;
    }
    return 0;
}
"""
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"

        def run(opt, s):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=s,
                text=True,
                cwd=GAME.parent,
                check=True,
            )
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, program) == 0
        assert (
            run(
                "-O2",
                program.replace(
                    "length = func_150ADA68();\n        base = func_150ADA68();",
                    "base = func_150ADA68();\n        length = func_150ADA68();",
                ),
            )
            == 42
        )
    print("8192 native cases per profile, swapped draws rejected")


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_1514FCE8", 532, 8)]})
    guest()
    native()
