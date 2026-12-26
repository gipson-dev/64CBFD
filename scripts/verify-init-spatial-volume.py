"""Check the Init spatial volume callback and its channel table dispatch."""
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

NAME = 'func_1000C934'
UNIT = 'src/init_B1B0.c'
ENTRY, FIRST, END = 0x1000C934, 0x1000D634, 0x1000D678
QUERY, UPDATE = 0x100114D0, 0x1000E40C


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
    assert len(code) == 228 and len(refs) == 6
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols['D_8002B07C'] + 76 * 16 == 0x8002B53C
    for addr, offset, size in [(ENTRY, 0xC934, 228), (FIRST, 0xD634, END-FIRST),
                               (0x8002B53C, 0x2B53C, 4)]:
        at = elf_slot_offset(elf, addr, size)
        assert elf[at:at+size] == rom[offset:offset+size]
    assert struct.pack('>57I', *bound_blob(code, refs, symbols)) == rom[0xC934:0xCA18]
    assert struct.unpack_from('>I', rom, 0x2B53C)[0] == ENTRY
    return rom


def guest(rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_write(ENTRY, rom[0xC934:0xCA18])
    cpu.mem_write(FIRST, rom[0xD634:0xD678])
    cpu.mem_write(0x2B53C, rom[0x2B53C:0x2B540])
    sp, record, slot = 0x70000, 0x40000, 0x417B0

    def store(addr, value):
        cpu.mem_write(addr, struct.pack('>I', value & 0xFFFFFFFF))

    def load(addr):
        return struct.unpack('>I', cpu.mem_read(addr, 4))[0]

    def hook(machine, pc, size, user):
        args = tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        stack = machine.reg_read(reg.UC_MIPS_REG_SP)
        calls.append(pc)
        if pc == ENTRY:
            assert args == (old & 0xFFFFFFFF, 7, 0x3F800000, 0x40000000)
            assert stack == sp and load(sp+16) == 0x40400000
            return
        assert stack == sp-64
        if pc == QUERY:
            assert args == (2200, 1066, 0xFFFFF9C0, 12000)
            assert [load(stack+i) for i in range(16, 36, 4)] == [3000, 1500, 0, stack+60, 0]
            store(stack+60, sample)
        else:
            assert args[:2] == (84, expected & 0xFFFFFFFF)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (ENTRY, QUERY, UPDATE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    cpu.hook_add(UC_HOOK_CODE, lambda m, pc, size, data: m.emu_stop(), begin=END, end=END)
    store(0xDBFF0, 0x50000)
    store(slot, record)
    store(record+4, 76)
    cpu.mem_write(sp+51, b'\x07')
    cpu.mem_write(sp+68, struct.pack('>fff', 1, 2, 3))
    count = 0
    for mode, flags, sample in itertools.product((54, 55), (0, 1, 2, 3),
                                                 (0, 255, 256, 0x2F00, 0xFF00, 0xFFFF1234)):
        query = mode == 55 and not (flags & 1)
        expected = 12000 - (sample & 0xFF00) if query else 0
        store(0xBE9F0, mode)
        store(0x505F0, flags)
        for old in (expected, expected + 1, expected + 65536):
            calls = []
            store(record+52, old)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_S0, record)
            cpu.reg_write(reg.UC_MIPS_REG_S1, slot)
            cpu.emu_start(FIRST, END+4, count=128)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END, (hex(cpu.reg_read(reg.UC_MIPS_REG_PC)),calls,mode,flags,sample,old)
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert calls == [ENTRY] + [QUERY]*query + [UPDATE]*(old != expected)
            assert load(record+52) == (expected | 0x80000000) & 0xFFFFFFFF
            count += 1
    print(count, 'dispatch cases passed')


DRIVER = r"""
#include <ultra64.h>
static struct { u8 pad[0x5F0]; s32 unk5F0; } state, *D_800DBFF0 = &state;
static s32 D_800BE9F0, sample, expected, queries, writes, bad;
static void func_100114D0(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 *g,s32 *h,s32 *i) {
    if (a!=2200 || b!=1066 || c!=-1600 || d!=12000 || e!=3000 || f!=1500 || g || i) bad=1;
    queries++;
    *h = sample;
}
static void func_1000E40C(s32 channel, s32 value) {
    if (channel != 84 || value != expected) bad=1;
    writes++;
}
@body
static int run(void) {
    s32 (*callback)(s32,u8,f32,f32,f32) = func_1000C934;
    int mode, flags, j, active;
    for (mode=54; mode<=55; mode++) for (flags=0; flags<4; flags++) {
        D_800BE9F0=mode;
        state.unk5F0=flags;
        active = mode==55 && !(flags&1);
        for (sample=0; sample<65536; sample++) for (j=0; j<2; j++) {
            expected=active ? 12000-(sample/256)*256 : 0;
            queries=writes=0;
            if ((u32)callback(expected+j*65536,7,1,2,3) != ((u32)expected|0x80000000U)) return 1;
            if (queries!=active || writes!=j || bad) return 2;
        }
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('s32 ' + NAME + '(', text.index('s32 ' + NAME + '(') + 1)
    body = text[start:text.index('\n}', start)+2]
    controls = [body.replace('0xFF00', '0xFF'), body.replace('84, value', '83, value'),
                body.replace('value != previous', '(u16)value != (u16)previous')]
    src, exe = tmp / 'test.c', tmp / 'test'
    for variant, expected_exit in zip([body] + controls, (0, 1, 2, 2)):
        src.write_text(DRIVER.replace('@body', variant) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-mstackrealign', str(src), '-o', str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == expected_exit
    print('1048576 SDK32 cases and three negative controls passed per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        guest(check_image(Path(directory)))
        native(Path(directory))
