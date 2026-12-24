"""Verify the unguarded linked-state refresh and callback registration."""
import csv
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_linked_state_refresh_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
NAME = 'func_151A084C'


def verify(tmp):
    source = (GAME / 'src/game/generated_1CC440.c').read_text()
    selected = body(source, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != NAME for row in csv.DictReader(stream))
    owner, _ = compile_owner(ROOT, tmp, source, 'owner')
    header = '#include <ultra64.h>\n#include "structs.h"\n'
    header += source[source.rindex('typedef struct {', 0, source.index('} FourWord1CC440;')):
                     source.index('} FourWord1CC440;') + len('} FourWord1CC440;')]
    header += '\nu8 *func_1519F1C8(u8 *, u8);\nvoid func_151A0928(u8 *);\n'
    isolated, _ = compile_owner(ROOT, tmp, header + selected, 'selected-final')
    raw, refs = oracle.payload(owner, NAME)
    assert (raw, refs) == oracle.payload(isolated, NAME)
    assert refs == {112: [('R_MIPS_26', 'func_1519F1C8')], 172: [('R_MIPS_26', 'func_151A0928')]}
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert struct.pack('>55I', *bound_blob(raw, refs)) == rom[0x1CDCFC:0x1CDDD8]
    shutil.copyfile(GAME / 'build/conker.us.elf', tmp / 'before-conker_build_conker.us.elf')
    # The historical oracle applied two stack corrections. Require identity at all layouts.
    with patch.object(oracle, 'PATCHES', ()):
        guest = oracle.qualify(ROOT, tmp)
        callers = oracle.callers(ROOT, tmp)
    assert guest['covered_words'] == 54 and guest['cleanup_retained_equal_original']
    assert callers['parent_words_executed'] == 45 and callers['index'] == 11
    print('guest', guest['executions'], 'dispatcher', callers['executions'], flush=True)
    native(tmp, header + selected + '\n' + body(source, 'func_151A0928'))


def native(tmp, functions):
    src = tmp / 'native.c'
    src.write_text(functions + r"""
static u32 entry[32], state[32], other[32], actor[128];
static u8 *record=(u8 *)entry;
static int calls, change;
u8 *func_1519F1C8(u8 *p,u8 mode) {
    calls++;
    if(p!=(u8 *)state || mode!=record[44]) calls+=100;
    if(change&1) record[44]=mode==6 ? 7 : 6;
    if(change&2) entry[10]=(u32)other;
    return (u8 *)actor;
}
static int run(void) {
    for(int bits=0;bits<32;bits++) for(int mode=0;mode<256;mode++) {
        calls=0; change=bits>>3;
        entry[10]=(u32)state; record[44]=mode; record[13]=0x80; entry[3]&=65535;
        state[6]=(u32)actor; ((u8 *)state)[28]=5;
        actor[0]=bits&1; ((u8 *)actor)[59]=(bits&2)?5:4; actor[117]=bits&4;
        for(int i=22;i<26;i++) state[i]=other[i]=42;
        func_151A084C((struct260 *)entry);
        int valid=(bits&3)==3, refresh=valid && (bits&4), done=!valid || refresh;
        int first=refresh && (change&1) ? mode!=6 : mode==6;
        if(calls!=refresh || record[13]!=128+done || ((s16 *)entry)[7]!=-done) return 1;
        for(int i=22;i<26;i++) {
            u32 a=42,b=42;
            if(refresh && i==(first?22:24)) a=(u32)actor;
            if(done && i==(first?23:25)) {
                if(refresh && (change&2)) b=0; else a=0;
            }
            if(state[i]!=a || other[i]!=b) return 2;
        }
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'native'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '8192 native cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
