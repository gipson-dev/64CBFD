"""Compare the unguarded point emitter, retail callback and padded owner."""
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
from tools.tests import game_actor_point_emit_150bed4c_oracle as oracle
from tools.tests import game_actor_point_emit_150bed4c_caller as caller
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
NAME = 'func_150BED4C'


def native(tmp, source):
    src = tmp / 'native.c'
    src.write_text(source[:source.index('void func_15142314')] + r"""
static u32 actor[208];
static s32 active, answer, amount, calls, bad;
static u8 expected;
static f32 *point;
static HeightResult71820 *result;
f32 D_800A00D0, D_800A00D4, D_800A00D8;
s32 func_150BEC30(f32 *p, u8 *a, HeightResult71820 *r, u8 mode) {
    if(calls++ || a!=(u8 *)actor || mode!=expected) bad=1;
    point=p; result=r; r->metadata=42; p[0]=1.25f;
    *(f32 *)(a+64)=27.5f; D_800A00D0=0.5f; D_800A00D4=2.0f;
    return answer;
}
void func_15141F78(u8 slot,u8 *r,f32 scale,u8 tag,f32 *p,u8 mode) {
    if(calls++!=1 || slot!=11 || r!=(u8 *)result || p!=point || mode!=expected ||
       tag!=55 || scale!=((f32)amount*0.5f)*2.0f || result->metadata!=42) bad=1;
    p[0]=-17.5f; result->metadata=99;
}
void func_15142180(u8 slot,f32 *p,s32 metadata,f32 width,f32 height) {
    if(calls++!=2 || slot!=2 || p!=point || p[0]!=-17.5f || metadata!=99 ||
       width!=3.232f || height!=D_800A00D8) bad=1;
}
""" + body(source, NAME) + r"""
static int run(void) {
    static const s32 values[]={-32768,0,75,76,32767};
    D_800A00D8=2.436f;
    for(int mode=0;mode<256;mode++) for(active=0;active<2;active++)
    for(answer=0;answer<2;answer++) for(int i=0;i<5;i++) {
        calls=0; amount=values[i]; expected=mode; actor[117]=active;
        *(f32 *)(actor+16)=0; D_800A00D0=D_800A00D4=0;
        func_150BED4C((u8 *)actor,0x12340000|mode,amount);
        if(bad || calls!=active*(1+answer*(1+(amount>=76)))) return 1;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '5120 native cases passed', flush=True)


def verify(tmp):
    source = (GAME / 'src/game/generated_EBE60.c').read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != NAME for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'owner')
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert struct.unpack_from('>II', rom, 0x22EC04) == (oracle.ENTRY, 85)
    raw = oracle.words(obj)
    retail = struct.unpack_from('>89I', rom, 0xEC1FC)
    padded = GAME / 'build/src/game/generated_EBE60.c.o'
    assert raw == retail == oracle.words(padded)
    native(tmp, source)
    state = dict(raw_words=raw, retail_words=retail, rom=rom)
    # Use the actual Make object in place of the original guarded candidate build.
    with patch.object(oracle.match, 'pad_both', return_value=(padded, None)):
        checks = oracle.run(state)
        windows = caller.run(state)
        assert checks['cases'] == 16384 and checks['retail_words_visited'] == 89
        assert windows['cases'] == 320
        print(checks, windows, flush=True)

    class SlotProbe(oracle.Oracle):
        def hook(self, target):
            super().hook(target)
            if target == oracle.SELECT:
                oracle.put(self.memory, self.home-0x34, 0x45)
                oracle.put(self.memory, self.home-0x38, 0x46)

    for code in (raw, retail, oracle.words(padded)):
        model = SlotProbe(code, oracle.Case(amount=75)).run()
        assert [a[5] for t, a in model.calls if t == oracle.EMIT] == [0x45]


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
