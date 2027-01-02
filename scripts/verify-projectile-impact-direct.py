"""Verify the unguarded projectile impact routine against the US image and health cases."""
from pathlib import Path
import csv
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.mips_const import UC_MIPS_REG_A1, UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_F0

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = "src/game/generated_200930.c"
KEY = "func_151D4DAC"
ENTRY = 0x151D4DAC


def direct(tmp):
    root = ROOT / "conker"
    with (root / "retail_word_patches.us.csv").open() as ledger:
        assert not any(row["function"] == KEY for row in csv.DictReader(ledger))
    target = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=root, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.endswith(" -o " + target + ".compact " + UNIT)]
    obj = tmp / "raw.o"
    subprocess.run(args[:-2] + [obj, UNIT], cwd=root, check=True)
    raw, functions, refs = parse_object(obj)
    start = functions[KEY]["value"]
    assert functions[KEY]["size"] == 924
    bindings = {i-start: v for i, v in refs.items() if start <= i < start+924}
    assert len(bindings) == 10
    data = struct.pack(">231I", *bound_blob(raw[start:start+924], bindings))
    offset = ENTRY - 0x15000000 + 0x2D4B0
    for name in ("conker.us.bin", "build/conker.us.bin"):
        assert (root / name).read_bytes()[offset:offset+924] == data
    return data


def guest(data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0, 0x100000)
    cpu.mem_write(ENTRY, data)
    cpu.mem_write(0xAB218, struct.pack(">f", 1.0))
    target, stack, hit, end = 0x20000, 0x40000, 0x30000, 0x151FF000
    effects, death, flash, impact, angle, damage = (
        0x151C2050, 0x1507DE4C, 0x15138C80, 0x15137610, 0x150484A0, 0x1505D024)
    calls, reads = [], []

    def provider(uc, pc, size, _):
        calls.append(pc)
        if pc == angle:
            uc.reg_write(UC_MIPS_REG_F0, 0)
        if pc == damage:
            assert uc.reg_read(UC_MIPS_REG_A1) == expected_damage

    def read_health(uc, access, address, size, value, _):
        reads.append(address)

    for pc in (effects, death, flash, impact, angle, damage):
        cpu.mem_write(pc, bytes.fromhex("03e0000800000000"))
        cpu.hook_add(UC_HOOK_CODE, provider, begin=pc, end=pc)
    cpu.hook_add(UC_HOOK_MEM_READ, read_health, begin=target+0x1CA, end=target+0x1CA)
    count = 0
    for actor_id, health, mode in itertools.product((0, 9, 91), range(256), range(4)):
        calls.clear()
        reads.clear()
        cpu.mem_write(target+4, bytes([actor_id]))
        cpu.mem_write(target+0x1CA, bytes([health]))
        cpu.mem_write(hit+88, bytes([9 if mode == 1 else 10, 2 if mode == 2 else 3]))
        cpu.mem_write(stack+16, struct.pack(">5I", hit if mode else 0, 26, hit+64, 1, 2))
        for i, value in enumerate((target, 0, hit+8, hit+32)):
            cpu.reg_write(UC_MIPS_REG_A0+i, value)
        cpu.reg_write(UC_MIPS_REG_SP, stack)
        cpu.reg_write(UC_MIPS_REG_RA, end)
        lethal = mode == 3 and health < 3
        expected_damage = 0x180020 if lethal else 0xE001A
        expected = ([effects] if actor_id else []) + ([death, flash] if lethal else [])
        expected += [impact] + ([angle, damage] if health else [])
        cpu.emu_start(ENTRY, end, count=500)
        assert calls == expected and reads == [target+0x1CA], (calls, reads, expected)
        assert cpu.reg_read(UC_MIPS_REG_SP) == stack
        result = 0 if lethal else health - (mode == 3)
        assert cpu.mem_read(target+0x1CA, 1)[0] == result
        count += 1
    print("guest cases", count)


def native(tmp):
    source = (ROOT / "conker" / UNIT).read_text()
    start = source.index("void " + KEY + "(")
    body = source[start:source.index("\n}", start)+2]
    program = """
#include "game/projectile_impact.h"
static struct127 D_800CC2D0[2];
static f32 D_800AB218 = 1.0f;
static s32 trace, damageWord;
static void func_151C2050(struct127 *a, struct17 *b, struct17 *c, u32 d, f32 e) {trace = 10*trace+1;}
static void func_1507DE4C(struct127 *a) {trace = 10*trace+2;}
static void func_15138C80(u8 *a, u8 b, s32 c) {trace = 10*trace+3;}
static void func_15137610(u8 *a, f32 *b, f32 *c, f32 *d, u8 e, s32 f) {trace = 10*trace+4;}
static f32 func_150484A0(f32 a, f32 b) {trace = 10*trace+5; return 0.0f;}
static s32 func_1505D024(struct127 *a, s32 b, u16 c, s32 d) {
    trace = 10*trace+6;
    damageWord = b;
    return 0;
}
""" + body + """
static int run(void) {
    ProjectileContact hit = {0};
    struct127 *target = D_800CC2D0;
    int ids[] = {0, 9, 91};
    for (int i=0; i<3; i++) for (int h=0; h<256; h++) for (int m=0; m<4; m++) {
        int lethal = m == 3 && h < 3;
        int expected = i ? 1 : 0;
        target->id = ids[i];
        target->health = h;
        hit.priority = m == 1 ? 9 : 10;
        hit.kind = m == 2 ? 2 : 3;
        trace = damageWord = 0;
        func_151D4DAC(target, 0, &hit.point, &hit.normal, m ? &hit : 0, 26, &hit.point, 1, 2);
        if (lethal) expected = 100*expected + 23;
        expected = expected*10 + 4;
        if (h) expected = expected*100 + 56;
        if (trace != expected) return 1;
        if (damageWord != (h ? (lethal ? 0x180020 : 0xE001A) : 0)) return 2;
        if (target->health != (lethal ? 0 : h - (m == 3))) return 3;
    }
    return 0;
}
""" + START.replace("void _start(void)", "__attribute__((force_align_arg_pointer)) void _start(void)")
    path = tmp / "impact.c"
    path.write_text(program)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("impact" + opt)
        subprocess.run(native_command(opt) + [path, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "3072 native cases")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        native(tmp)
        guest(direct(tmp))
