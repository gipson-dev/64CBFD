"""Check the scaled matrix callback and its dispatcher against the US ROM."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.tests import game_owner_matrix_scale_oracle as oracle
from unittest.mock import patch

GAME = ROOT / 'conker'


def verify(tmp):
    source = (GAME / 'src/game/generated_135D00.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert oracle.F not in {row['function'] for row in csv.DictReader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, oracle.F)
    text, symbols, refs = parse_object(obj)
    i = symbols[oracle.F]['value']
    assert symbols[oracle.F]['size'] == 236
    relocations = {k-i: v for k, v in refs.items() if i <= k < i+236}
    globals_ = dict(D_800A2490=0x800A2490, D_800BE9C0=0x800BE9C0)
    addresses = dict(globals_, func_150A8050=oracle.ROTATE, guMtxF2L=oracle.CONVERT)
    words = bound_blob(text[i:i+236], relocations, addresses)
    for entry, offset, length in [(oracle.ENTRY, 0x1361D4, 236), (0x1513B83C, 0x168CEC, 300),
                                  (0x80089C28, 0x22E6E8, 28), (oracle.CONVERT, 0xD4C40, 464)]:
        at = elf_slot_offset(elf, entry, length)
        assert elf[at:at+length] == rom[offset:offset+length]
    retail = list(struct.unpack_from('>59I', rom, 0x1361D4))
    assert words == retail
    # Supply the current compiler output and retail words to the existing
    # caller model in place of its archived pre-conversion object fixtures.
    roots = ([retail], words)
    (tmp / 'before-conker_conker.us.bin').write_bytes(rom)
    with patch.object(oracle, 'o', tmp), patch.object(oracle, 'images', return_value=roots):
        print(oracle.caller_suite()['cases'], 'caller cases passed', flush=True)
    converter = {oracle.CONVERT+4*i: w for i, w in enumerate(struct.unpack_from('>116I', rom, 0xD4C40))}
    cases = itertools.product((0, 3), (0x3F000000, 0xBF800000), (0, 1, 255),
                              (-128, 256), (0, 1, 2, 3), range(4))
    count = 0
    for pattern, scale, page, offset, mutation, rounding in cases:
        case = oracle.Case(pattern, scale, page, offset, mutation)
        oracle.compare(roots, case, s=globals_, connected=converter, rounding=rounding)
        count += 1
    print(count, 'connected converter cases passed', flush=True)
    native(tmp, source)


def native(tmp, source):
    unit, exe = tmp / 'scale.c', tmp / 'scale'
    start = source.rindex('typedef struct', 0, source.index('} MatrixOwner135D00;'))
    end = source.index('\n}', source.index('s32 func_15108D24(', start))+2
    code = """
typedef __SIZE_TYPE__ size_t;
typedef unsigned char u8;
typedef int s32;
typedef float f32;
typedef union { unsigned long long align; u8 bytes[64]; } Mtx;
static union { Mtx align; u8 bytes[0x4200]; } owner;
static f32 D_800A2490;
static u8 D_800BE9C0;
static int calls, error, change;
static u8 *captured;
static void func_150A8050(f32 m[4][4], f32 x, f32 y, f32 z) {
    if (calls++ || x != 1 || y != 0 || z != -1) error = 1;
    for (int i=0; i<16; ++i) m[i/4][i%4] = i+1;
    if (change & 1) {
        ++D_800BE9C0;
        D_800A2490 = -0.25f;
        *(f32 *)(captured+16) = 7.5f;
    }
    if (change & 2) {
        *(s32 *)(owner.bytes+0x50) = 0x400;
        *(f32 *)(owner.bytes+0x508) = 123;
    }
}
static void guMtxF2L(f32 m[4][4], Mtx *output) {
    if (calls++ != 1 || (u8 *)output != owner.bytes+0x78+64*D_800BE9C0) error = 2;
    for (int i=0; i<16; ++i) {
        f32 value = i+1;
        if (i/4 < 3 && i%4 < 3) value *= D_800A2490;
        if (i == 13) value = change & 1 ? 7.5f : -3.75f;
        if (m[i/4][i%4] != value) error = 3;
    }
}
""" + source[start:end] + """
static int run(void) {
    for (int page=0; page<256; ++page)
    for (int offset=-128; offset<=256; offset+=128)
    for (change=0; change<4; ++change) {
        D_800BE9C0 = page;
        D_800A2490 = 0.5f;
        *(s32 *)(owner.bytes+0x50) = offset;
        captured = owner.bytes + (0xF8 + offset);
        *(f32 *)captured = 1;
        *(f32 *)(captured+4) = -1;
        *(f32 *)(captured+16) = -3.75f;
        calls = 0;
        if (func_15108D24(owner.bytes, -1) != 1 || calls != 2 || error) return 1;
    }
    return 0;
}
"""
    for opt in ('-O0', '-O2', '-O3'):
        for bits in (32, 64):
            if bits == 32:
                flags = native_command(opt)
                main = START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
            else:
                flags = ['cc', '-m64', opt, '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error']
                main = 'int main(void) { return run(); }'
            unit.write_text(code + main)
            subprocess.run([*flags, '-fno-strict-aliasing', unit, '-o', exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)
            print(bits, opt, '4096 native cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
