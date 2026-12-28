"""Compare the packed audio state updater against the US ROM and native C."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1000C530
NAME = "func_1000C530"
SOURCE = "src/init_B1B0.c"
SERVICES = {0x85F8: 2, 0x8824: 3, 0x86FC: 3, 0x8744: 3, 0x886C: 3, 0x8790: 4}


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    pre = tmp / "audio.c"
    with pre.open("wb") as out:
        subprocess.run(["python3", "../tools/asm-processor/asm_processor.py",
                        "-O2", "-g3", SOURCE], cwd=GAME, stdout=out, check=True)
    raw = tmp / "audio.o"
    subprocess.run(cmd[:-2] + [raw, pre], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert refs == bindings and len(refs) == 23 and len(code) == len(fitted) == 696
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert len(rows) == 2 and {int(r["offset"], 0) for r in rows} == {56, 60}
    assert code[:56] + code[60:64] + code[56:60] + code[64:] == fitted
    retail = (GAME / "conker.us.bin").read_bytes()[0xC530:0xC7E8]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 696)
    assert elf[pos:pos+696] == retail == struct.pack(">174I", *bound_blob(fitted, refs))
    return retail, struct.pack(">174I", *bound_blob(code, refs))


def cases():
    for state, timer, request, ticks, fade, flag in itertools.product(
            range(4), (0, 1, 29, 30, 63), range(4), (0, 1, 2, 30, 64),
            (0, 1, 255), (0, 16)):
        packed = state | timer << 2 | 0x812300 | fade << 24
        yield packed, (timer * 19 + request) & 255, request, 0x2456, ticks, flag | 5


def execute(body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_write(ENTRY, body)
    calls = []

    def service(cpu, pc, size, data):
        num = pc & 0xFFFF
        calls.append(num)
        calls.extend(cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(SERVICES[num]))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for addr in SERVICES:
        pc = 0x10000000 + addr
        cpu.hook_add(UC_HOOK_CODE, service, begin=pc, end=pc)
    results = []
    for packed, channel, request, params, ticks, flags in cases():
        calls.clear()
        cpu.mem_write(0x41F04, struct.pack(">III", flags, request, params))
        cpu.mem_write(0xBE9E4, struct.pack(">I", ticks))
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0xF8000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0xF0000)
        cpu.reg_write(reg.UC_MIPS_REG_A0, packed)
        cpu.reg_write(reg.UC_MIPS_REG_A1, channel)
        cpu.emu_start(ENTRY, 0xF0000, count=300)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0xF0000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0xF8000
        after, pending = struct.unpack(">II", cpu.mem_read(0x41F04, 8))
        assert pending == 0 and after == flags & ~16
        results.append([cpu.reg_read(reg.UC_MIPS_REG_V0), after, pending, *calls])
    return results

DRIVER = """
#include <ultra64.h>
s32 D_80041F04, D_80041F08, D_80041F0C, D_800BE9E4;
static u32 trace[40], n;
#define LOG2(id,x,y) trace[n++]=(id); trace[n++]=(x); trace[n++]=(y)
void func_100085F8(u8 x,s32 y){LOG2(0x85F8,x,y);}
void func_10008824(u8 x,u8 y,u8 z){LOG2(0x8824,x,y); trace[n++]=z;}
void func_100086FC(u8 x,u8 y,u8 z){LOG2(0x86FC,x,y); trace[n++]=z;}
void func_10008744(u8 x,u8 y,u8 z){LOG2(0x8744,x,y); trace[n++]=z;}
void func_1000886C(u8 x,s32 y,u8 z){LOG2(0x886C,x,y); trace[n++]=z;}
void func_10008790(u8 x,s32 y,u8 z,s32 w){LOG2(0x8790,x,y); trace[n++]=z; trace[n++]=w;}
@body
static const u32 rows[] = {@rows};
int run(void) {
    const u32 *p = rows;
    while (p < rows + sizeof(rows)/sizeof(rows[0])) {
        u32 count, i;
        D_80041F08=p[2]; D_80041F0C=p[3]; D_800BE9E4=p[4]; D_80041F04=p[5];
        n=3;
        trace[0]=func_1000C530(p[0],p[1],0,0,0);
        trace[1]=D_80041F04; trace[2]=D_80041F08;
        count=p[6]; p+=7;
        if(count!=n) return 2;
        for(i=0;i<n;i++) if(trace[i]!=*p++) return 2;
    }
    return 0;
}
"""


def native(tmp, expected):
    text = (GAME / SOURCE).read_text()
    start = text.index("s32 func_1000C530(s32 packed")
    body = text[start:text.index("\n}", start)+2]
    rows = ",\n".join(",".join(str(x)+"u" for x in (*args, len(out), *out))
                        for args, out in zip(cases(), expected))
    driver = DRIVER.replace("@rows", rows) + START
    wrong = body.replace("D_80041F08 == 2", "D_80041F08 != 2")
    assert wrong != body
    path, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        for source, code in [(body, 0), (wrong, 2)]:
            path.write_text(driver.replace("@body", source))
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=20).returncode == code, (opt, code)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        retail, raw = images(tmp)
        expected = execute(retail)
        assert execute(raw) == expected
        print("MIPS cases", len(expected), flush=True)
        native(tmp, expected)
        print("Native profiles passed and old branch rejected")
