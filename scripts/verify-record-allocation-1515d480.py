"""Verify record allocation and clearing at eleven direct call sites directly from unpatched IDO output."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC,
                                UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_V0,
                                UC_MIPS_REG_S3, UC_MIPS_REG_S4)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
ENTRY = 0x1515D480
ALLOC = 0x10003C40
ZERO = 0x100226F0


def guest(rom, code):
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    calls = [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal]
    assert len(calls) == 11
    sites = [0x15000000 + i - 0x2D4B0 for i in calls]
    for page in {x & ~4095 for x in [ENTRY, ALLOC, ZERO, 0x200000, *sites]}:
        m.mem_map(page, 4096)
    m.mem_write(ENTRY, code)
    for offset, pc in zip(calls, sites):
        m.mem_write(pc, rom[offset:offset+8])
        delay = rom[offset+4:offset+8].hex()
        assert delay in ('92640000', 'afa500e8', '24040001', '02602025', 'afa5003c', '02802025')
        for count, phase in itertools.product((0, 1, 2, 31, 255, 256, 65535), (0, 8)):
            top = 0x200C00 + phase
            result = 0x200100 + phase
            m.mem_write(0x200080, bytes([count & 255]))
            m.reg_write(UC_MIPS_REG_A0, count)
            m.reg_write(UC_MIPS_REG_S3, 0x200080 if delay == '92640000' else count)
            m.reg_write(UC_MIPS_REG_S4, count)
            m.reg_write(UC_MIPS_REG_SP, top)
            m.emu_start(pc, ALLOC, count=32)
            assert m.reg_read(UC_MIPS_REG_PC) == ALLOC
            assert m.reg_read(UC_MIPS_REG_SP) == top-32
            n = 1 if delay == '24040001' else (count & 255 if delay == '92640000' else count)
            assert [m.reg_read(UC_MIPS_REG_A0+i) for i in range(4)] == [96*n, 1, 2, 0]
            m.reg_write(UC_MIPS_REG_V0, result)
            m.reg_write(UC_MIPS_REG_A0, 0xDEADBEEF)
            m.emu_start(m.reg_read(UC_MIPS_REG_RA), ZERO, count=8)
            assert m.reg_read(UC_MIPS_REG_PC) == ZERO
            assert m.reg_read(UC_MIPS_REG_A0) == result
            assert m.reg_read(UC_MIPS_REG_A1) == 96*n
            m.reg_write(UC_MIPS_REG_V0, 0xDEADBEEF)
            m.emu_start(m.reg_read(UC_MIPS_REG_RA), pc+8, count=8)
            assert m.reg_read(UC_MIPS_REG_PC) == pc+8
            assert m.reg_read(UC_MIPS_REG_SP) == top and m.reg_read(UC_MIPS_REG_V0) == result


def native(tmp, selected):
    src = tmp / 'native.c'
    src.write_text(r"""
typedef unsigned char u8;
typedef int s32;
static u8 arena[96*256+32];
static int count, calls, bad;
static void *allocate_memory(int bytes, int a, int b, int c) {
    if(calls++ || bytes!=count*96 || a!=1 || b!=2 || c) bad=1;
    return arena+16;
}
static void bzero(void *dst, int bytes) {
    if(calls++!=1 || dst!=arena+16 || bytes!=count*96) {bad=1; return;}
    for(int i=0;i<bytes;i++) ((u8 *)dst)[i]=0;
}
""" + selected + r"""
static int run(void) {
    for(count=0;count<=256;count++) {
        for(unsigned i=0;i<sizeof(arena);i++) arena[i]=0xA5;
        calls=0;
        if(func_1515D480(count)!=arena+16 || bad || calls!=2) return 1;
        for(unsigned i=0;i<sizeof(arena);i++)
            if(arena[i]!=(i>=16 && i<16u+96u*count ? 0 : 0xA5)) return 2;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + ['-fno-builtin', src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    src = 'src/game/generated_18A8F0.c'
    dry = subprocess.run(['make', '-Bn', 'build/'+src+'.o'], cwd=GAME,
                         check=True, capture_output=True, text=True).stdout
    cc = next(line.split() for line in dry.splitlines() if 'ido5.3_recomp/cc ' in line)
    assert '-Wo,-loopunroll,0' in cc and cc[-1] == src and cc[-3] == '-o'
    obj = tmp / 'owner.o'
    subprocess.run(cc[:-2] + [obj.relative_to(GAME), src], cwd=GAME, check=True)
    text, symbols, refs = parse_object(obj)
    name = 'func_1515D480'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != name for row in csv.DictReader(stream))
    i = symbols[name]['value']
    assert symbols[name]['size'] == 84
    reloc = {k-i: v for k, v in refs.items() if i <= k < i+84}
    assert reloc == {40: [('R_MIPS_26', 'allocate_memory')], 56: [('R_MIPS_26', 'bzero')]}
    code = struct.pack('>21I', *bound_blob(text[i:i+84], reloc,
                                          {'allocate_memory': ALLOC, 'bzero': ZERO}))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert code == rom[0x18A930:0x18A930+84]
    guest(rom, code)
    source = (GAME / src).read_text()
    start = source.index('u8 *func_1515D480(s32 count) {')
    native(tmp, source[start:source.index('\n}', start)+2])
    print('21 exact words, 154 guest cases, 257 native cases at O0/O2/O3')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
