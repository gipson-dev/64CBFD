"""Check all four player overlay slots and untouched surrounding state."""

import runpy
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SRC = "src/game/generated_1AC2F0.c"


def guest():
    check_compiler({"build/" + SRC + ".o": [("func_15181DC8", 80, 8)]})
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    assert code == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_map(0xDD000, 4096)
    for i in range(4):
        for seed in range(16):
            buf = bytearray((j + seed * 31) % 255 + 1 for j in range(4096))
            cpu.mem_write(0xDD000, bytes(buf))
            for base, size in [(0xDC8, 4), (0xDD8, 4), (0xDE8, 8), (0xE20, 1)]:
                buf[base + i * size : base + (i + 1) * size] = bytes(size)
            cpu.reg_write(reg.UC_MIPS_REG_A0, i)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
            cpu.emu_start(0x15181DC8, 0x20000, count=24)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
            assert cpu.mem_read(0xDD000, 4096) == buf
    print("64 guest cases passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
static f32 D_800DDDD8[4], D_800DDDC8[4], D_800DDDE8[4][2];
static u8 D_800DDE20[4];
@source
static int run(void){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            D_800DDDD8[j]=1;
            D_800DDDC8[j]=2;
            D_800DDDE8[j][0]=3;
            D_800DDDE8[j][1]=4;
            D_800DDE20[j]=5;
        }
        func_15181DC8(i);
        for(int j=0;j<4;j++){
            int keep=i!=j;
            if(D_800DDDD8[j]!=keep || D_800DDDC8[j]!=2*keep ||
               D_800DDDE8[j][0]!=3*keep || D_800DDDE8[j][1]!=4*keep ||
               D_800DDE20[j]!=5*keep)return 1;
        }
    }
    return 0;
}
"""


def native():
    text = (GAME / SRC).read_text()
    start = text.index("void func_15181DC8(")
    body = text[start : text.index("\n}", start) + 2]
    stores = [l for l in body.splitlines() if l.strip().startswith("D_")]
    assert len(stores) == 5
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path = Path(tmp) / "reset.c"
        exe = path.with_suffix("")
        for omitted in ["", *stores]:
            path.write_text(
                DRIVER.replace("@source", body.replace(omitted, "")) + START
            )
            for opt in ("-O0", "-O2"):
                subprocess.run(
                    native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                    cwd=GAME.parent,
                    check=True,
                )
                assert subprocess.run([exe], timeout=5).returncode == int(bool(omitted))
    print("4 SDK32 cases and 5 omission controls per profile")


if __name__ == "__main__":
    guest()
    native()
