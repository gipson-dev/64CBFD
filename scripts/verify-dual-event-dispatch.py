"""Verify three event-record dispatchers directly from unpatched IDO output."""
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

PAIR = {40: 0x15147D64, 52: 0x151494E0, 60: 0x1519F3B8}
SINGLE = {32: 0x15191B8C, 44: 0x151494E0}
GAME = ROOT / 'conker'


def guest(entry, code, calls):
    single = calls == SINGLE
    machine = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    owner, stop = 0x200100, 0x15001000
    for page in {x & ~4095 for x in (owner, stop, entry, *calls.values())}:
        machine.mem_map(page, 4096)
    machine.mem_write(entry, code)
    for target, key, phase, change in itertools.product(
            (0, 1, 0x80001234, 0xffffffff), (0, 1, 127, 128, 255), (0, 8), (False, True)):
        sp = 0x200e00 + phase
        record = sp - (8 if single else 12)
        if single:
            owner = 0x200100 + (target & 0x3fc)
        data = struct.pack('>IB', owner if single else target, key)
        machine.mem_write(0x200000, bytes([0xa5]) * 4096)
        if single:
            machine.mem_write(owner + 59, bytes([key]))
        else:
            machine.mem_write(owner + 24, data)
        machine.reg_write(UC_MIPS_REG_SP, sp)
        machine.reg_write(UC_MIPS_REG_RA, stop)
        machine.reg_write(UC_MIPS_REG_A0, owner)
        pc = entry
        for offset, dest in calls.items():
            machine.emu_start(pc, dest, count=24)
            assert machine.reg_read(UC_MIPS_REG_PC) == dest
            assert machine.reg_read(UC_MIPS_REG_SP) == sp - 40
            assert machine.reg_read(UC_MIPS_REG_A0) == (owner if offset == 60 else record)
            if offset != 60:
                assert machine.reg_read(UC_MIPS_REG_A1) == (13 if single else 10)
                assert machine.mem_read(record, 8) == data + b'\xa5' * 3
            if offset == min(calls) and change:
                data = bytes(b ^ 255 for b in data)
                machine.mem_write(record, data)
                machine.mem_write(owner + (59 if single else 24), bytes(1 if single else 5))
            pc = machine.reg_read(UC_MIPS_REG_RA)
            assert pc == entry + offset + 8
            for reg in range(UC_MIPS_REG_V0, UC_MIPS_REG_V0 + 14):
                machine.reg_write(reg, 0xbad00000 + reg)
        machine.emu_start(pc, stop, count=10)
        assert machine.reg_read(UC_MIPS_REG_PC) == stop
        assert machine.reg_read(UC_MIPS_REG_SP) == sp
        assert machine.reg_read(UC_MIPS_REG_RA) == stop


def native(tmp, functions, event_type):
    harness = r'''
#include <ultra64.h>
static u8 input[64] __attribute__((aligned(4)));
''' + event_type + r'''
static u8 object;
static u8 *saved;
static int stage, error, key, single;
void func_15191B8C(s32 address, u8 selector) {
    saved = (u8 *)address;
    if (!single || stage++ != 0 || selector != 13 || *(u8 **)saved != input || saved[4] != key) error = 4;
    *(u8 **)saved = 0;
    saved[4] ^= 255;
    input[59] = 0;
}
void func_15147D64(s32 address, u8 selector) {
    void *p = (void *)address;
    saved = p;
    if (stage++ != 0 || selector != 10 || *(u8 **)p != &object || saved[4] != key) error = 1;
    *(u8 **)p = 0;
    saved[4] ^= 255;
    input[28] = 0;
}
void func_151494E0(s32 address, u8 selector) {
    void *p = (void *)address;
    if (stage++ != 1 || selector != (single ? 13 : 10) || p != saved || *(u8 **)p ||
        saved[4] != (key ^ 255)) error = 2;
}
void func_1519F3B8(u8 *p) {
    if (stage++ != 2 || p != input) error = 3;
}
''' + '\n'.join(functions.values()) + '''
static void (*callbacks[])(u8 *) = {''' + ','.join(functions) + '''};
static int run(void) {
    for (int j = 0; j < 3; ++j) {
        for (key = 0; key < 256; ++key) {
            *(u8 **)(input + 24) = &object;
            single = j == 2;
            input[28] = input[59] = key;
            stage = 0;
            callbacks[j](input);
            if (error || stage != (single ? 2 : 3)) return 1;
        }
    }
    return 0;
}
''' + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    src, exe = tmp / 'event.c', tmp / 'event'
    src.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '768 native cases passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = list(csv.DictReader(stream))
    functions = {}
    for entry, slot in [(0x151AA17C, 0x22FAB4), (0x151AA210, 0x22FAC0), (0x1507FF94, None)]:
        if slot is None:
            calls = SINGLE
            for site in (0xAC550, 0xAD418):
                assert struct.unpack_from('>I', rom, site)[0] == 0x0c000000 | ((entry >> 2) & 0x3ffffff)
            unit = 'generated_AC030'
        else:
            calls = PAIR
            assert struct.unpack_from('>I', rom, slot)[0] == entry
            unit = 'generated_1D6E80'
        source = (GAME / 'src/game' / (unit + '.c')).read_text()
        if slot is not None:
            end = source.index('} TargetEvent;') + len('} TargetEvent;')
            event_type = source[source.rindex('typedef struct {', 0, end):end]
        obj, _ = compile_owner(ROOT, tmp, source, unit)
        text, symbols, refs = parse_object(obj)
        size = 68 if slot is None else 84
        name = f'func_{entry:08X}'
        functions[name] = body(source[source.rindex('void ' + name + '('):], name)
        start = symbols[name]['value']
        assert symbols[name]['size'] == size
        assert {k-start: v for k, v in refs.items() if start <= k < start+size} == {
            k: [('R_MIPS_26', f'func_{v:08X}')] for k, v in calls.items()}
        raw = bytearray(text[start:start+size])
        for k, dest in calls.items():
            assert struct.unpack_from('>I', raw, k)[0] == 0x0c000000
            struct.pack_into('>I', raw, k, 0x0c000000 | ((dest >> 2) & 0x3ffffff))
        assert not any(row['function'] == name for row in guards)
        pos = entry - 0x15000000 + 0x2d4b0
        assert raw == rom[pos:pos+size]
        guest(entry, bytes(raw), calls)
        print(name, size // 4, 'raw words and 80 guest cases passed')
    native(tmp, functions, event_type)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
