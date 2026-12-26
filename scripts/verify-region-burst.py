"""Verify region burst draw order and the linked randomized effect caller."""

import itertools
import runpy
import struct
import subprocess as sp
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn.mips_const import (
    UC_MIPS_REG_A0,
    UC_MIPS_REG_F0,
    UC_MIPS_REG_F12,
    UC_MIPS_REG_PC,
    UC_MIPS_REG_RA,
    UC_MIPS_REG_SP,
    UC_MIPS_REG_V0,
)
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command

SRC = "src/game/generated_1D2B10.c"


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    rom = (GAME / "conker.us.bin").read_bytes()
    assert code == rom[0x2D4B0:0x2275E0]
    pc = 0x151A5D58
    word = lambda n: struct.pack(">I", n & 0xFFFFFFFF)
    assert [
        i + 0x15000000 - 0x2D4B0
        for i in range(0x2D4B0, 0x2275E0, 4)
        if rom[i : i + 4] == word(0xC000000 | ((pc >> 2) & 0x3FFFFFF))
    ] == [0x150D668C]
    assert not any(rom[i : i + 4] == word(pc) for i in range(0, len(rom), 4))
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    u.mem_map(0, 0x200000)
    u.mem_map(0x15000000, 0x200000)
    u.mem_map(0x10000000, 0x30000)
    u.mem_write(0x10000000, rom[:0x2D4B0])
    u.mem_write(0x15000000, code)
    u.mem_write(0x82B20, rom[0x2275E0 : 0x2275E0 + 0x2E2A0])
    S = 0x801F0000
    P = 0x80110000
    obj = P + 0x800
    dest = P + 0xA00
    pack = struct.pack
    put = lambda a, b: u.mem_write(a & 0x1FFFFFFF, b)
    get = lambda a, n: bytes(u.mem_read(a & 0x1FFFFFFF, n))
    rng = 0x150ADA20
    submit = 0x1513C650

    def hook(u, addr, size, user):
        sp = u.reg_read(UC_MIPS_REG_SP)
        if addr == frng:
            u.reg_write(UC_MIPS_REG_F0, 0x3F000000)
        elif addr == rng:
            u.reg_write(UC_MIPS_REG_V0, draws[calls.count(rng)] & 0xFFFFFFFF)
        else:
            a, b, c, e = [u.reg_read(UC_MIPS_REG_A0 + i) for i in range(4)]
            assert (a, b, c, e) == (S - 44, 0, 0, obj)
            expected = pack(
                ">IHBBII",
                0x2B301 | (0x400 if alt else 0),
                (duration + 20) & 65535,
                56,
                0,
                0,
                0x140000 // (duration + 20),
            )
            expected += (
                bytes([intensity, 255, 255, 131, 30, 255, 0, 6])
                + word(0x440002 if variant else 0x440003)
                + b"ZZZZ\xffZ"
                + pack(">HH", 20, 12)
                + b"ZZ"
            )
            assert get(a, 40) == expected, (get(a, 40).hex(), expected.hex())
            assert get(sp + 16, 48) == get(P, 12) + pack(
                ">ff7I",
                scale,
                scale,
                draws[-3] & 255,
                ((draws[-1] & 1) << 1) + (draws[-2] & 1),
                3 if alt else 0,
                255 if alt else 0,
                0,
                selector,
                ctx,
            )
            u.reg_write(UC_MIPS_REG_V0, dest if success else 0)
        calls.append(addr)
        u.reg_write(UC_MIPS_REG_PC, u.reg_read(UC_MIPS_REG_RA))

    frng = 0x150ADA68
    for a in (rng, submit, frng):
        u.hook_add(UC_HOOK_CODE, hook, begin=a, end=a)
    n = 0
    for duration, alt, variant, bits, success, scale in itertools.product(
        [-32768, -1, 0, 1, 50, 80, 32747, 32748, 32767],
        [0, 1, 255],
        [0, 1, 255],
        range(4),
        range(2),
        [-1.25, 222.75],
    ):
        intensity = (duration + bits) & 255
        selector = 255 - intensity
        ctx = 0x89123456
        draws = [-257 + bits, 0x10000 + (bits & 1), -4 + (bits >> 1)]
        calls = []
        put(P, pack(">fff", 7.0, -3.5, 11.25))
        put(S - 256, b"Z" * 256)
        put(S + 16, b"".join(word(i) for i in (duration, alt, variant, selector, ctx)))
        u.reg_write(UC_MIPS_REG_F12, int.from_bytes(pack(">f", scale), "big"))
        for j, x in enumerate([0, intensity, obj, P]):
            u.reg_write(UC_MIPS_REG_A0 + j, x)
        u.reg_write(UC_MIPS_REG_SP, S)
        u.reg_write(UC_MIPS_REG_RA, 0x15000000)
        u.emu_start(pc, 0x15000000, count=2500)
        assert (
            u.reg_read(UC_MIPS_REG_PC) == 0x15000000 and u.reg_read(UC_MIPS_REG_SP) == S
        )
        assert calls == ([rng, rng, rng, submit] if duration > 0 else [])
        assert u.reg_read(UC_MIPS_REG_V0) == (dest if duration > 0 and success else 0)
        n += 1
    print("guest", n)

    # The caller uses a 64-byte frame and two integer draws before entering the constructor.
    for seed in range(256):
        duration = seed % 31 + 50
        intensity = seed % 71 + 130
        alt, variant, scale, selector, ctx = 0, 1, 200.0, 255 - seed, 0x89123456
        success = seed & 1
        draws = [seed, seed, seed + 9, seed & 1, (seed >> 1) & 1]
        calls = []
        put(S - 256, b"Z" * 256)
        for j, x in enumerate((obj, P, selector, ctx)):
            u.reg_write(UC_MIPS_REG_A0 + j, x)
        u.reg_write(UC_MIPS_REG_SP, S + 64)
        u.reg_write(UC_MIPS_REG_RA, 0x15000000)
        u.emu_start(0x150D65F0, 0x15000000, count=500)
        assert (
            u.reg_read(UC_MIPS_REG_PC) == 0x15000000
            and u.reg_read(UC_MIPS_REG_SP) == S + 64
        )
        assert calls == [frng] + [rng] * 5 + [submit]
    print("256 linked caller cases")


def native():
    s = (GAME / SRC).read_text()
    test = (
        '#include <ultra64.h>\n#include "structs.h"\ns32 func_150ADA20(void);\n'
        + s[
            s.index("struct210 *func_1513C650(") : s.index(
                "\n}", s.index("void *func_151A5D58(")
            )
            + 2
        ]
        + """
    static int n,bad,k,mode;
    static struct210 output;
    static f32 coords[3]={2,4,8};
    s32 func_150ADA20(void){
     switch(n++){case 0:return k-133;case 1:return k;case 2:return k>>1;}
     bad=1;return 0;
    }
    struct210 *func_1513C650(s32 a,u8 b,u8 c,s32 e,f32 x,f32 y,f32 z,f32 w,f32 h,u8 r,u8 v,s32 count,s32 value,s32 extra,u8 slot,s32 ctx){
     RegionBurst1D2B10 *p=(void*)a;
     if(n++!=3||b||c||e!=(s32)&output||x!=2||y!=4||z!=8||w!=k||h!=k||r!=(u8)(k-133)||v!=(k&3)||count!=(mode&1?3:0)||value!=(mode&1?255:0)||extra||slot!=(u8)(k>>8)||ctx!=k)bad=1;
     if(p->flags!=(mode&1?0x2b701u:0x2b301u)||p->category!=56||p->lifetime!=(s16)(k+20)||p->step!=0x140000/(k+20)||p->resource!=(mode&2?0x440002:0x440003)||p->color[0]!=(u8)k||p->field22!=20||p->field24!=12)bad=1;
     return k&4?&output:0;
    }
    static int run(void){
     for(mode=0;mode<4;mode++)for(k=0;k<65536;k++){
      n=0;
      if(func_151A5D58(k,k,&output,coords,k,mode&1,mode&2,k>>8,k)!=((s16)k>0&&(k&4)?&output:0))return 42;
      if(bad||n!=((s16)k>0?4:0))return 42;
     }
     return 0;
    }
    __attribute__((force_align_arg_pointer)) void _start(void){
     __asm__ volatile("int $0x80" : : "a"(1),"b"(run()) : "memory");
    }
    """
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as temp:
        d = Path(temp)
        for opt in ["-O0", "-O2", "-O3"]:
            for old, new in [
                ("", ""),
                ("duration <= 0", "duration < 0"),
                ("third & 1", "third & 2"),
                (
                    "(second & 1) + ((third & 1) << 1)",
                    "(third & 1) + ((second & 1) << 1)",
                ),
                ("0x140000 /", "0x130000 /"),
                ("alternate ? 3", "alternate ? 2"),
            ]:
                if old:
                    assert old in test
                sp.run(
                    native_command(opt) + ["-x", "c", "-", "-o", d / "native"],
                    input=test.replace(old, new, 1) if old else test,
                    text=True,
                    check=True,
                )
                rc = sp.run([d / "native"]).returncode
                print(opt, old, rc)
                assert rc == (42 if old else 0)


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_151A5D58", 536, 4)]})
    guest()
    native()
