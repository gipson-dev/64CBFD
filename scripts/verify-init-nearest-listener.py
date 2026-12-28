"""Verify nearest-listener selection, float heading ABI and the scaled volume."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_100114D0'
ENTRY, HELPER = 0x100114D0, 0x1000A420
MASK = 0xFFFFFFFF


def images(tmp):
    obj = 'build/src/init_EB00.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o '+obj+'.listener.compact ' in line]
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp/'raw.o', NAME)
    fitted, bindings = payload(GAME/obj, NAME)
    assert refs == bindings and len(refs) == 5 and len(raw) == len(fitted) == 340
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [int(r['offset'], 0) for r in rows] == [36, 40, 52, 60]
    patched = bytearray(raw)
    for row in rows:
        at = int(row['offset'], 0)
        assert struct.unpack_from('>I', raw, at)[0] == int(row['expected'], 0)
        struct.pack_into('>I', patched, at, int(row['replacement'], 0))
    assert patched == fitted
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    at = elf_slot_offset(elf, ENTRY, 340)
    codes = [struct.pack('>85I', *bound_blob(code, refs, symbols)) for code in (raw, fitted)]
    assert codes[1] == elf[at:at+340] == rom[0x114D0:0x11624]
    return codes


def cases():
    for offsets, scale, sample, optional in itertools.product(
            [(1,), (9, 1), (1, -1), (2, 3, 65536), (7, 0, 9, 1)],
            [0, 12000, 32767, -1], [0, 1, 32767, -3], range(4)):
        pos = (0x7FFFFFFF, 0x80000000, 12)
        table = [(i, -i, 6, pos[0]+delta, pos[1]-1, 14, 0xBF800000+i*0x800000)
                 for i, delta in enumerate(offsets)]
        def distance(row):
            return sum((x-y)**2 for x, y in zip(pos, row[3:])) & MASK
        picked = min(table, key=distance)
        relative = [(x-y) & MASK for x, y in zip(pos*2, picked[3:6]+picked[:3])]
        expected = relative[:3]+[picked[6]]+relative[3:]+[0x8123, 3000]
        yield table, pos, scale, sample, optional, expected


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_write(ENTRY, code)
    sp, end = 0x70000, 0x10001000

    def put(addr, x):
        cpu.mem_write(addr, struct.pack('>I', x & MASK))

    def get(addr):
        return struct.unpack('>I', cpu.mem_read(addr, 4))[0]

    def helper(m, pc, size, user):
        stack = m.reg_read(reg.UC_MIPS_REG_SP)
        args = [m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        args += [get(stack+i) for i in range(16, 48, 4)]
        assert stack == sp-120 and args[:10] == expected+[pan] and args[11] == dist
        assert stack+48 <= args[10] < stack+120 and args[10] % 4 == 0
        put(args[10], sample)
        if pan:
            put(pan, 64)
        if dist:
            put(dist, 203)
        calls.append(pc)
        m.reg_write(reg.UC_MIPS_REG_PC, m.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, helper, begin=HELPER, end=HELPER)
    for table, pos, scale, sample, optional, expected in cases():
        calls = []
        put(0x82FA0, len(table)-1)
        for i, x in enumerate(itertools.chain.from_iterable(table)):
            put(0x41F68+i*4, x)
        pan = 0x50000 if optional & 1 else 0
        dist = 0x50008 if optional & 2 else 0
        for i in range(3):
            put(0x50000+4*i, 99)
        for i, x in enumerate([0x8123, 3000, pan, 0x50004, dist]):
            put(sp+16+4*i, x)
        for i, x in enumerate((*pos, scale)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, x & MASK)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.emu_start(ENTRY, end, count=500)
        assert calls == [HELPER] and cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert get(0x50004) == ((sample*scale) & MASK) >> 15
        assert get(0x50000) == (64 if pan else 99) and get(0x50008) == (203 if dist else 99)

DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
static struct00 D_80041F68[4];
static s32 D_80082FA0;
static const u32 data[][45] = {
@cases
};
static const u32 *want;
static int calls, bad;
static s32 func_1000A420(s32 x,s32 y,s32 z,f32 heading,s32 a,s32 b,s32 c,
                         s32 nearFlags,s32 farRange,s32 *pan,s32 *volume,s32 *distance) {
    union {f32 f; u32 bits;} angle;
    angle.f = heading;
    u32 actual[] = {x,y,z,angle.bits,a,b,c,nearFlags,farRange};
    for (int i=0;i<9;i++) if(actual[i]!=want[i]) bad=1;
    if (!!pan != (want[9]&1) || !!distance != (want[9]>>1)) bad=1;
    if (pan) *pan=64;
    if (distance) *distance=203;
    *volume=want[10];
    calls++;
    return 203;
}
@body
static int run(void) {
    for (unsigned i=0;i<sizeof(data)/sizeof(*data);i++) {
        const u32 *p=data[i];
        D_80082FA0=p[0];
        for(int j=0;j<=D_80082FA0;j++) {
            const u32 *r=p+1+7*j;
            D_80041F68[j]=(struct00){r[0],r[1],r[2],r[3],r[4],r[5],r[6]};
        }
        s32 pan=99, volume=99, distance=99;
        want=p+33;
        calls=0;
        func_100114D0(p[29],p[30],p[31],p[32],0x8123,3000,
                     want[9]&1?&pan:0,&volume,want[9]&2?&distance:0);
        if (bad || calls!=1 || (u32)volume!=want[11]) return 1;
        if (pan!=(want[9]&1?64:99) || distance!=(want[9]&2?203:99)) return 2;
    }
    return 0;
}
"""


def native(tmp):
    rows = []
    for table, pos, scale, sample, optional, expected in cases():
        values = [len(table)-1, *itertools.chain.from_iterable(table)]
        values += [0]*(29-len(values))+list(pos)+[scale]+expected
        values += [optional, sample, ((sample*scale) & MASK) >> 15]
        rows.append('{'+','.join(hex(x & MASK)+'U' for x in values)+'},')
    text = (GAME/'src/init_EB00.c').read_text()
    i = text.index('void '+NAME+'(')
    body = text[i:text.index('\n}', i)+2]
    src, exe = tmp/'listener.c', tmp/'listener'
    for variant, status in [(body, 0), (body.replace('distance < nearest', 'distance <= nearest'), 1),
                            (body.replace('index <= limit', 'index < limit'), 1),
                            (body.replace('>> 15', '>> 16'), 1)]:
        src.write_text(DRIVER.replace('@cases', '\n'.join(rows)).replace('@body', variant)+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', '-fno-strict-aliasing', src, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status
    print(len(rows), 'cases per guest and native profile, three negative controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        for image in images(Path(folder)):
            guest(image)
        native(Path(folder))
