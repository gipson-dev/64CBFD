"""Check direct modes 3 and 4, the mode 0 height calculation and all three emitters."""
import csv
import shlex
import subprocess
import tempfile
import unittest
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.tests import test_game_region_emission as oracle

OBJ = 'build/src/game_39750.c.o'
SLOTS = [('func_1500D3AC', 1308, 39), ('func_1500D8C8', 1472, 45)]


def check_mode_zero(tmp):
    name = 'func_1500C2F0'
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {OBJ}.compact ' in line]
    raw = tmp / 'region.o'
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    fitted, bindings = payload(GAME / OBJ, name)
    assert len(code) == 1500 and len(fitted) == 1504
    assert len(refs) == len(bindings) == 45
    # The height stores and nearest-bound branch precede the clock delay slot.
    assert code[0x1B0:0x1D8] == fitted[0x1B0:0x1D8]
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == name]
    expected = {0x44, 0x48, 0x78, 0x90, 0xEC, 0x238, 0x23C, 0x274, 0x278,
                0x2C0, 0x2C4, 0x2C8, 0x2CC, 0x3E0, 0x3E4, 0x428, 0x42C, 0x5A8}
    assert len(rows) == 18 and {int(r['offset'], 0) for r in rows} == expected


def native(source, tmp):
    text = source.read_text()
    body = text[text.index('void func_15008340('):text.index('#include "libc/string.h"')]
    start = text.index('/* Full products select')
    body += text[start:text.index('#endif', start) + 6]
    start = text.index('typedef struct { u16 ids[9]; } RegionModels0;')
    body += '\n' + text[start:text.index('\n}', start) + 2]
    program = r'''
#include <ultra64.h>
#include "functions.h"
#include "variables.h"
#include "cbfd_function_names.h"
''' + body + r'''
f32 fabsf(f32 x) { return __builtin_fabsf(x); }
RegionModels0 D_800960F0 = {{NINE_IDS}};
RegionModels D_80096104 = {{MODELS}};
typedef union { u32 word; f32 value; } Float;
static const u32 data[] = {DATA};
static unsigned cursor, mode, failed, clockPending, calls;
static u32 take(void) {
    if (cursor >= sizeof(data)/sizeof(data[0])) { failed = 1; return 0; }
    return data[cursor++];
}
static f32 number(void) {
    Float f;
    f.word = take();
    return f.value;
}
f32 func_1514462C(struct134 *region) { return mode == 3 ? 5000000.f : 500000.f; }
void func_15008340(struct134 *region, f32 *x, f32 *z, f32 *top, f32 *bottom) {
    *x = number(); *z = number(); *top = number(); *bottom = number();
}
u32 osGetCount(void) {
    if (clockPending) failed = 1;
    clockPending = 1;
    return take();
}
s32 func_150ADA20(void) {
    if (!clockPending) failed = 1;
    clockPending = 0;
    return (s32)take();
}
void func_1510F800(s32 arg) { if (arg) failed = 1; }
u8 *func_1510FD20(s32 x, s32 z) { return NULL; }
void *func_15132A4C(void *descriptor, s32 kind, s32 alpha, s32 flags, u8 color, s32 active) {
    unsigned i;
    const unsigned char *bytes = descriptor;
    if (kind != 3 || alpha != 255 || flags || color != 255 || active != 1) failed = 1;
    for (i = 0; i < 20; i++) {
        u32 word;
        __builtin_memcpy(&word, bytes + 4*i, 4);
        if (word != take()) failed = 1;
    }
    u16 model;
    __builtin_memcpy(&model, bytes + 0x56, 2);
    if (model != take()) failed = 1;
    calls++;
    return NULL;
}
static int run(void) {
    unsigned i;
    for (mode = 0; mode <= 4; mode++) {
        if (mode == 1 || mode == 2) continue;
        for (i = 0; i < 256; i++) {
            f32 density = number();
            unsigned expected = take();
            calls = 0;
            if (mode == 0) emitRegionModelGroupEffects(NULL, density);
            else if (mode == 3) emitRegionEffects(NULL, density);
            else emitRegionModelEffects(NULL, density);
            if (failed || clockPending || calls != expected) return 1;
        }
    }
    return cursor != sizeof(data)/sizeof(data[0]);
}
''' + START
    data = []
    for mode in (0, 3, 4):
        for density, rows in oracle.cases(mode):
            data.extend([oracle.bits(density), len(rows)])
            for point, draws, values, model in rows:
                data.extend(map(oracle.bits, point))
                for pair in draws:
                    data.extend(pair)
                data.extend(map(oracle.bits, values))
                data.append(model)
    src = tmp / 'native.c'
    exe = tmp / 'native'
    program = program.replace('NINE_IDS', ','.join(map(str, oracle.MODELS_ZERO)))
    src.write_text(program.replace('MODELS', ','.join(map(str, oracle.MODELS)))
                   .replace('DATA', ',\n'.join(map(str, data))))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + ['-Wno-unused-variable', src, '-o', exe], check=True)
        subprocess.run([exe], check=True, timeout=10)
        print(opt, '768 native cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    check_compiler({OBJ: SLOTS}, literal_bases={OBJ: 'D_8009616C'})
    suite = unittest.TestSuite(oracle.RegionEmissionTests('test_mode_' + mode)
                               for mode in ('zero', 'three', 'four'))
    result = unittest.TextTestRunner().run(suite)
    assert result.wasSuccessful() and not result.skipped and result.testsRun == 3
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        check_mode_zero(Path(folder))
        native(GAME / 'src/game_39750.c', Path(folder))
