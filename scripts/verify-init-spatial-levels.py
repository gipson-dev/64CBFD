"""Check the Init spatial level callback and its channel table dispatch."""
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

NAME = 'func_1000BCBC'
UNIT = 'src/init_B1B0.c'
ENTRY, FIRST, END = 0x1000BCBC, 0x1000D634, 0x1000D678
SETUP, UPDATE, FLAG, READ = 0x10008790, 0x1000886C, 0x150A29C8, 0x10008A4C


def check_image(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cc = next(shlex.split(line) for line in plan.splitlines()
              if '/cc -c ' in line and obj + '.compact ' in line)
    source = tmp / 'volume.c'
    source.write_bytes(subprocess.check_output(
        ['python3', '-B', '../tools/asm-processor/asm_processor.py', '-O2', '-g3', UNIT], cwd=GAME))
    subprocess.run(cc[:-2] + [tmp / 'raw.o', source], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    assert len(code) == 676 and len(refs) == 20
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols['D_8002B07C'] + 33 * 16 == 0x8002B28C
    for addr, offset, size in [(0x8002C220, 0x2C220, 24), (ENTRY, 0xBCBC, 676), (FIRST, 0xD634, END-FIRST),
                               (0x8002B28C, 0x2B28C, 4)]:
        at = elf_slot_offset(elf, addr, size)
        assert elf[at:at+size] == rom[offset:offset+size]
    assert struct.pack('>169I', *bound_blob(code, refs, symbols)) == rom[0xBCBC:0xBF60]
    assert struct.unpack_from('>I', rom, 0x2B28C)[0] == ENTRY
    return rom


def guest(rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_write(ENTRY, rom[0xBCBC:0xBF60])
    cpu.mem_write(FIRST, rom[0xD634:0xD678])
    cpu.mem_write(0x2B28C, rom[0x2B28C:0x2B290])
    sp, record, slot = 0x70000, 0x40000, 0x417B0

    def store(addr, value):
        cpu.mem_write(addr, struct.pack('>I', value & 0xFFFFFFFF))

    def load(addr):
        return struct.unpack('>I', cpu.mem_read(addr, 4))[0]

    cpu.mem_map(FLAG & ~4095, 4096)
    cpu.mem_write(0x2C220, rom[0x2C220:0x2C238])
    store(slot, record)
    store(record+4, 33)
    cpu.mem_write(sp+51, b'\x07')

    def hook(machine, pc, size, user):
        args = tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        stack = machine.reg_read(reg.UC_MIPS_REG_SP)
        if pc == ENTRY:
            assert stack == sp and args == (old, 7, load(sp+68), load(sp+72))
            assert load(sp+16) == load(sp+76)
            calls.append(ENTRY)
            return
        assert stack == sp-32
        calls.append((pc, *args[:{SETUP: 4, UPDATE: 3, FLAG: 2, READ: 2}[pc]]))
        machine.reg_write(reg.UC_MIPS_REG_V0, flag if pc == FLAG else current)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (ENTRY, SETUP, UPDATE, FLAG, READ):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    cpu.hook_add(UC_HOOK_CODE, lambda m, *args: m.emu_stop(), begin=END, end=END)
    # Exact radii include a 3-4-5 triangle, the outer edge and both axes.
    radii = [(0, 0, 255), (1800, -2400, 129), (0, 6000, 4), (-6001, 0, 4)]
    heights = [(1291, 32), (1290, 32), (990, 143), (690, 255), (0, 255)]
    rows = []
    for (dx, dz, near), (y, below), mode, flag, current in itertools.product(
            radii, heights, (18, 19), (0, 1), (0, 32, 143, 255)):
        far = 0 if flag else below
        store(0xBE9F0, mode)
        cpu.mem_write(sp+68, struct.pack('>fff', 24+dx, y, 3015+dz))
        for old in (0, 1, near, near+256):
            calls = []
            expected = [ENTRY]
            if old == 0:
                expected.extend([(SETUP, 7, 3, 16, 0), (UPDATE, 7, 4, 0)])
            elif mode == 19:
                if old != near:
                    expected.append((UPDATE, 7, 3, near))
                expected.extend([(FLAG, 0, 0x4041), (READ, 7, 2)])
                if current != far:
                    expected.append((UPDATE, 7, 4, far))
            store(record+52, old)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_S0, record)
            cpu.reg_write(reg.UC_MIPS_REG_S1, slot)
            cpu.emu_start(FIRST, END+4, count=256)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert calls == expected and load(record+52) == (old or 1), (calls, expected)
            events = [pc for pc, *_ in expected[1:]]
            writes = [a[-1] for a in expected[1:] if a[0] == UPDATE]
            rows.append((old, dx+24, y, dz+3015, mode, flag, current, len(events),
                         *(events+[0]*4)[:4], *(writes+[0]*2)[:2]))
    print(len(rows), 'dispatch cases passed')
    return rows


DRIVER = r"""
#include <ultra64.h>
static f32 D_8002C220=3015, D_8002C224=36000000, D_8002C228=6000;
static f32 D_8002C22C=251.0f/6000, D_8002C230=1290, D_8002C234=223.0f/600;
static int cases[][14]={@rows}, *row, pos, writes, bad, D_800BE9F0;
static void event(int id) {
    if (pos>=row[7] || row[8+pos++]!=id) bad=1;
}
static void func_10008790(int c,int m,int v,int t) {
    event(0x10008790);
    if (c!=7 || m!=3 || v!=16 || t) bad=1;
}
static void func_1000886C(int c,int m,int v) {
    event(0x1000886C);
    if (c!=7 || m!=((row[0] && pos==1)?3:4) || writes>=2 || v!=row[12+writes++]) bad=1;
}
static int func_150A29C8(int a,int b) {
    event(0x150A29C8);
    if (a || b!=0x4041) bad=1;
    return row[5];
}
static u8 func_10008A4C(int c,int n) {
    event(0x10008A4C);
    if (c!=7 || n!=2) bad=1;
    return row[6];
}
#define sqrtf(v) __builtin_sqrtf(v)
@body
static int run(void) {
    unsigned i;
    for (i=0; i<sizeof(cases)/sizeof(*cases); i++) {
        row=cases[i];
        D_800BE9F0=row[4];
        pos=writes=0;
        if (func_1000BCBC(row[0],7,row[1],row[2],row[3])!=(row[0]?row[0]:1)) return 1;
        if (bad || pos!=row[7]) return 2;
    }
    return 0;
}
"""


def native(tmp, rows):
    text = (GAME / UNIT).read_text()
    start = text.index('s32 ' + NAME + '(', text.index('s32 ' + NAME + '(') + 1)
    body = text[start:text.index('\n}', start)+2]
    controls = [body.replace('0x4041', '0x4040'), body.replace('+ 4;', '+ 5;'),
                body.replace('state != level', '(u8)state != level')]
    src, exe = tmp / 'test.c', tmp / 'test'
    driver = DRIVER.replace('@rows', ',\n'.join('{' + ','.join(map(str, r)) + '}' for r in rows))
    for variant, expected_exit in zip([body] + controls, (0, 2, 2, 2)):
        src.write_text(driver.replace('@body', variant) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-mstackrealign', '-msse2', '-mfpmath=sse',
                           '-fno-math-errno', str(src), '-o', str(exe)], cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == expected_exit
    print(len(rows), 'SDK32 cases and three negative controls passed per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        native(Path(directory), guest(check_image(Path(directory))))
