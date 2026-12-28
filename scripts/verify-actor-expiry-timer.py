"""Verify the actor timer callback against fresh IDO output and US code."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_6B320.c'
NAME = 'func_1503EEC0'
ENTRY = 0x1503EEC0


def compile_slot(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '-O2' in cmd and '--function-object '+NAME+'=' not in plan
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp/'raw.o', NAME)
    assert len(raw) == 140 and len(refs) == 8 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    return raw, refs


UPDATE, RELEASE = 0x1503ECA0, 0x15060F28
CONTROL, ACTORS, TICKS = 0xC6660, 0x800CC2D0, 0xBE9E4
DURATIONS = (-32768, -1, 0, 1, 32767)
STEPS = (-2147483648, -32769, -1, 0, 1, 32768, 2147483647)


def guest(code):
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    m.mem_map(0, 0x200000)
    m.mem_map(0x15000000, 0x200000)
    m.mem_write(ENTRY, code)
    calls = []

    def helper(cpu, pc, size, data):
        arg = cpu.reg_read(reg.UC_MIPS_REG_A0)
        if pc == UPDATE:
            calls.append((pc, arg))
            cpu.mem_write(CONTROL, initial)
            cpu.mem_write(TICKS, struct.pack('>i', ticks))
        else:
            calls.append((pc, arg, cpu.reg_read(reg.UC_MIPS_REG_A1)))
            assert cpu.mem_read(CONTROL, len(expected)) == expected
        for i in range(14):
            cpu.reg_write(reg.UC_MIPS_REG_V0+i, 0xDEADBEEF)

    for addr in (UPDATE, RELEASE):
        m.mem_write(addr, bytes.fromhex('03e0000800000000'))
        m.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)
    for index, duration, ticks in itertools.product(range(26), DURATIONS, STEPS):
        offset = index*16+12
        expected = bytearray(b'\xA5'*(26*16))
        struct.pack_into('>h', expected, offset, duration)
        initial = bytes(expected)
        diff = (duration-ticks) & 0xffffffff
        struct.pack_into('>H', expected, offset, diff & 65535)
        wanted = [(UPDATE, index)]
        if not diff or diff >= 0x80000000:
            wanted.append((RELEASE, ACTORS+index*812, 1))
        calls.clear()
        m.reg_write(reg.UC_MIPS_REG_A0, index)
        m.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
        m.reg_write(reg.UC_MIPS_REG_RA, 0x15000000)
        m.emu_start(ENTRY, 0x15000000, count=64)
        assert m.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
        assert m.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
        assert calls == wanted and m.mem_read(CONTROL, len(expected)) == expected


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
static struct106 D_800C6660[26];
static struct127 D_800CC2D0[26];
static s32 D_800BE9E4, slot, calls, duration, ticks;
static s16 *timer;
void func_1503ECA0(s32 i) {
    calls = i == slot && !calls ? 1 : 100;
    *timer = duration;
    D_800BE9E4 = ticks;
}
void func_15060F28(struct127 *actor, s32 mode) {
    calls = calls == 1 && actor == &D_800CC2D0[slot] && mode == 1 ? 2 : 100;
}
@body
static int run(void) {
    s32 times[] = {@times}, steps[] = {@steps};
    for (slot = 0; slot < 26; slot++)
    for (int i = 0; i < 5; i++)
    for (int j = 0; j < 7; j++) {
        timer = (s16 *)((u8 *)&D_800C6660[slot]+12);
        duration = times[i];
        ticks = steps[j];
        calls = 0;
        u32 result = (u32)duration - (u32)ticks;
        func_1503EEC0(slot);
        if ((u16)*timer != (u16)result || calls != 1+(!result || result >= 0x80000000u)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME/UNIT).read_text()
    start = text.index('s32 '+NAME+'(')
    body = text[start:text.index('\n}', start)+2]
    driver = DRIVER.replace('@times', str(DURATIONS)[1:-1]).replace('@steps', str(STEPS)[1:-1])+START
    path, exe = tmp/'test.c', tmp/'test'
    for variant, status in [(body, 0), (body.replace('value <=', '(s16)value <='), 1),
                            (body.replace('<=', '<'), 1), (body.replace('index], 1', 'index], 0'), 1)]:
        path.write_text(driver.replace('@body', variant))
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', '-Wno-return-type', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


def verify(tmp):
    raw, refs = compile_slot(tmp)
    rom = (GAME/'conker.us.bin').read_bytes()
    elf = (GAME/'build/conker.us.elf').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    code = struct.pack('>35I', *bound_blob(raw, refs, syms, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 140)
    retail = rom[0x6C370:0x6C370+140]
    assert code == elf[at:at+140] == retail
    table = elf_slot_offset(elf, 0x80084448, 8)
    assert elf[table:table+8] == rom[0x228F08:0x228F10] == struct.pack('>II', ENTRY, ENTRY)
    guest(retail)
    guest(code)
    native(tmp)
    print(NAME, '910 cases per MIPS stream and SDK32 profile, three controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
