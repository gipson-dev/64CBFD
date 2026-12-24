"""Verify the four-handler effect reset directly from unpatched IDO output."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC,
                                UC_MIPS_REG_RA, UC_MIPS_REG_S0, UC_MIPS_REG_SP, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
ENTRY = 0x151C9ED4
CALLER = 0x151C9BA0
CALLS = {28: 0x15160274, 40: 0x1515572C, 52: 0x151A561C, 64: 0x151494E0}
FLAG = 0x8CD00  # physical address for guest KSEG0 0x8008CD00


def guest(rom, code):
    machine = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    for page in {x & ~4095 for x in (ENTRY, CALLER, FLAG, 0x200000, *CALLS.values())}:
        machine.mem_map(page, 4096)
    machine.mem_write(ENTRY, code)
    machine.mem_write(CALLER, rom[0x1F7050:0x1F706C])
    for owner, phase, flag, mask in itertools.product(
            (0, 0x80201000, 0xFFFFFFFF), (0, 8), (1, 0xFF), range(16)):
        sp = 0x200E00 + phase
        record = sp - 40 - 4
        machine.mem_write(0x200000, b'\xA5' * 4096)
        machine.mem_write(FLAG - 1, bytes([0x55, flag, 0xAA]))
        machine.reg_write(UC_MIPS_REG_SP, sp)
        machine.reg_write(UC_MIPS_REG_A0, owner)
        machine.reg_write(UC_MIPS_REG_A1, 0x12345678)
        machine.reg_write(UC_MIPS_REG_RA, 0x15001000)
        machine.reg_write(UC_MIPS_REG_S0, 0x76543210)
        expected = owner
        pc = CALLER
        for i, (offset, dest) in enumerate(CALLS.items()):
            machine.emu_start(pc, dest, count=20)
            assert machine.reg_read(UC_MIPS_REG_PC) == dest
            assert machine.reg_read(UC_MIPS_REG_SP) == sp - 80
            assert machine.reg_read(UC_MIPS_REG_A0) == record
            assert machine.reg_read(UC_MIPS_REG_A1) == 0x21
            assert machine.mem_read(record, 4) == struct.pack('>I', expected)
            assert machine.mem_read(FLAG, 1) == bytes([flag])
            if mask & (1 << i):
                expected ^= 0x10203040 + i
                machine.mem_write(record, struct.pack('>I', expected))
            flag = 0xC0 + i
            machine.mem_write(FLAG, bytes([flag]))
            pc = machine.reg_read(UC_MIPS_REG_RA)
            assert pc == ENTRY + offset + 8
            for reg in range(UC_MIPS_REG_V0, UC_MIPS_REG_V0 + 14):
                machine.reg_write(reg, 0xBAD00000 + reg)
        machine.emu_start(pc, CALLER + 28, count=10)
        assert machine.reg_read(UC_MIPS_REG_PC) == CALLER + 28
        assert machine.reg_read(UC_MIPS_REG_SP) == sp - 40
        assert machine.reg_read(UC_MIPS_REG_S0) == owner
        assert machine.mem_read(FLAG - 1, 3) == b'\x55\x00\xAA'
        assert machine.mem_read(sp + 4, 4) == struct.pack('>I', 0x12345678)
    print('192 connected guest cases passed')


def native(tmp, function):
    harness = r'''
#include <ultra64.h>
static u8 D_8008CD00, objects[5];
static void **saved;
static void *expected;
static int mask, stage, error;
static void receive(void *address, u8 selector, int index) {
    void **record = address;
    if (!index) saved = record;
    if (index != stage++ || selector != 0x21 || record != saved ||
        *record != expected || D_8008CD00 != (0x80 + index)) error = 1;
    if (mask & (1 << index)) *record = expected = objects + index + 1;
    if (index == 3) saved = 0;
    D_8008CD00++;
}
void func_15160274(s32 p, u8 key) { receive((void *)p, key, 0); }
void func_1515572C(void *p, u8 key) { receive(p, key, 1); }
void func_151A561C(s32 p, u8 key) { receive((void *)p, key, 2); }
void func_151494E0(s32 p, u8 key) { receive((void *)p, key, 3); }
''' + function + r'''
static int run(void) {
    for (mask = 0; mask < 16; ++mask) {
        for (int present = 0; present <= 1; ++present) {
            expected = present ? objects : 0;
            stage = 0;
            D_8008CD00 = 0x80;
            func_151C9ED4(expected);
            if (saved || error || stage != 4 || D_8008CD00) return 1;
        }
    }
    return 0;
}
''' + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    src, exe = tmp / 'reset.c', tmp / 'reset'
    src.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + [src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '32 native cases passed')


def verify(tmp):
    name = 'func_151C9ED4'
    source = (GAME / 'src/game/generated_1F4650.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'reset')
    text, symbols, refs = parse_object(obj)
    start = symbols[name]['value']
    assert symbols[name]['size'] == 100
    reloc = {k-start: v for k, v in refs.items() if start <= k < start+100}
    assert reloc == {**{k: [('R_MIPS_26', f'func_{v:08X}')] for k, v in CALLS.items()},
                     72: [('R_MIPS_HI16', 'D_8008CD00')], 76: [('R_MIPS_LO16', 'D_8008CD00')]}
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    code = struct.pack('>25I', *bound_blob(text[start:start+100], reloc))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert code == rom[0x1F7384:0x1F73E8]
    guest(rom, code)
    native(tmp, body(source[source.rindex('void ' + name + '('):], name))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
