"""Check the sound parameter dispatcher and every direct retail call window."""

import itertools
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

ENTRY, VALID, RATIO, POST = 0x1000F85C, 0x1000F3D0, 0x10019AB0, 0x10017714
SP = 0x180000


def guest(init, game):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    sites = {}
    for base, data in [(0x10001000, init), (0x15000000, game)]:
        cpu.mem_map(base, 0x200000)
        cpu.mem_write(base, data)
        for i in range(0, len(data), 4):
            if data[i : i + 4] == struct.pack(
                ">I", 0xC000000 | ((ENTRY >> 2) & 0x3FFFFFF)
            ):
                sites[base + i] = int.from_bytes(data[i + 4 : i + 8], "big")
    assert len(sites) == 19
    for slot in range(16):
        cpu.mem_write(0x425E8 + 12 * slot, struct.pack(">I", 0x140000 + 64 * slot))

    def hook(cpu, pc, *_):
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) & 0xFFFFFFFF for i in range(3)]
        events.append((pc, *args[: 3 if pc == POST else 1]))
        if pc == VALID:
            cpu.reg_write(reg.UC_MIPS_REG_V0, valid)
        if pc == RATIO:
            cpu.reg_write(reg.UC_MIPS_REG_F0, 0x3F400001)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in [VALID, RATIO, POST]:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    count = 0
    for site, handle, param, valid in itertools.product(
        [ENTRY, *sites],
        [0, 15, 16, 31, 0x8765, 0x12340027],
        [-32768, 4, 8, 16, 17, 8192],
        range(2),
    ):
        stop = site + 8 if site != ENTRY else 0x110000
        events = []
        wr = cpu.reg_write
        wr(reg.UC_MIPS_REG_RA, stop)
        wr(reg.UC_MIPS_REG_SP, SP)
        wr(reg.UC_MIPS_REG_A0, handle)
        wr(reg.UC_MIPS_REG_A1, param & 0xFFFFFFFF)
        value = 0xFFFFFB50
        wr(reg.UC_MIPS_REG_A2, value)
        # Preserve the actual JAL delay instruction, including packed values and stack loads.
        delay = sites.get(site, 0)
        if delay in (0x87A6003A, 0x8FA6001C):
            cpu.mem_write(
                SP + (delay & 65535),
                struct.pack(">h", -1200)
                if delay >> 26 == 33
                else struct.pack(">i", -1200),
            )
        elif delay == 0x24050011:
            param = 17
        elif delay and delay >> 26 == 0:
            rs, rt = (delay >> 21) & 31, (delay >> 16) & 31
            if rs:
                wr(reg.UC_MIPS_REG_0 + rs, value)
            else:
                value = 0
            if rt:
                wr(reg.UC_MIPS_REG_0 + rt, 0)
        else:
            assert delay in (0, 0xAFA80054, 0xAFA7002C)
        cpu.emu_start(site, stop, count=110)
        assert (
            cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        )
        handle &= 65535
        expected = []
        if handle >= 16:
            expected.append((VALID, handle))
            if valid:
                if param == 16:
                    expected.append((RATIO, value))
                    value = 0x3F400001
                if param == 17:
                    param = 16
                expected.append(
                    (POST, 0x140000 + 64 * (handle & 15), param & 0xFFFFFFFF, value)
                )
        assert events == expected, (hex(site), events, expected)
        count += 1
    print(count, "guest cases")


def native():
    src = (GAME / "src/init_EB00.c").read_text()
    start = src.index("void func_1000F85C(u16 handle")
    body = src[start : src.index("\n}", start) + 2]
    code = (
        """
#include <ultra64.h>
#include "structs.h"
struct120 D_800425E0[16];
static int valid,checks,ratios,posts,bad;
static u16 current;
static s16 key;
static s32 input;
s32 func_1000F3D0(u16 handle){checks++;if(handle!=current)bad=1;return valid;}
f32 alCents2Ratio(s32 cents){ratios++;if(cents!=input)bad=1;return 0.75f;}
void func_10017714(struct31 *voice,s16 parameter,s32 value){
    posts++;
    if(voice!=D_800425E0[current%16].unk8||parameter!=(key==17?16:key)||
        value!=(key==16?0x3f400000:input))bad=1;
}
"""
        + body
        + """
static int run(void){
    s16 keys[]={-32768,4,8,16,17,8192};
    s32 values[]={-1200,0,1200,0x3f800000};
    for(int i=0;i<16;i++)D_800425E0[i].unk8=(struct31 *)(0x140000+i*64);
    for(int h=0;h<64;h++)for(int j=0;j<6;j++)for(int k=0;k<4;k++)for(valid=0;valid<2;valid++){
        current=h;key=keys[j];input=values[k];checks=ratios=posts=0;
        func_1000F85C(current,key,input);
        if(bad||checks!=(h>=16)||posts!=(h>=16&&valid)||ratios!=(h>=16&&valid&&key==16))return 1;
    }
    return 0;
}
"""
        + START.replace(
            "void _start(void)",
            "__attribute__((force_align_arg_pointer)) void _start(void)",
        )
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        binary = Path(tmp) / "run"

        def run(opt, source):
            subprocess.run(
                native_command(opt)
                + ["-fstrict-aliasing", "-x", "c", "-", "-o", binary],
                input=source,
                text=True,
                check=True,
            )
            return subprocess.run([binary]).returncode

        for opt in ["-O0", "-O2", "-O3"]:
            assert run(opt, code) == 0
        for old, new in [
            ("handle < 0x10", "handle <= 0x10"),
            ("parameter = 0x10", "parameter = 0x12"),
            ("handle & 0xF", "handle & 7"),
            ("pitch.bits;", "pitch.bits + 1;"),
        ]:
            assert body.count(old) == 1 and run("-O2", code.replace(old, new)) == 1
    print("3072 native cases per profile and four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler({"build/src/init_EB00.c.o": [("func_1000F85C", 192, 5)]})
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    init, game = sections[".init"][1], sections[".game"][1]
    assert init == rom[0x1000 : 0x1000 + len(init)] and game == rom[0x2D4B0:0x2275E0]
    guest(init, game)
    native()
