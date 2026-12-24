"""Verify the effect payload and its three direct call sites directly from unpatched IDO output."""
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
ENTRY = 0x150E8854
FACTORY = 0x15149130
COPY = 0x10022EC0


def guest(rom, code):
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    callers = (0x3DEF0, 0x3DF54, 0x3E7E8)
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert tuple(i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal) == callers
    sites = [0x15000000 + i - 0x2D4B0 for i in callers]
    for page in {x & ~4095 for x in [ENTRY, FACTORY, COPY, 0x200000, *sites]}:
        m.mem_map(page, 4096)
    m.mem_write(ENTRY, code)
    for offset, pc in zip(callers, sites):
        assert rom[offset:offset+8] == jal + bytes(4)
        m.mem_write(pc, rom[offset:offset+8])
        for result, phase in itertools.product((0, 0x200100), (0, 8)):
            top = 0x200E00 + phase
            frame = top - 56
            m.mem_write(frame, bytes([0xA5])*64)
            m.reg_write(UC_MIPS_REG_SP, top)
            m.emu_start(pc, FACTORY, count=32)
            assert m.reg_read(UC_MIPS_REG_PC) == FACTORY
            assert m.reg_read(UC_MIPS_REG_SP) == frame
            args = [m.reg_read(UC_MIPS_REG_A0+i) for i in range(4)]
            assert args == [300, 0xFFFFFFFF, 53, 0xFFFFFFFF]
            assert struct.unpack('>5I', m.mem_read(frame+16, 20)) == (0, 0, 4, 255, 1)
            assert m.mem_read(frame+48, 4) == struct.pack('>f', 10.)
            m.reg_write(UC_MIPS_REG_V0, result)
            if result:
                m.emu_start(m.reg_read(UC_MIPS_REG_RA), COPY, count=10)
                assert m.reg_read(UC_MIPS_REG_PC) == COPY
                assert [m.reg_read(UC_MIPS_REG_A0+i) for i in range(3)] == [result+40, frame+48, 4]
            m.emu_start(m.reg_read(UC_MIPS_REG_RA), pc+8, count=10)
            assert m.reg_read(UC_MIPS_REG_PC) == pc+8
            assert m.reg_read(UC_MIPS_REG_SP) == top


def native(tmp, selected):
    src = tmp / 'test.c'
    src.write_text(r"""
#include <ultra64.h>
static u8 record[64];
static int hit, calls, copies, bad;
void *func_15149130(s16 a,s8 b,s8 c,s8 d,u8 e,u8 f,s32 g,u8 h,s32 i) {
    ++calls;
    if (a!=300 || b!=-1 || c!=53 || d!=-1 || e || f || g!=4 || h!=255 || i!=1) bad=1;
    return hit ? record : 0;
}
static void *copy_payload(void *dst, const void *src, unsigned n) {
    ++copies;
    if (dst!=record+40 || n!=4) { bad=1; return dst; }
    for(unsigned j=0;j<n;j++) record[40+j]=((const u8 *)src)[j];
    return dst;
}
#define memcpy copy_payload
""" + selected + r"""
static int run(void) {
    float value=10.0f;
    for(hit=0;hit<2;hit++) {
        for(int i=0;i<64;i++) record[i]=0xA5;
        calls=copies=0;
        func_150E8854();
        if(bad || calls!=1 || copies!=hit) return 1;
        for(int i=0;i<64;i++)
            if(record[i]!=(hit && i>=40 && i<44 ? ((u8 *)&value)[i-40] : 0xA5)) return 2;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + [src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    source = (GAME / 'src/game/generated_113D60.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'effect')
    text, symbols, refs = parse_object(obj)
    name = 'func_150E8854'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(r['function'] != name for r in csv.DictReader(stream))
    i = symbols[name]['value']
    assert symbols[name]['size'] == 108
    reloc = {k-i: v for k, v in refs.items() if i <= k < i+108}
    assert reloc == {64: [('R_MIPS_26', 'func_15149130')], 84: [('R_MIPS_26', 'memcpy')]}
    code = struct.pack('>27I', *bound_blob(text[i:i+108], reloc,
                                          {'func_15149130': FACTORY, 'memcpy': COPY}))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert code == rom[0x115D04:0x115D04+108]
    guest(rom, code)
    native(tmp, body(source, name))
    print('27 exact words, 12 guest cases and three native profiles passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
