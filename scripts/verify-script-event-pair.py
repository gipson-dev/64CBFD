"""Verify the command-39 event pair directly from unpatched IDO output."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC,
                                UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
ENTRY = 0x150F9720
CALLER = 0x1509D7C0
RECEIVER = 0x151494E0
TABLE = 0xA1C40  # physical alias for D_800A1C40


def guest(rom, code):
    machine = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    script = 0x200100
    for address in (ENTRY, CALLER, RECEIVER, TABLE, script):
        machine.mem_map(address & ~4095, 4096)
    machine.mem_write(ENTRY, code)
    machine.mem_write(CALLER, rom[0xCAC70:0xCAC78])
    # Synthetic pairs exercise every byte index without assuming retail table length.
    pairs = bytes(x for i in range(256) for x in (i, i ^ 0xff))
    for index, phase, change in itertools.product(range(256), (0, 8), (False, True)):
        sp = 0x200E00 + phase
        record = sp - 8
        machine.mem_write(TABLE, pairs)
        machine.mem_write(sp - 40, b'\xA5' * 48)
        machine.mem_write(script + 7, bytes([index]))
        machine.reg_write(UC_MIPS_REG_SP, sp)
        machine.reg_write(UC_MIPS_REG_A1, script)
        pc = CALLER
        expected = bytearray(b'\0\0\0\0\0\xa5\xa5\xa5')
        for step, offset in enumerate((56, 80)):
            machine.emu_start(pc, RECEIVER, count=24)
            assert machine.reg_read(UC_MIPS_REG_PC) == RECEIVER
            assert machine.reg_read(UC_MIPS_REG_SP) == sp - 40
            assert machine.reg_read(UC_MIPS_REG_A0) == record
            assert machine.reg_read(UC_MIPS_REG_A1) == 0x42
            expected[4] = index if not step else index ^ (0x55 if change else 0xff)
            assert machine.mem_read(record, 8) == expected
            if not step and change:
                machine.mem_write(TABLE + index * 2 + 1, bytes([index ^ 0x55]))
                expected[:] = b'\x12\x34\x56\x78\x00\xfe\xdc\xba'
                machine.mem_write(record, bytes(expected))
            pc = machine.reg_read(UC_MIPS_REG_RA)
            assert pc == ENTRY + offset + 8
            for reg in range(UC_MIPS_REG_V0, UC_MIPS_REG_V0 + 14):
                machine.reg_write(reg, 0xBAD00000 + reg)
        machine.emu_start(pc, CALLER + 8, count=8)
        assert machine.reg_read(UC_MIPS_REG_PC) == CALLER + 8
        assert machine.reg_read(UC_MIPS_REG_SP) == sp
    print('1024 command-39 guest cases passed')


def native(tmp, functions):
    harness = r'''
#include <ultra64.h>
static u8 D_800A1C40[256][2];
static s32 saved, index, stage, error;
void func_151494E0(s32 address, u8 selector) {
    s32 *target = (s32 *)address;
    if (selector == 0x3F) {
        if (stage++ != 2 || *target != index) error = 3;
        return;
    }
    u8 code = ((u8 *)target)[4];
    if (selector != 0x42) error = 4;
    if (stage++ == 0) {
        saved = address;
        if (*target || code != index) error = 1;
        *target = 1234;
        D_800A1C40[index][1] ^= 0xaa;
    } else {
        if (saved != address || *target != 1234 || code != (index ^ 0x55)) error = 2;
        saved = 0;
    }
}
''' + functions + r'''
static int run(void) {
    for (index = 0; index < 256; ++index) {
        stage = 0;
        D_800A1C40[index][0] = index;
        D_800A1C40[index][1] = index ^ 0xff;
        func_150F9720(index);
        func_150F884C(0, index);
        if (error || saved || stage != 3) return 1;
    }
    return 0;
}
''' + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    src, exe = tmp / 'pair.c', tmp / 'pair'
    src.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + [src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '256 native cases passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_124920.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'pair')
    text, symbols, refs = parse_object(obj)
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    functions = []
    for entry, size, calls in [(ENTRY, 104, (56, 80)), (0x150F884C, 48, (24,))]:
        name = f'func_{entry:08X}'
        assert name not in guards and symbols[name]['size'] == size
        start = symbols[name]['value']
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+size}
        expected = {k: [('R_MIPS_26', 'func_151494E0')] for k in calls}
        if entry == ENTRY:
            expected[16] = [('R_MIPS_HI16', 'D_800A1C40')]
            expected[20] = [('R_MIPS_LO16', 'D_800A1C40')]
        assert reloc == expected
        code = struct.pack(f'>{size//4}I', *bound_blob(text[start:start+size], reloc))
        pos = entry - 0x15000000 + 0x2D4B0
        assert code == rom[pos:pos+size]
        functions.append(body(source, name))
        if entry == ENTRY:
            guest(rom, code)
    native(tmp, '\n'.join(functions))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
