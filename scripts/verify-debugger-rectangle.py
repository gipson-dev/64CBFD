"""Exercise the inclusive debugger rectangle fill with the linked framebuffer locator."""

import runpy
import struct
import subprocess
import tempfile
from itertools import product
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS64, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, ENTRY, SP, STOP = 0x16000000, 0x16001390, 0x180000, 0x110000
TARGETS = {"build/src/debugger/debugger.c.o": [("func_16001390", 352, 7)]}


def guest(image):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS64)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_map(0, 0x200000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(0x2AAE8, struct.pack(">II", 0x60000, 0x70000))
    seen = []
    sentinel = b"\xa5" * 0x14000

    def locator(cpu, pc, size, data):
        seen.append(cpu.reg_read(reg.UC_MIPS_REG_A0))

    cpu.hook_add(UC_HOOK_CODE, locator, begin=BASE + 0x160C, end=BASE + 0x160C)

    cases = [
        (-1, 0, 1, 1),
        (0, -1, 1, 1),
        (2, 2, 1, 3),
        (2, 2, 3, 1),
        (0, 0, 0, 32767),
        (0, 0, 32767, 0),
    ]
    cases.extend(
        (x, y, x + w - 1, y + h - 1)
        for x, y, w, h in product([0, 3], [0, 2], range(1, 18), [1, 2, 5])
    )
    count = 0
    for stride, bank, color in product([292, 320, 640], [0, 1], [0, 0x4211, 0xFFFF]):
        cpu.mem_write(BASE + 0x3888, bytes([bank]))
        cpu.mem_write(BASE + 0x38A8, struct.pack(">I", stride))
        cpu.mem_write(BASE + 0x388C, struct.pack(">H", color))
        for x, y, x1, y1 in cases:
            seen.clear()
            cpu.mem_write(0x60000, sentinel)
            cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
            cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
            cpu.reg_write(reg.UC_MIPS_REG_S0, 0x12345678)
            for i, n in enumerate([x, y, x1, y1]):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + i, n & 0xFFFFFFFF)
            cpu.emu_start(ENTRY, STOP, count=2000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
            assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0x12345678
            valid = 0 <= x <= x1 and 0 <= y <= y1
            assert seen == ([0] if valid else [])
            expected = bytearray(sentinel)
            if valid and x1 - x < 32767 and y1 - y < 32767:
                for row in range(y, y1 + 1):
                    offset = bank * 65536 + 2 * ((row + 2) * stride + x + 8)
                    width = x1 - x + 1
                    expected[offset : offset + width * 2] = (
                        struct.pack(">H", color) * width
                    )
            assert cpu.mem_read(0x60000, len(expected)) == expected, (
                stride,
                bank,
                color,
                x,
                y,
                x1,
                y1,
            )
            count += 1
    print(count, "guest rectangles")


def native():
    s = (GAME / "src/debugger/debugger.c").read_text()
    first = s.index("void func_16001390(")
    body = s[first : s.index("\n}", first) + 2]
    source = (
        """
#include <ultra64.h>
static s16 frame[320*10];
static s32 calls;
s32 D_160038A8=320;
u16 D_1600388C=0xFEA5;
s32 func_1600160C(s32 n) {calls+=n+1;return (s32)frame;}
"""
        + body
        + """
static int run(void) {
    for(int x=-1;x<=3;x++) for(int y=-1;y<=2;y++)
    for(int right=0;right<18;right++) for(int bottom=0;bottom<7;bottom++) {
        int valid=x>=0 && y>=0 && right>=x && bottom>=y;
        calls=0;
        func_16001390(x,y,right,bottom);
        if(calls!=valid) return 1;
        for(int i=0;i<3200;i++) {
            int inside=valid && i%320>=x && i%320<=right && i/320>=y && i/320<=bottom;
            if((u16)frame[i]!=(inside?0xFEA5:0)) return 1;
            frame[i]=0;
        }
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
        exe = Path(tmp) / "run"

        def run(opt, text):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=text,
                text=True,
                check=True,
            )
            return subprocess.run([exe], timeout=20).returncode

        for opt in ["-O0", "-O2", "-O3"]:
            assert run(opt, source) == 0
        for old, new in [
            ("x1++;", ""),
            ("y1++;", ""),
            ("D_160038A8 - x1", "D_160038A8 - x1 + 1"),
        ]:
            assert body.count(old) == 1
            assert run("-O2", source.replace(old, new)) == 1
    print("2520 native cases per profile, three controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    image = sections[".debugger"][1]
    assert image == rom[0x255880:0x25A5D8]
    guest(image)
    native()
