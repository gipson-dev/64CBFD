"""Check the two floating-point register pages before and after scheduling guards."""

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

NAME = "func_16000590"
BASE = 0x16000000
ENTRY = BASE + 0x590
SOURCE = "src/debugger/debugger.c"


def bind(code, refs):
    # This slot uses zero addends and address-named symbols only.
    words = list(struct.unpack(">79I", code))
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
    return struct.pack(">79I", *words)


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
    assert len(refs) == len(bindings) == 14
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == 18
    diffs = {
        i
        for i in range(0, 316, 4)
        if code[i : i + 4] != fitted[i : i + 4] or refs.get(i) != bindings.get(i)
    }
    assert diffs == {int(row["offset"], 16) for row in rows}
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
    assert linked == rom and bind(fitted, bindings) == rom[0x590:0x6CC]
    return linked, bind(code, refs)


def guest(image, body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_map(0x10000, 0x20000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(ENTRY, body)
    ctx = 0x12000
    cpu.mem_write(BASE + 0x389C, struct.pack(">I", ctx))
    labels = struct.unpack_from(">6I", image, 0x3B30)
    trace = []

    def hook(cpu, pc, size, user):
        argc = 2 if pc == BASE + 0x12B0 else 3
        trace.append(tuple(cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(argc)))
        for i in [2, 3, *range(4, 16), 24, 25]:
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xDEAD0000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in [BASE + 0x12B0, BASE + 0x1044]:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    for mode in (1, 2):
        cpu.mem_write(BASE + 0x3B28, bytes([mode]))
        for bits in range(64):
            trace.clear()
            status = 0xA5000821 | (bits << 12)
            buf = bytearray(0x230)
            struct.pack_into(">I", buf, 0x12C, status)
            for i in range(32):
                struct.pack_into(
                    ">II", buf, 0x130 + i * 8, 0xABC00000 + i, 0x81000000 + i
                )
            cpu.mem_write(ctx, bytes(buf))
            sp = 0x2FF00 + (bits % 2) * 8
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
            for i in range(8):
                cpu.reg_write(reg.UC_MIPS_REG_S0 + i, 0xABCD0000 + i)
            cpu.emu_start(BASE + 0x314, 0x20000, count=1500)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            )
            assert all(
                cpu.reg_read(reg.UC_MIPS_REG_S0 + i) == 0xABCD0000 + i for i in range(8)
            )
            assert cpu.mem_read(ctx, len(buf)) == buf
            want = [(3, BASE + 0x47A4), (10, 0, status)]
            for i, label in enumerate(labels):
                if bits >> i & 1:
                    want.append((44 + 32 * (len(want) - 2), label))
            for i in range(16):
                n = (mode - 1) * 16 + i
                y = 195 + 32 * i
                want.extend(
                    [(y, BASE + 0x47AC), (y + 2, 1, n), (y + 5, 2, 0x81000000 + n)]
                )
            assert trace == want, (mode, bits, trace[:4], trace[-3:])
    print("128 register page cases passed")


DRIVER = r"""
#include <ultra64.h>
static s8 D_16003B28;
static u8 D_160047A4[8], D_160047AC[4], labels[6];
static u8 *D_16003B30[6];
static u32 calls[56][3],count;
static void func_160012B0(s32 row,u8 *text){
    calls[count][0]=row;
    calls[count][1]=3;
    calls[count++][2]=(u32)text;
}
static void func_16001044(s32 row,s32 format,s32 value){
    calls[count][0]=row;
    calls[count][1]=format;
    calls[count++][2]=value;
}
@body
static int run(void){
    static s32 words[0x230/4];
    u32 mask,i,j,mode;
    for(i=0;i<6;i++)D_16003B30[i]=labels+i;
    for(i=0;i<32;i++){
        words[76+2*i]=0xabc00000+i;
        words[77+2*i]=0x81000000+i;
    }
    for(mode=1;mode<=2;mode++) for(mask=0;mask<64;mask++){
        u32 status=0xa5000821|(mask<<12);
        words[75]=status;
        D_16003B28=mode;
        count=0;
        func_16000590(words);
        if(calls[0][0]!=3||calls[0][2]!=(u32)D_160047A4||
           calls[1][0]!=10||calls[1][1]!=0||calls[1][2]!=status)return 1;
        j=2;
        for(i=0;i<6;i++)if(mask>>i&1){
            if(calls[j][0]!=44+32*(j-2)||calls[j][2]!=(u32)(labels+i))return 2;
            j++;
        }
        if(count!=j+48)return 3;
        for(i=0;i<16;i++,j+=3){
            u32 row=195+32*i,n=16*(mode-1)+i;
            if(calls[j][0]!=row||calls[j][2]!=(u32)D_160047AC)return 4;
            if(calls[j+1][0]!=row+2||calls[j+1][1]!=1||calls[j+1][2]!=n)return 5;
            if(calls[j+2][0]!=row+5||calls[j+2][1]!=2||calls[j+2][2]!=0x81000000+n)return 6;
        }
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    body = re.search(r"^void func_16000590\([^;]*?\) \{.*?^}", text, re.M | re.S)[0]
    path = tmp / "registers.c"
    exe = tmp / "registers"
    for wrong_half in (False, True):
        variant = body.replace("regSlot + 4", "regSlot") if wrong_half else body
        path.write_text(DRIVER.replace("@body", variant) + START)
        for opt in ("-O0", "-O2"):
            subprocess.run(
                native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                cwd=GAME.parent,
                check=True,
            )
            assert subprocess.run([exe], timeout=5).returncode == (
                6 if wrong_half else 0
            )
    print("SDK32 pages and wrong-half controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        image, raw = images(tmp)
        guest(image, raw)
        guest(image, image[0x590:0x6CC])
        native(tmp)
