"""Compare both actor point emitters, retail callback and padded owner."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.tests import game_actor_point_flagged_15146bf8_oracle as oracle
from tools.tests import game_actor_point_flagged_15146bf8_caller as caller
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
from tools.tests import test_game_alternate_point_effect_match as alternate
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_15146BF8'
SECOND = 'func_15146D60'


def native(tmp, source):
    src = tmp / 'native.c'
    src.write_text(source[:source.index('void func_15142314')] + r"""
static u32 actor[208];
static s32 active, answer, amount, calls, bad;
static u8 expected, slot;
static f32 *point;
static HeightResult71820 *result;
f32 D_800A5720, D_800A5724, D_800A5728, D_800A572C;
s32 func_15146890(f32 *p, u8 *a, HeightResult71820 *r, u8 mode) {
    if(calls++ || a!=(u8 *)actor || mode!=expected) bad=1;
    point=p; result=r; r->metadata=42; p[0]=1.25f;
    *(f32 *)(a+64)=27.5f; D_800A5720=0.5f; D_800A5724=2.0f;
    D_800A5728=0.25f; D_800A572C=4.0f;
    return answer;
}
void func_15141F78(u8 actual,u8 *r,f32 scale,u8 tag,f32 *p,u8 mode) {
    if(calls++!=1 || actual!=slot || r!=(u8 *)result || p!=point || mode!=expected ||
       tag!=(slot==10 ? 110 : 55) || scale!=(f32)amount*(slot==10 ? 0.25f : 0.5f) || result->metadata!=42) bad=1;
    p[0]=-17.5f; result->metadata=99;
}
void func_15142180(u8 slot,f32 *p,s32 metadata,f32 width,f32 height) {
    if(calls++!=2 || slot!=2 || p!=point || p[0]!=-17.5f || metadata!=99 ||
       width!=1.0f || height!=1.0f) bad=1;
}
""" + body(source, NAME) + "\n" + body(source, SECOND) + r"""
static int run(void) {
    static const s32 values[]={-32768,0,114,115,32767};
    for(slot=10;slot<=12;slot++)
    for(int mode=0;mode<256;mode++) for(active=0;active<2;active++)
    for(answer=0;answer<2;answer++) for(int i=0;i<5;i++) {
        calls=0; amount=values[i]; expected=mode; actor[117]=active;
        *(f32 *)(actor+16)=0; D_800A5720=D_800A5724=D_800A5728=D_800A572C=0;
        if(slot==10) func_15146D60((u8 *)actor,0x12340000|mode,amount);
        else func_15146BF8((u8 *)actor,0x12340000|mode,amount,0x100+(slot==12));
        if(bad || calls!=active*(1+answer*(1+(slot!=10 && amount>=115)))) return 1;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '15360 native cases passed', flush=True)


def verify(tmp):
    source = (GAME / 'src/game/generated_173D40.c').read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] not in (NAME, SECOND) for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'owner')
    rom = (GAME / 'conker.us.bin').read_bytes()
    padded = GAME / 'build/src/game/generated_173D40.c.o'
    text, symbols, refs = parse_object(obj)
    for name, size in ((NAME, 360), (SECOND, 292)):
        start = symbols[name]['value']
        assert symbols[name]['size'] == size
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+size}
        raw = list(bound_blob(text[start:start+size], reloc))
        offset = int(name[5:], 16) - 0x15000000 + 0x2D4B0
        retail = list(struct.unpack_from('>%dI' % (size//4), rom, offset))
        assert raw == retail
        if name == NAME:
            state = dict(raw_words=tuple(raw), retail_words=tuple(retail), rom=rom)
        else:
            test = alternate.GameAlternatePointEffectMatchTests()
            test.rom, test.out, test.retail, test.words = rom, tmp, retail, raw
    native(tmp, source)
    test.test_02_all_mode_bytes_gate_return_signed_scale_tag_and_FCSR()
    test.test_03_private_homes_and_ordered_aliases()
    test.test_04_connected_original_point_interval_helper()
    test.test_05_original_dispatch_windows_and_retail_positive_count_route()
    for report in sorted(tmp.glob('*.json')):
        print(report.name, report.read_text()[:80], flush=True)
    # Use the production Make object in place of the historical guarded build.
    with patch.object(oracle.match, 'pad_both', return_value=(padded, None)):
        print(caller.run(state), flush=True)
        print(oracle.run(state), flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
