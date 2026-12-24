"""Verify unguarded adjacent load, cleanup and cache acquisition in two owners."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_RA,
                                UC_MIPS_REG_SP, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import test_game_record_cleanup_match as cleanup
from tools.tests import test_game_resource_cache_acquire_match as cache
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'


def adjacent(rom, words):
    entry, loader, site = 0x15183974, 0x15183ACC, 0x1518371C
    table = 0xDDE80  # Physical address of the KSEG0 record table.
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    for page in (0x15183000, 0xDD000, 0x200000):
        m.mem_map(page, 4096)
    m.mem_write(entry, struct.pack('>31I', *words))
    m.mem_write(site, rom[0x1B0BCC:0x1B0BD4])
    for index, first, second, change, phase in itertools.product(
            range(10), (0, 1), (0, 1), (0, 1, 2), (0, 8)):
        rows = bytearray(220)
        def put(i, field, value):
            struct.pack_into('>I', rows, 20*i+4*field, value)
        put(index, 0, first)
        put(index+1, 0, second)
        put(index, 3, 11)
        put(index+1, 3, 22)
        m.mem_write(table, bytes(rows))
        top = 0x200800+phase
        m.reg_write(UC_MIPS_REG_SP, top)
        m.reg_write(UC_MIPS_REG_A0, index)
        m.reg_write(UC_MIPS_REG_RA, site+8)
        pc = site if index == 8 else entry
        for i in (index, index+1):
            if struct.unpack_from('>I', rows, 20*i)[0]:
                continue
            m.emu_start(pc, loader, count=40)
            assert m.reg_read(UC_MIPS_REG_PC) == loader and m.reg_read(UC_MIPS_REG_A0) == i
            assert m.mem_read(table, len(rows)) == rows
            put(i, 0, 1)
            put(index, 3, 100+i)
            if i == index and change:
                put(index+1, 0, change-1)
            m.mem_write(table, bytes(rows))
            if i != index:
                put(i, 3, 100+i)
            m.reg_write(UC_MIPS_REG_V0, 0xDEADBEEF)
            pc = m.reg_read(UC_MIPS_REG_RA)
        m.emu_start(pc, site+8, count=40)
        assert m.reg_read(UC_MIPS_REG_PC) == site+8 and m.reg_read(UC_MIPS_REG_SP) == top
        assert m.mem_read(table, len(rows)) == rows


def native(tmp, functions):
    src = tmp / 'records.c'
    src.write_text(r"""
#include <ultra64.h>
typedef struct {s32 words[5];} Record15183974;
static Record15183974 D_800DDE80[11];
static u32 D_800DDF78[11];
#define D_800DDF20 D_800DDE80[8].words[0]
#define D_800DDF98 D_800DDF78[8]
static s8 D_800DDF70, D_800DDF71;
static u8 D_800DF7D0[485];
static s16 *D_800DF9B8[485];
static s32 *D_800E0148[485];
static int calls, bad, kind, success, shared, freed, released;
static s32 header[2];
static void func_15183ACC(s32 i) {
    calls++;
    D_800DDE80[i].words[0]=1;
    if(i==9) D_800DDE80[8].words[3]=27;
}
static void func_1510D630(s16 *p) {if(p!=(s16 *)header) bad=1; released++;}
static void func_10004074(void *p) {
    if(p!=header && p!=&shared) bad=1;
    freed++;
}
static void *func_1502B6BC(s32 *a,s32 b,s32 *c,s32 d,s32 e,s32 f) {
    if(calls++ || a || b || c || d!=2 || e!=9 || f!=kind) bad=1;
    return success ? header : NULL;
}
static void func_1510CE60(void *p,int a,int b,int c,s32 *out) {
    if(calls++!=1 || p!=header || a || b!=1 || c!=62 || out!=(s32 *)&D_800DF9B8[kind]) bad=1;
    header[0]=(s32)&shared;
}
static void func_15168E54(void *p,void *r) {
    if(calls++!=2 || p!=&shared || r!=header) bad=1;
}
""" + functions + r"""
static int run(void) {
    for(int bits=0;bits<4;bits++) {
        calls=0;
        D_800DDE80[8].words[0]=bits&1; D_800DDE80[9].words[0]=bits&2;
        D_800DDE80[9].words[3]=0;
        func_15183974(8);
        if(calls!=(!(bits&1)+!(bits&2)) || D_800DDE80[9].words[3]!=((bits&2)?0:27)) return 1;
    }
    for(int i=0;i<11;i++) for(int bits=0;bits<16;bits++) {
        released=freed=0;
        D_800DDF70=(bits&1)?-2:0; D_800DDF71=(bits&2)?-2:0;
        D_800DDF20=(s32)&shared; D_800DDF98=99;
        D_800DDE80[i].words[0]=(bits&4)?(s32)header:0;
        D_800DDE80[i].words[4]=(bits&8)?(s32)header:0;
        D_800DDF78[i]=55;
        func_15183C28(i);
        int drop=(bits&4) && (i!=8 || (bits&2));
        if(released!=!!(bits&8) || D_800DDE80[i].words[4] || bad) return 2;
        if(freed!=drop+(i==9 && (bits&1))) return 3;
        if(D_800DDF78[i]!=(drop?0:55)) return 4;
        if(i==9 && (bits&1) && (D_800DDF20 || D_800DDF98)) return 5;
    }
    for(kind=0;kind<485;kind++) for(int n=0;n<256;n++) for(success=0;success<2;success++) {
        calls=0; header[0]=(s32)header;
        D_800DF7D0[kind]=n; D_800E0148[kind]=n?header:NULL;
        s32 answer=func_1518C900(kind);
        if(bad || calls!=(n?0:success?3:1)) return 6;
        if(answer!=(n?(s32)header:success?(s32)&shared:0)) return 7;
        if(D_800DF7D0[kind]!=(n==255?255:n+!!(n||success))) return 8;
        if(D_800E0148[kind]!=((n||success)?header:NULL)) return 9;
    }
    return 0;
}
""" + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)'))
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, 'native checks passed', flush=True)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {r['function'] for r in csv.DictReader(stream)}
    functions = []
    images = {}
    for unit, targets in [('1B0740', [(0x15183974, 31), (0x15183C28, 64)]),
                          ('1B9DB0', [(0x1518C900, 65)])]:
        source = (GAME / ('src/game/generated_'+unit+'.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, 'check'+unit)
        text, symbols, refs = parse_object(obj)
        for entry, count in targets:
            name = f'func_{entry:08X}'
            assert name not in guards and symbols[name]['size'] == count*4
            i = symbols[name]['value']
            relocs = {k-i: v for k, v in refs.items() if i <= k < i+4*count}
            words = list(bound_blob(text[i:i+4*count], relocs))
            retail = list(struct.unpack_from(f'>{count}I', rom, entry-0x15000000+0x2D4B0))
            assert words == retail
            images[entry] = words, retail
            functions.append(body(source, name))
    adjacent(rom, images[0x15183974][0])
    native(tmp, '\n'.join(functions))
    release = cleanup.RecordCleanupTests()
    release.rom, release.receipt = rom, {}
    release.raw, release.truth = images[0x15183C28]
    release.words = release.raw
    release.test_02_guest_shared_aliases_live_gates_and_raw_C()
    release.test_03_original_caller_loop_and_resource_list()
    print('cleanup', release.receipt['guest']['cases'], flush=True)
    acquire = cache.ResourceCacheAcquireTests()
    acquire.rom, acquire.out = rom, tmp
    acquire.natural, acquire.retail = images[0x1518C900]
    acquire.test_02_lazy_loading_saturation_helper_mutations_and_all_words()
    acquire.test_05_fault_boundaries_and_all_six_original_call_sites()
    print('all three routines passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
