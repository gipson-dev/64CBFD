"""Verify both teardown paths with null callbacks and real linked slot clears."""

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

SRC = "src/game/generated_1D4E00.c"
OBJ, SLOT, BASE, STOP = 0x40000, 0x50000, 0x60000, 0x151FFFF0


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
    leaves = (0x151D5E30, 0x15168B10, 0x15168A9C, 0x10004074)

    def hook(cpu, pc, size, ctx):
        a, b = (cpu.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1))
        calls.append(pc)
        if pc == leaves[0]:
            assert (a, b) == (OBJ + 108, OBJ)
        else:
            assert a == OBJ
        if pc == leaves[1]:
            assert b == 1
        if pc in leaves:
            cpu.reg_write(reg.UC_MIPS_REG_A0, 0)
            cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (
        *leaves,
        0x150F0260,
        0x150F0280,
        0x150F02A0,
        0x151A8560,
        0x15169804,
        0x15169824,
    ):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    entries = struct.unpack(">II", cpu.mem_read(0x8BDF4, 8))
    assert entries == (0x151A8584, 0x151A85D4)
    for i, pc in enumerate(entries):
        callback = 0x150F0260 + 32 * i
        assert struct.unpack(">III", cpu.mem_read(0x8F94C + 12 * i, 12)) == (
            0,
            callback,
            0,
        )
        for selector in range(3):
            for index in range(256):
                obj = bytearray(128)
                obj[92] = selector
                struct.pack_into(">I", obj, 96, SLOT)
                cpu.mem_write(OBJ, bytes(obj))
                cpu.mem_write(SLOT + 8, struct.pack(">IB", BASE, index))
                expected = bytearray(b"\x55" * 1344)
                cpu.mem_write(BASE, bytes(expected))
                calls.clear()
                for r, v in (
                    (reg.UC_MIPS_REG_A0, OBJ),
                    (reg.UC_MIPS_REG_RA, STOP),
                    (reg.UC_MIPS_REG_SP, 0x1FF000),
                    (reg.UC_MIPS_REG_S0, 77),
                ):
                    cpu.reg_write(r, v)
                cpu.emu_start(pc, STOP, count=200)
                assert (
                    cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
                    and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x1FF000
                )
                assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 77
                prefix = []
                if selector == 1:
                    struct.pack_into(">I", expected, 300 + 4 * index, 0)
                    prefix = [callback, 0x150F02A0]
                assert calls == prefix + [0x151A8560, leaves[0]] + (
                    [0x15169804, leaves[1]] if not i else [0x15169824, *leaves[2:]]
                )
                assert (
                    cpu.mem_read(BASE, len(expected)) == expected
                    and cpu.mem_read(OBJ, 128) == obj
                )


def native():
    text = (GAME / SRC).read_text()
    start = text.index("void func_151A8584(")
    body = text[start : text.index("\n}", text.index("void func_151A85D4(")) + 2]
    program = (
        """#include <ultra64.h>
#include "structs.h"
static struct102 object;
static int trace;
static void record(void *p,int id){trace=p==&object?trace*10+id:-100;}
static void first(u8 *p){record(p,1);}
static void second(u8 *p){record(p,2);}
void (*D_8008F94C[])(u8 *)={0,first,0};
void (*D_8008F958[])(u8 *)={0,second,0};
void func_151A8560(u8 *p){record(p,3);}
void func_15169804(struct102 *p){record(p,4);}
void func_15169824(struct102 *p){record(p,5);}
"""
        + body
        + """
static int run(void){
    u8 *p=(u8 *)&object;
    for(int i=0;i<3;i++){
        p[92]=i;
        trace=0;
        func_151A8584(p);
        if(trace!=(i==1?134:34))return 1;
        trace=0;
        func_151A85D4(p);
        if(trace!=(i==1?235:35))return 2;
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


if __name__ == "__main__":
    check_compiler(
        {"build/" + SRC + ".o": [("func_151A8584", 80, 4), ("func_151A85D4", 80, 4)]}
    )
    guest()
    native()
    print("1536 guest cases and six native dispatch cases per profile")
