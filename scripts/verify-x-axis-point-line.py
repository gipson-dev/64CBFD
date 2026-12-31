"""Audit the X-axis point interpolator in the US owner, guest and SDK32 builds."""
from pathlib import Path
import csv
import itertools
import shlex
import struct
import subprocess as sp
import tempfile
from tools.pad_generated_object import parse_object, emit_padded_assembly
from tools.tests.test_game_owner_points_line_match import LineOracle, fixture, reference, PAIRS, GLOBAL, ACTOR, bits, initial, TABLE, UPDATE, screen
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_random_curve_record import START
from tools.tests.test_game_projected_packet_draw import native_command

def payload(obj):
    text, functions, relocations = parse_object(obj)
    start = functions[screen.FUNCTION]['value']
    stop = start + functions[screen.FUNCTION]['size']
    return (text[start:stop], {i - start: refs for i, refs in relocations.items() if start <= i < stop})

def check_guards(d, root, cmd, raw, diff):
    # The companion unit contributes the fixed-span literal to this owner.
    literal = d / 'literal.o'
    sp.run(cmd[:-2] + [literal, 'src/game/fixed_span_points.c'], cwd=root, check=True)
    obj = d / 'raw.o'
    original = obj.read_bytes()
    assert original.count(raw) == 1
    start = original.index(raw)

    def fit(path):
        return emit_padded_assembly(
            path, root / 'asm/1E0560.s', filename='generated_1E0560',
            word_patches_path=root / 'retail_word_patches.us.csv',
            rodata_symbol='D_800AA3B0', literal_objects=[('D_800AA3C8', literal)])

    fit(obj)
    for offset in diff:
        bad = bytearray(original)
        bad[start + offset + 3] ^= 1
        mutant = d / 'stale.o'
        mutant.write_bytes(bad)
        try:
            fit(mutant)
        except ValueError as exc:
            assert 'stale word patch' in str(exc) and f'+0x{offset:X}:' in str(exc), exc
        else:
            raise AssertionError(f'Accepted stale word at +0x{offset:X}')
    print(len(diff), 'stale guard words rejected')


def verify(d):
    root = Path('conker')
    unit = 'src/game/generated_1E0560.c'
    obj = 'build/' + unit + '.o'
    plan = sp.check_output(['make', '-Bn', obj], cwd=root, text=True)
    cmd = next((shlex.split(x) for x in plan.splitlines() if '/cc -c' in x and obj + '.compact ' in x))
    sp.run(cmd[:-2] + [d / 'raw.o', unit], cwd=root, check=True)
    raw, refs = payload(d / 'raw.o')
    a, b = payload(root / obj)
    assert len(raw) == len(a) == 176 and refs == b
    diff = [i for i in range(0, 176, 4) if raw[i:i + 4] != a[i:i + 4]]
    with (root / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == screen.FUNCTION]
    assert len(diff) == len(rows) == 24
    for row, i in zip(rows, diff):
        assert int(row['offset'], 0) == i and i not in refs
        assert int(row['expected'], 0) == int.from_bytes(raw[i:i + 4], 'big')
        assert int(row['replacement'], 0) == int.from_bytes(a[i:i + 4], 'big')
        assert row['omit'] == 'false' and (not row['insert_after'])
        assert row['expected_relocations'] == row['replacement_relocations'] == '-'
    assert refs == {0xC: [('R_MIPS_HI16', 'D_800AA3C4')], 0x20: [('R_MIPS_LO16', 'D_800AA3C4')]}
    check_guards(d, root, cmd, raw, diff)
    src = (root / unit).read_text()
    pos = src.index('s32 func_151B48DC(OwnerPoints3A7C *owner) {')
    w = src[pos:src.index('\n}', pos) + 2]
    image = list(bound_blob(raw, refs, dict(D_800AA3C4=GLOBAL)))
    retail = list(struct.unpack_from('>44I', (root / 'conker.us.bin').read_bytes(), screen.ROM))
    assert list(bound_blob(a, b, dict(D_800AA3C4=GLOBAL))) == retail
    touched = [set(), set()]

    def run(m, actor, phase):
        expected = reference(m, actor)
        models = [LineOracle(words, m, actor, phase, screen.ENTRY).run() for words in [retail, image]]
        for i, z in enumerate(models):
            assert z.memory == expected and z.r[2] == 1 and (not z.calls)
            touched[i].update(z.visits)
        assert len({tuple((e for e in z.events if e[0] == 'R')) for z in models}) == 1
        assert len({tuple(sorted((e for e in z.events if e[0] == 'W'))) for z in models}) == 1
    for flags, pair, phase in itertools.product(range(256), range(len(PAIRS)), (0, 8)):
        run(fixture(pair, flags), ACTOR, phase)
    for off, pair, phase in itertools.product((20, 32, 72, 76, 80, 84, 96, 100, 120), (1, 4, 10), (0, 8)):
        run(fixture(pair, actor=GLOBAL - off), GLOBAL - off, phase)
    for scale, pair in itertools.product((0, 0x80000000, bits(1), bits(-1), 1, 0x80000001, 0x7F800000, 0x7FC12345), (1, 4, 10)):
        run(fixture(pair, scale=scale), ACTOR, 0)
    assert [len(seen) for seen in touched] == [44, 44]
    print('paired', 512 * len(PAIRS) + 78, list(map(len, touched)))
    rom = (root / 'conker.us.bin').read_bytes()
    dispatch = list(struct.unpack_from('>81I', rom, 0x1E0634))
    assert struct.unpack_from('>I', rom, 0x2345C8)[0] == screen.ENTRY
    for flags, phase in itertools.product((0, 2, 4, 8, 12, 164), (0, 8)):
        m = fixture(flags=flags)
        m[ACTOR + 44] = m[ACTOR + 45] = 255
        m[ACTOR + 52] = 4
        initial.put(m, TABLE + 16, screen.ENTRY)
        models = [LineOracle(dispatch, m, phase=phase, entry=UPDATE, connected=dict(zip(range(screen.ENTRY, screen.ENTRY + 176, 4), words))).run() for words in (retail, image)]
        assert models[0].memory == models[1].memory
        for z in models:
            assert z.calls == ([] if flags & 12 else [(screen.ENTRY, ACTOR)])
    print('12 dispatch checks')
    # Native oracle adapted from tools/tests/test_game_owner_points_line_match.py.
    prefix = '''#include <cbfd_function_names.h>
#include "owner_points.h"

static u8 storage[0x400] __attribute__((aligned(16)));
static u8 expected[0x400] __attribute__((aligned(16)));
static f32 *scale;
#define D_800AA3C4 (*scale)
static u32 word(f32 value){union{f32 f;u32 u;} v;v.f=value;return v.u;}
static f32 number(u32 value){union{f32 f;u32 u;} v;v.u=value;return v.f;}
static int nanWord(u32 value){return (value&0x7FFFFFFF)>0x7F800000;}
static u32 add(u32 a,u32 b){volatile f32 v=number(a)+number(b);return word(v);}
static void reset(int flags,int seed,int alias,u32 a,u32 b,u32 factor){
    int i;OwnerPoints3A7C *owner=(OwnerPoints3A7C *)(storage+16);
    for(i=0;i<0x400;i++)storage[i]=(u8)(i*17+seed*13+0x35);
    *(u32 *)&owner->start.x=a;*(u32 *)&owner->end.x=b;owner->flags=(u8)flags;
    scale=(f32 *)(storage+16+(alias<0?0x300:alias));*(u32 *)scale=factor;
}
static void reference(void){
    int i,k;u32 a,b,d,step,x;volatile f32 difference,product;
    OwnerPoints3A7C *owner=(OwnerPoints3A7C *)(expected+16);
    for(k=0;k<0x400;k++)expected[k]=storage[k];
    a=*(u32 *)&owner->start.x;b=*(u32 *)&owner->end.x;
    difference=number(a)-number(b);d=word(difference)^0x80000000;
    *(u32 *)&owner->points[0].position.x=a;
    *(u32 *)&owner->points[0].position.y=0;*(u32 *)&owner->points[0].position.z=0;
    product=number(d)*number(*(u32 *)(expected+((u8 *)scale-storage)));step=word(product);
    x=add(a,step);
    for(i=1;i<10;i++){
        *(u32 *)&owner->points[i].position.x=x;
        *(u32 *)&owner->points[i].position.y=0;*(u32 *)&owner->points[i].position.z=0;
        x=add(x,step);
    }
    owner->flags&=~2;
}
static int check(int classify){
    int i,j;u32 a,b;
    for(i=0;i<0x400;i++){
        if(classify && i>=16+0x60 && i<16+0x138 && (i-16-0x48)%24<4){
            j=i&~3;a=*(u32 *)(storage+j);b=*(u32 *)(expected+j);
            if(nanWord(a)&&nanWord(b))continue;
        }
        if(storage[i]!=expected[i])return 1;
    }
    return 0;
}
'''
    body = '''
int f,seed,alias,a,b;OwnerPoints3A7C *owner=(OwnerPoints3A7C *)(storage+16);
static u32 patterns[]={0,0x80000000,1,0x80000001,0x007FFFFF,0x00800000,
0x3F800000,0xBF800000,0x7F7FFFFF,0xFF7FFFFF,0x7F800000,0xFF800000,0x7FC12345,0x7F812345};
static int offsets[]={0x14,0x20,0x48,0x4C,0x50,0x54,0x60,0x64,0x78};
if(sizeof(void *)!=4 || sizeof(*owner)!=0x138 || sizeof(owner->points[0])!=24 ||
 (u8 *)&owner->start-(u8 *)owner!=0x14 || (u8 *)&owner->end-(u8 *)owner!=0x20 ||
 (u8 *)&owner->points-(u8 *)owner!=0x48)return 1;
for(f=0;f<256;f++)for(seed=0;seed<32;seed++){
 reset(f,seed,-1,word((f32)seed*.25f-30.25f),word(100.125f-(f32)seed*.5f),0x3DCCCCCD);
 reference();if(func_151B48DC(owner)!=1 || check(0))return 2;
}
for(alias=0;alias<9;alias++)for(seed=0;seed<32;seed++){
 reset(255,seed,offsets[alias],word((f32)seed*.25f-30.25f),word(100.125f-(f32)seed*.5f),0x3DCCCCCD);
 reference();if(func_151B48DC(owner)!=1 || check(0))return 3;
}
for(a=0;a<14;a++)for(b=0;b<14;b++){
 reset(255,0,-1,patterns[a],patterns[b],0x3DCCCCCD);reference();
 if(func_151B48DC(owner)!=1 || check(1))return 4;
}
'''
    for profile in ('-O0', '-O2', '-O3'):
        for n, code in enumerate([w, w.replace('~2', '~4'), w.replace('i < 10', 'i < 9'), w.replace('-(start - end)', '(end - start)')]):
            c = d / 'native.c'
            c.write_text(prefix + code + '\nint run(void){\n' + body + '\nreturn 0;\n}\n' + START)
            flags = native_command(profile) + ['-I', 'conker/src/game', '-mstackrealign',
                                                '-fno-strict-aliasing', '-Wno-unused-function']
            sp.run([*flags, c, '-o', d / 'native'], check=True)
            rc = sp.run([d / 'native']).returncode
            print(profile, n, rc)
            assert rc in ((0,) if not n else (2, 3, 4))
if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as out:
        verify(Path(out))
