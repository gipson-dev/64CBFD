"""Check the two-slot cleanup, including changes made by the first release."""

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

SRC = "src/game/generated_124260.c"
ENTRY, RELEASE, FINISH = 0x150F739C, 0x1516972C, 0x1514EDF0
CALLERS = {ENTRY: None, 0x150F740C: 0x1514933C, 0x150F7438: 0x15149368}


def guest():
    check_compiler({"build/" + SRC + ".o": [("func_150F739C", 112, 2)]})
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    assert code == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    base = 0x15000000
    cpu.mem_map(base, 0x200000)
    cpu.mem_write(base, code)
    owner = 0x12000
    cpu.mem_map(0x10000, 0x20000)

    def hook(cpu, pc, size, user):
        a = cpu.reg_read(reg.UC_MIPS_REG_A0)
        b = cpu.reg_read(reg.UC_MIPS_REG_A1)
        calls.append((pc, a, b) if pc == FINISH else (pc, a))
        if pc == RELEASE:
            if a == 0x13000 and change:
                cpu.mem_write(owner + 0x34, struct.pack(">I", replacement))
            cpu.mem_write(owner + 0x28, struct.pack(">I", a + 16))
        for i in range(2, 16):
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xBAD00000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for target in (RELEASE, FINISH, 0x1514933C, 0x15149368):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)
    for entry, tail in CALLERS.items():
        for case in range(32):
            calls = []
            sp = 0x2FF00 + (case & 16) // 2
            first = 0x13000 if case & 1 else 0
            second = 0x14000 if case & 2 else 0
            change = case & 4
            replacement = 0x15000 if case & 8 else 0
            buf = bytearray([0xA5] * 64)
            struct.pack_into(">I4xII", buf, 0x28, 0x11000, first, second)
            cpu.mem_write(owner, bytes(buf))
            cpu.reg_write(reg.UC_MIPS_REG_A0, owner)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
            for i in range(8):
                cpu.reg_write(reg.UC_MIPS_REG_S0 + i, 0xCAFE0000 + i)
            cpu.emu_start(entry, 0x20000, count=200)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            )
            assert all(
                cpu.reg_read(reg.UC_MIPS_REG_S0 + i) == 0xCAFE0000 + i for i in range(8)
            )
            if first and change:
                second = replacement
                struct.pack_into(">I", buf, 0x34, second)
            final = (second or first) + 16 if second or first else 0x11000
            struct.pack_into(">I", buf, 0x28, final)
            expected = [(RELEASE, p) for p in (first, second) if p]
            expected.append((FINISH, owner, final))
            if tail:
                expected.append((tail, owner))
            assert calls == expected and cpu.mem_read(owner, 64) == buf, (
                case,
                entry,
                calls,
            )
    print("96 guest cases including both wrappers")


DRIVER = r"""
#include <ultra64.h>
typedef struct {u8 pad[40]; s32 handle, retained; void *slots[2];} Owner;
static Owner obj;
static u8 buffers[3];
static int change, replace, released, finished, tail, error;
static void func_1516972C(void *p){
    int id=(u8*)p-buffers+1;
    released=10*released+id;
    obj.handle=100+id;
    if(id==1 && change)obj.slots[1]=replace?buffers+2:NULL;
}
static void func_1514EDF0(u8 *owner,s32 handle){
    if(owner!=(u8*)&obj||finished||tail)error=1;
    finished=handle;
}
static void func_1514933C(u8 *owner){if(!finished||owner!=(u8*)&obj)error=1;tail=1;}
static void func_15149368(u8 *owner){if(!finished||owner!=(u8*)&obj)error=1;tail=2;}
@source
static int run(void){
    for(int mode=0;mode<3;mode++)for(int bits=0;bits<16;bits++){
        int first=bits&1,second=(bits&2)?2:0;
        obj.slots[0]=first?buffers:NULL;
        obj.slots[1]=second?buffers+1:NULL;
        obj.handle=100;
        obj.retained=0x123456;
        change=bits&4;
        replace=bits&8;
        released=finished=tail=0;
        if(mode==0)func_150F739C((u8*)&obj);
        if(mode==1)func_150F740C((u8*)&obj);
        if(mode==2)func_150F7438((u8*)&obj);
        if(first && change)second=replace?3:0;
        if(released!=(second?first*10+second:first))return 1;
        if(error||tail!=mode||finished!=100+(second?second:first)||obj.retained!=0x123456)return 2;
    }
    return 0;
}
"""


def native():
    text = (GAME / SRC).read_text()
    start = text.index("void func_150F739C(")
    body = text[start : text.index("\n}", text.index("void func_150F7438(", start)) + 2]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path = Path(tmp) / "pair.c"
        exe = path.with_suffix("")
        for shortened in (False, True):
            variant = body.replace("i < 2", "i < 1") if shortened else body
            path.write_text(DRIVER.replace("@source", variant) + START)
            for opt in ("-O0", "-O2"):
                subprocess.run(
                    native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                    cwd=GAME.parent,
                    check=True,
                )
                assert subprocess.run([exe], timeout=5).returncode == int(shortened)
    print("48 SDK32 cases per profile plus shortened loop controls")


if __name__ == "__main__":
    guest()
    native()
