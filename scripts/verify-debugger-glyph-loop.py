"""Check the raw and fitted 8x8 debugger glyph blitter against a pixel model."""

import csv
import re
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_160014F0"
BASE = 0x16000000
ENTRY = BASE + 0x14F0
SOURCE = "src/debugger/debugger.c"


def bind(code, refs):
    # This slot uses zero addends and address-named symbols only.
    words = list(struct.unpack(">71I", code))
    for off, items in refs.items():
        ((kind, name),) = items
        target = int(name.split("_")[1], 16)
        assert BASE <= target < BASE + 0x4D58
        value = {
            "R_MIPS_HI16": target >> 16,
            "R_MIPS_LO16": target & 65535,
            "R_MIPS_26": (target >> 2) & 0x3FFFFFF,
        }[kind]
        assert words[off // 4] & (0x3FFFFFF if kind == "R_MIPS_26" else 65535) == 0
        words[off // 4] |= value
    return struct.pack(">71I", *words)


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = shlex.split(
        next(
            l
            for l in plan.splitlines()
            if "/cc -c " in l and " -o " + obj + ".compact " in l
        )
    )
    raw = tmp / "display.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(refs) == len(bindings) == 6 and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == 2
    diffs = {
        i
        for i in range(0, 284, 4)
        if code[i : i + 4] != fitted[i : i + 4] or refs.get(i) != bindings.get(i)
    }
    assert diffs == {60, 64} == {int(row["offset"], 16) for row in rows}
    for row in rows:
        i = int(row["offset"], 16)
        for field, data, rel in [
            ("expected", code, refs),
            ("replacement", fitted, bindings),
        ]:
            assert int(row[field], 16) == struct.unpack_from(">I", data, i)[0]
            assert row[field + "_relocations"] == (
                "|".join(":".join(item) for item in rel.get(i, [])) or "-"
            )
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    linked = sections[".debugger"][1]
    rom = (GAME / "conker.us.bin").read_bytes()[0x255880 : 0x255880 + len(linked)]
    assert linked == rom and bind(fitted, bindings) == rom[0x14F0:0x160C]
    return linked, bind(code, refs)


def guest(image, body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(ENTRY, body)
    cpu.mem_map(0x10000, 0x20000)
    fb = 0x11010
    for pitch, color in [(292, 0xFFFF), (320, 0x12AB), (8, 0)]:
        cpu.mem_write(BASE + 0x38A8, struct.pack(">I", pitch))
        cpu.mem_write(BASE + 0x388C, struct.pack(">H", color))
        for char in range(128):
            expect = bytearray([0xA5]) * (16 + 16 * pitch + 16)
            cpu.mem_write(fb - 16, bytes(expect))
            offset = 0x3CE0 + max(char - 32, 0) * 8
            for y, mask in enumerate(image[offset : offset + 8]):
                for x in range(8):
                    struct.pack_into(
                        ">H",
                        expect,
                        16 + 2 * (pitch * y + x),
                        color if mask & (128 >> x) else 1,
                    )
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x2FE00)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
            cpu.reg_write(reg.UC_MIPS_REG_A0, fb)
            cpu.reg_write(reg.UC_MIPS_REG_A1, 0xABCD0000 | char)
            cpu.emu_start(ENTRY, 0x20000, count=1500)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == fb + 16
            assert cpu.mem_read(fb - 16, len(expect)) == expect, (pitch, char)
    print("384 MIPS cases passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
u16 D_1600388C;
s32 D_160038A8;
u8 D_16003CE0[96*8];
static s16 pixels[320*8+16];
@source
static int run(void){
    for(int j=0;j<768;j++) D_16003CE0[j]=j*37+17;
    D_1600388C=0xe83b;
    for(int w=292;w<=320;w+=28){
        D_160038A8=w;
        for(int c=0;c<128;c++){
            for(int j=0;j<320*8+16;j++)pixels[j]=3;
            if(func_160014F0((s32)(pixels+8),c)!=(s32)(pixels+16))return 2;
            for(int j=0;j<320*8+16;j++){
                int x=(j-8)%w, y=(j-8)/w;
                u16 expected=3;
                if(j>=8 && x<8 && y<8)
                    expected=(D_16003CE0[(c<32?0:c-32)*8+y]&(128>>x))?0xe83b:1;
                if((u16)pixels[j]!=expected)return 1;
            }
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    body = re.search(r"^s32 func_160014F0\([^;]*?\) \{.*?^}", source, re.M | re.S)[0]
    path = tmp / "glyph.c"
    exe = tmp / "glyph"
    for i, variant in enumerate(
        [
            body,
            body.replace("bits & 0x80", "bits & 0x40"),
            body.replace("row < 8", "row < 7"),
            body.replace("return framebuffer + 0x10", "return framebuffer + 8"),
        ]
    ):
        path.write_text(DRIVER.replace("@source", variant) + START)
        for opt in ("-O0", "-O2"):
            subprocess.run(
                native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                cwd=GAME.parent,
                check=True,
            )
            assert subprocess.run([exe], timeout=5).returncode == [0, 1, 1, 2][i]
    print("256 SDK32 cases and three controls per profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as path:
        tmp = Path(path)
        image, raw = images(tmp)
        guest(image, raw)
        guest(image, image[0x14F0:0x160C])
        native(tmp)
