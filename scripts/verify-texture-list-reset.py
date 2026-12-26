"""Verify the texture reset's five writes and the startup call that invokes it."""

import random
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import (
    UC_ARCH_MIPS,
    UC_HOOK_MEM_WRITE,
    UC_MODE_BIG_ENDIAN,
    UC_MODE_MIPS32,
    Uc,
)
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_1C2C60.c"
RESET = 0x1519582C
CALL = 0x1500E470 + 0xAC
BASE = 0x800E08E0


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    data = (GAME / "conker.us.bin").read_bytes()
    code = sections[".game"][1]
    assert code == data[0x2D4B0:0x2275E0]
    assert struct.unpack_from(">II", code, CALL - 0x15000000) == (
        0x0C000000 | ((RESET >> 2) & 0x3FFFFFF),
        0,
    )
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_map(0xE0000, 0x1000)
    writes = []

    def trace(cpu, access, addr, size, val, ctx):
        writes.append((addr & 0x1FFFFFFF, size, val & 0xFFFFFFFF))

    cpu.hook_add(UC_HOOK_MEM_WRITE, trace)
    rng = random.Random(RESET)
    base = BASE & 0x1FFFFFFF
    for entry in (CALL, RESET):
        for i in range(64):
            initial = rng.randbytes(36)
            cpu.mem_write(base - 8, initial)
            cpu.reg_write(
                reg.UC_MIPS_REG_RA, CALL + 8 if entry == RESET else 0x151FFFF0
            )
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x001FF000)
            writes.clear()
            cpu.emu_start(entry, CALL + 8, count=20)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALL + 8
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x001FF000
            assert writes == [(base + n, 4, 0) for n in (4, 0, 12, 8)] + [
                (base + 16, 4, 0xFFFFFFFE)
            ]
            assert (
                cpu.mem_read(base - 8, 36)
                == initial[:8] + struct.pack(">5i", 0, 0, 0, 0, -2) + initial[-8:]
            )


def native():
    src = (GAME / OWNER).read_text()
    start = src.index("void func_1519582C(void) {")
    body = src[start : src.index("\n}", start) + 2]
    program = (
        """#include <ultra64.h>
s32 D_800E08E0,D_800E08E4,D_800E08E8,D_800E08EC,D_800E08F0;
"""
        + body
        + """
static int run(void){
    void (*volatile reset)(void)=func_1519582C;
    for(s32 i=-32;i<32;i++){
        D_800E08E0=i;
        D_800E08E4=i-1;
        D_800E08E8=i+2;
        D_800E08EC=~i;
        D_800E08F0=i*37;
        reset();
        if(D_800E08E0 || D_800E08E4 || D_800E08E8 || D_800E08EC || D_800E08F0!=-2)return 1;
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
    check_compiler({"build/" + OWNER + ".o": [("func_1519582C", 60, 10)]})
    guest()
    native()
    print("64 direct guest, 64 startup calls, 64 native cases per profile")
