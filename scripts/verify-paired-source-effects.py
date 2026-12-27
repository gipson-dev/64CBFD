"""Verify both command 51 bursts and their retained 16-float pool."""
import unittest
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path


from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_classifier_candidates import sections
from tools.tests.test_game_paired_emitters import PairedEmitterTest
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_E8C10.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


HARNESS = r"""
static EffectSource source[2];
EffectSource *D_800D3098 = source;
EffectSourcePair D_8009FE90 = {.index = {0, 1}};
EffectVector D_800A5480;
static u8 child[180];
static int seed, draws, actors, sprites, copied, closed, failed;

s32 func_150ADA20(void) {
    int draw = draws++;
    int second = 1 + 4 * (13 + seed % 9);
    if (draw == second + 1) return seed & 1;
    if (draw == second + 2) return (seed >> 1) & 1;
    return seed;
}
f32 func_150ADA68(void) { return 0.5f; }
void func_1514470C(EffectSource *p, void *dst) { failed |= p != source + (seed & 1); }
void func_15143794(s16 x, s16 y, f32 speed, void *dst) {}
void *func_1513264C(void *data, s32 a, s32 b, void *p, s32 d, u8 slot, s32 context) {
    ActorEmitterDescriptorE8C10 *item = data;
    failed |= a != 3 || b != 255 || p || d || slot != seed || context != -seed;
    failed |= sprites || item->flags != 0x12DE8 || item->duration != 40 + seed % 26;
    ++actors;
    return NULL;
}
u8 *func_15130280(void *data, u8 a, void *p, s32 d, u8 slot, s32 context) {
    SecondaryEmitter *item = data;
    failed |= a != 1 || p || d != 4 || slot != seed || context != -seed;
    failed |= actors != 13 + seed % 9 || item->duration != 30 + seed % 31;
    failed |= item->mode != (0x82CE07u | ((seed & 3u) << 6));
    ++sprites;
    return (seed & 4) ? child : NULL;
}
void *memcpy(void *dst, const void *src, size_t size) {
    failed |= dst != child + 168 || size != 4 || *(const f32 *)src != 0.917015016078949f;
    for (size_t i = 0; i < size; ++i) ((u8 *)dst)[i] = ((const u8 *)src)[i];
    ++copied;
    return dst;
}
void func_151D5334(EffectVector *v, f32 x, f32 y, f32 z, s32 a, u8 slot, s32 context) {
    failed |= closed || v->x != -1 || v->y != 2 || v->z != 3 || sprites != 17 + seed % 9;
    source[0].x = 42;
    ++closed;
}
void func_151D5404(EffectVector *v, f32 x, f32 y, f32 z, s32 a, s32 b, u8 slot, s32 context) {
    failed |= closed != 1 || v->x != 42 || v->y != 2 || v->z != 3;
    ++closed;
}
static int run(void) {
    for (seed = 0; seed < 256; ++seed) {
        draws = actors = sprites = copied = closed = 0;
        source[0].x = -1; source[0].y = 2; source[0].z = 3;
        func_150BD070(seed, -seed);
        if (failed || closed != 2 || copied != ((seed & 4) ? sprites : 0) ||
            draws != 4 + 4 * actors + 5 * sprites) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('typedef struct { s16 x, y, z; u8 pad[46]; } EffectSource;')
    end = text.index('\n}', text.index('void func_150BD070(', start)) + 2
    source = '#include "game/actor_emitter.h"\n' + text[start:end]
    assert source.count(' | 0x4000 | ') == 1
    path, exe = tmp / 'paired.c', tmp / 'paired'
    for opt in ('-O0', '-O2', '-O3'):
        for bad in (False, True):
            body = source.replace(' | 0x4000 | ', ' | ') if bad else source
            path.write_text(body + '\n' + HARNESS + START)
            subprocess.run(native_command(opt) + ['-mstackrealign', '-fno-builtin', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == int(bad)
    print('768 native cases, three missing-bit controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_150BD070'
    code, refs = payload(obj, name)
    assert len(code) == 1744 and len(refs) == 71
    pool = sections(obj)['.rodata'][1]
    pos = elf_slot_offset(ELF, 0x8009FEFC, 64)
    assert len(pool) == 64 and pool == ELF[pos:pos+64] == ROM[0x2449BC:0x2449FC]
    assert SYMS['D_8009FEFC'] == 0x8009FEFC
    assert sum(n == '.rodata' for row in refs.values() for _, n in row) == 32
    bindings = {i: [(kind, 'D_8009FEFC' if n == '.rodata' else n) for kind, n in row]
                for i, row in refs.items()}
    assert (code, bindings) == payload(GAME / TARGET, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    words = bound_blob(code, bindings, SYMS, elf_order=True)
    assert struct.pack('>436I', *words) == linked(0x150BD070, 1744)
    result = unittest.TextTestRunner().run(PairedEmitterTest('test_paired_emitter_command'))
    assert result.wasSuccessful() and not result.skipped
    native(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
