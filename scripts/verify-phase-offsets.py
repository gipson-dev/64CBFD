"""Verify phase order and amplitude reads across all six linked call sites."""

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

SRC = "src/game/generated_15D730.c"
OBJ, SP, COS = 0x40000, 0x1FF000, 0x151423D8
CALLS = (0x150AF708, 0x150DA64C, 0x150E8838, 0x151D4D28, 0x15131DCC, 0x15192338)


def f32(v):
    return struct.unpack(">f", struct.pack(">f", v))[0]


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    calls = []
    table = struct.unpack_from(">65f", data, 0x9A220 - 0x82B20)

    def sample(a):
        v = table[64 - (a & 63) if a & 64 else a & 63]
        return -v if 64 <= a < 192 else v

    def lookup(cpu, pc, size, ctx):
        i = len(calls)
        a = cpu.reg_read(reg.UC_MIPS_REG_A0)
        assert i < 2 and a == angles[i]
        assert cpu.mem_read(OBJ + phase, 2) == bytes(at_lookup)
        if mutate:
            cpu.mem_write(OBJ + amp + 4 * i, struct.pack(">f", scales[i]))
        calls.append(a)

    cpu.hook_add(UC_HOOK_CODE, lookup, begin=COS, end=COS)
    for call in CALLS:
        advance = call in CALLS[-2:]
        phase = 0xAC if call == CALLS[-1] else 0xA8
        amp = 0xB0 if advance else 0xAC
        for seed in range(256):
            for mutate in (False, True):
                ticks = (0, 1, 7, 0xFFFFFFFF, 0x80000000)[seed % 5]
                cpu.mem_write(0xBE9E4, struct.pack(">I", ticks))
                before = [seed, (seed * 13 + 1) & 255]
                rates = [255 - seed, (seed * 7 + 128) & 255]
                after = [(v + r * ticks) & 255 for v, r in zip(before, rates)]
                at_lookup = after if advance else before
                angles = [(v - 64) & 255 for v in at_lookup]
                scales = (-1.75, 3.25) if mutate else (2.5, -4.5)
                base = 1.25 if advance else 0.0
                buf = bytearray(b"\x55" * 192)
                if advance:
                    struct.pack_into(">f", buf, 0xAC if phase == 0xA8 else 0xA8, base)
                buf[phase : phase + 4] = bytes(before + rates)
                struct.pack_into(">ff", buf, amp, 2.5, -4.5)
                cpu.mem_write(OBJ, bytes(buf))
                cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
                cpu.reg_write(reg.UC_MIPS_REG_S0, OBJ)
                cpu.reg_write(reg.UC_MIPS_REG_A0, OBJ)
                cpu.reg_write(reg.UC_MIPS_REG_A2, 0x3FA00000)
                calls.clear()
                start = call - (24 if advance else 8 if call == CALLS[2] else 16)
                cpu.emu_start(start, call + 8, count=300)
                assert calls == angles and cpu.reg_read(reg.UC_MIPS_REG_PC) == call + 8
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
                buf[phase : phase + 2] = bytes(after)
                struct.pack_into(">ff", buf, amp, *scales)
                for i, off in enumerate((0x38, 0x3C) if advance else (0x4C, 0x54)):
                    v = f32(sample(angles[i]) * scales[i])
                    struct.pack_into(">f", buf, off, v + base if advance else v)
                assert cpu.mem_read(OBJ, len(buf)) == buf, (hex(call), seed, mutate)


def native():
    text = (GAME / SRC).read_text()
    start = text.index("/* IDO schedules the cosine")
    first = text.index("void func_15131828(")
    second = text.index("void func_15131C84(")
    body = (
        text[start : text.index("\n}", first) + 2]
        + "\n"
        + text[second : text.index("\n}", second) + 2]
    )
    program = (
        """#include <ultra64.h>
s32 D_800BE9E4;
static f32 amp[2];
static int calls;
static f32 func_151423D8(u8 a){
    amp[calls++]=a-100;
    return a*0.25f;
}
"""
        + body
        + """
static int run(void){
    f32 record[32],out[2];
    u8 phases[2],rates[2]={255,128};
    for(int seed=0;seed<256;seed++)for(int advance=0;advance<2;advance++)
    for(int alias=0;alias<2;alias++){
        phases[0]=seed;phases[1]=seed+63;
        D_800BE9E4=alias?seed-128:3;
        amp[0]=amp[1]=999;calls=0;
        f32 *first=alias?amp+1:out;
        if(advance)func_15131C84(phases,(s8*)rates,1.25f,amp,first,out+1);
        else func_15131828((u8*)record,amp,phases,rates);
        if(calls!=2)return 1;
        for(int i=0;i<2;i++){
            u8 p=seed+63*i;
            u8 next=p+rates[i]*(u32)D_800BE9E4;
            u8 a=(advance?next:p)-64;
            f32 v=a*0.25f*(a-100);
            if(phases[i]!=next)return 2;
            if(!advance && record[19+i*2]!=v)return 3;
            if(advance && (i||!alias) && out[i]!=v+1.25f)return 4;
            if(amp[i]!=a-100)return 5;
        }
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
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=program,
                text=True,
                cwd=GAME.parent,
                check=True,
            )
            subprocess.run([exe], check=True)
        # An early amplitude read must fail the mutation test.
        early = program.replace(
            "f32 sample = func_151423D8",
            "f32 saved = *amplitude; f32 sample = func_151423D8",
        ).replace("return sample * *amplitude;", "return sample * saved;")
        subprocess.run(
            native_command("-O0") + ["-x", "c", "-", "-o", exe],
            input=early,
            text=True,
            cwd=GAME.parent,
            check=True,
        )
        assert subprocess.run([exe]).returncode in (3, 4)


if __name__ == "__main__":
    check_compiler(
        {"build/" + SRC + ".o": [("func_15131828", 192, 4), ("func_15131C84", 200, 4)]}
    )
    guest()
    native()
    print("3072 guest cases and 1024 native cases per profile")
