"""Check sliding-object scheduling, the eight-way table binding and linked behavior."""
import csv
from pathlib import Path
import shlex
import subprocess
import tempfile
import unittest

from verify_ido_slots import GAME
from tools.pad_generated_object import parse_object
from tools.tests.test_game_sliding_object_match import SlidingObjectTests

NAME = 'func_1511B07C'
OBJECT = 'build/src/game/generated_142560.c.o'


def slot(path):
    text, symbols, relocations = parse_object(path)
    start = symbols[NAME]['value']
    end = start + symbols[NAME]['size']
    return text[start:end], {i-start: refs for i, refs in relocations.items() if start <= i < end}


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for step in plan.splitlines() for line in step.split(' && ')
                if '/cc -c ' in line and ' -o ' + OBJECT + '.sliding_object.compact ' in line]
    raw = tmp / 'slide.o'
    subprocess.run(command[:-2] + [raw, command[-1]], cwd=GAME, check=True)
    code, refs = slot(raw)
    fitted, bound = slot(GAME / OBJECT)
    assert len(code) == len(fitted) == 1184
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert not rows
    for offset, kind in [(0x12C, 'R_MIPS_HI16'), (0x134, 'R_MIPS_LO16')]:
        assert refs.pop(offset) == [(kind, '.rodata')]
        assert bound.pop(offset) == [(kind, 'jtbl_800A3198_game')]
    assert refs == bound
    assert code == fitted
    verify_native(tmp, GAME / command[-1])


def verify_native(tmp, source):
    """Replay the same movement, callback and saved-origin cases on host C."""
    import ctypes as c
    import struct
    from tools.tests.test_game_sliding_object_match import cases, ACTOR

    unit = tmp / 'slide.c'
    unit.write_text("""
#include <stdint.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef int16_t s16;
typedef int32_t s32;
typedef float f32;
_Alignas(4) u8 records[480];
u8 *D_800DBEF4 = records, D_800C35EA;
f32 D_800A31B8;
int blocked;
""" + source.read_text().replace('#include <ultra64.h>', '') + """
unsigned events[64], count;
static void log_value(unsigned n) {
    if (count < 64) events[count++] = n;
}
s32 func_15022B08(s32 index, s32 category) {
    log_value(0x15022B08); log_value(index); log_value(category); return blocked;
}
void func_1511F990(u8 *p, s32 action) {
    log_value(0x1511F990); log_value(p == records + 320); log_value(action);
}
void func_100111C8(u16 handle) {
    log_value(0x100111C8); log_value(handle);
}
void func_15114D24(void *p, s32 id, s32 volume, s16 a, s16 b, s32 c) {
    log_value(0x15114D24); log_value(p == records + 320); log_value(id);
    log_value(volume); log_value(a); log_value(b); log_value(c);
}
void run(void) { count = 0; func_1511B07C(records + 320); }
""")
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(0x247C78)
        rate, = struct.unpack('>f', rom.read(4))
    for opt in ('-O0', '-O2', '-O3'):
        lib = tmp / (opt + '.so')
        subprocess.run(['cc', opt, '-shared', '-fPIC', '-ffp-contract=off',
                        '-fno-strict-aliasing', unit, '-o', lib], check=True)
        host = c.CDLL(str(lib))
        host.run.restype = None
        c.c_float.in_dll(host, 'D_800A31B8').value = rate
        records = (c.c_ubyte * 480).in_dll(host, 'records')
        events = (c.c_uint * 64).in_dll(host, 'events')
        count = c.c_uint.in_dll(host, 'count')
        for pattern, mode, initial, expected, calls in cases():
            c.c_ubyte.in_dll(host, 'D_800C35EA').value = mode in (6, 7)
            c.c_int.in_dll(host, 'blocked').value = mode == 7
            record = bytearray([0xA5] * 160)
            struct.pack_into('=I', record, 60, pattern | 0x400)
            struct.pack_into('=ii', record, 124, *((0, 0) if mode >= 6 else (-20, 30)))

            def apply(values):
                x, z, speed, phase, handle = values
                struct.pack_into('=h', record, 16, x)
                struct.pack_into('=h', record, 20, z)
                struct.pack_into('=f', record, 132, speed)
                struct.pack_into('=BH', record, 115, 0xA4 | phase, handle)

            apply(initial)
            records[320:] = record
            host.run()
            apply(expected)
            if mode in (6, 8):
                struct.pack_into('=ii', record, 124, -20 if mode == 6 else 20 - (1 << 31), 30)
            assert bytes(records[320:]) == record, (opt, pattern, mode, initial)
            assert events[:count.value] == [1 if x == ACTOR else x for call in calls for x in call]


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
    result = unittest.TextTestRunner().run(SlidingObjectTests('test_motion'))
    if result.skipped or not result.wasSuccessful():
        raise SystemExit(1)
