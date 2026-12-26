"""Exercise optional length outputs and the paired in-place normalization caller."""

import math
import random
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SRC = "src/game_16EE20.c"
ENTRY, STOP, SP = 0x15145128, 0x151FFFF0, 0x1FF000
BASE = 0x40000


def single(v):
    return struct.unpack(">f", struct.pack(">f", v))[0]


def vectors():
    rng = random.Random(ENTRY)
    return [
        (0.0, -0.0, 0.0),
        (-0.0, 0.0, -0.0),
        (3.0, 4.0, 0.0),
        (1.0, -2.0, 2.0),
        (-1.0, 0.0, -0.0),
        (0.0, 0.0, 1.0),
        (0.0, -2.0, 0.0),
        (2.0**-50, 2.0**-51, 0.0),
    ] + [tuple(rng.randint(-2048, 2048) / 16 for _ in range(3)) for _ in range(120)]


def model(v):
    x, y, z = v
    total = single(single(single(x * x) + single(y * y)) + single(z * z))
    if not total:
        return None
    length = single(math.sqrt(total))
    inverse = single(1 / length)
    return tuple(single(n * inverse) for n in v), length, inverse


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    assert code == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)

    def run(start, end):
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.emu_start(start, end, count=200)
        assert (
            cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        )

    cases = vectors()
    for i, v in enumerate(cases):
        result = model(v)
        for mode in range(8):
            buf = bytearray(b"\x55" * 48)
            struct.pack_into(">3f", buf, 0, *v)
            cpu.mem_write(BASE, bytes(buf))
            out = 0 if mode & 1 else 16
            for j, value in enumerate(
                (
                    BASE,
                    BASE + out,
                    BASE + 32 if mode & 2 else 0,
                    BASE + 36 if mode & 4 else 0,
                )
            ):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + j, value)
            run(ENTRY, STOP)
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == int(bool(result))
            if result:
                struct.pack_into(">3f", buf, out, *result[0])
                if mode & 2:
                    struct.pack_into(">f", buf, 32, result[1])
                if mode & 4:
                    struct.pack_into(">f", buf, 36, result[2])
            assert cpu.mem_read(BASE, len(buf)) == buf, (mode, v)
        pair = (v, cases[-1 - i])
        cpu.mem_write(BASE, struct.pack(">6f", *pair[0], *pair[1]))
        cpu.mem_write(SP + 48, bytes(8))
        cpu.reg_write(reg.UC_MIPS_REG_S0, BASE)
        cpu.reg_write(reg.UC_MIPS_REG_S1, BASE + 12)
        run(0x15146288, 0x151462B0)
        lengths = bytes(8)
        for j, vec in enumerate(pair):
            r = model(vec)
            assert cpu.mem_read(BASE + j * 12, 12) == struct.pack(
                ">3f", *(r[0] if r else vec)
            )
            if r:
                lengths = struct.pack(">ff", r[2], r[1])
        assert cpu.mem_read(SP + 48, 8) == lengths


def native():
    text = (GAME / SRC).read_text()
    start = text.index("s32 func_15145128(struct17 *input")
    body = text[start : text.index("\n}", start) + 2]
    rows = []
    for v in vectors():
        r = model(v)
        values = (*v, *(r[0] if r else v), *(r[1:] if r else (0.0, 0.0)))
        rows.append("{" + ",".join(float(x).hex() + "f" for x in values) + "}")
    program = (
        """#include <ultra64.h>
#include "structs.h"
#define sqrtf __builtin_sqrtf
"""
        + body
        + "\nstatic const f32 cases[][8]={"
        + ",".join(rows)
        + "};"
        + """
static int run(void){
    for(int i=0;i<128;i++)for(int mode=0;mode<8;mode++){
        const f32 *v=cases[i];
        struct17 input={v[0],v[1],v[2]},output={9,9,9};
        struct17 *dest=mode&1?&input:&output;
        f32 length=-1,inverse=-1;
        int ok=func_15145128(&input,dest,mode&2?&length:0,mode&4?&inverse:0);
        if(ok!=(v[6]!=0))return 1;
        if(length!=((mode&2)&&ok?v[6]:-1)||inverse!=((mode&4)&&ok?v[7]:-1))return 2;
        if(ok||(mode&1)){
            if(dest->unk0!=v[3]||dest->unk4!=v[4]||dest->unk8!=v[5])return 3;
        }else if(output.unk0!=9||output.unk4!=9||output.unk8!=9)return 4;
    }
    return 0;
}
"""
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(
                native_command(opt) + ["-fno-math-errno", "-x", "c", "-", "-o", exe],
                input=program,
                text=True,
                cwd=GAME.parent,
                check=True,
            )
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_15145128", 200, 0)]})
    guest()
    native()
    print("1024 guest cases, 128 paired caller cases and 1024 native cases per profile")
