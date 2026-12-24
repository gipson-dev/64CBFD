"""Check moving-trail literal bindings, guest paths and SDK32 state transitions."""
import csv
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_moving_trail import MovingTrailTest, cases

C = ROOT / 'conker'
SOURCE = 'src/game/generated_124920.c'
NAME = 'func_150F78B4'
BASE = 'D_800A1B60'


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_124920.o' if private else C/'build'/(SOURCE+'.o')
    data, refs = payload(obj, NAME)
    assert syms[NAME] == 0x150F78B4 and syms[BASE] == 0x800A1B60
    assert len(data) == 1388 and rom[0x22E3BC:0x22E3C0] == struct.pack('>I', syms[NAME])
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        assert not any(row['function'] == NAME for row in csv.DictReader(ledger))
    constants = bytes.fromhex('3c6a0ea1 41051688 3eef1aa0 40cf684c 4096cbe4')
    start = elf_slot_offset(elf, syms[BASE]+100, 20)
    assert elf[start:start+20] == constants == rom[0x246684:0x246698]
    if private:
        raw = Path(str(obj)+'.compact')
        body, original = payload(raw, NAME)
        translated = {i: [(k, BASE if s == '.rodata' else s) for k, s in entries]
                      for i, entries in original.items()}
        assert body == data and list(translated.items()) == list(refs.items())
        assert sections(raw)['.rodata'][1][100:120] == constants
    offsets = [int.from_bytes(data[i+2:i+4], 'big') for i, rows in refs.items()
               if rows == [('R_MIPS_LO16', BASE)]]
    assert sorted(offsets) == list(range(100, 120, 4))
    assert sum(rows == [('R_MIPS_HI16', BASE)] for rows in refs.values()) == 5
    pairs = [i for i, rows in refs.items() if rows[0][1] == BASE]
    for low in range(0x7F8C, 0x7FA4, 4):
        address = 0x80400000 + low
        moved = bound_blob(data, refs, {**syms, BASE: address}, elf_order=True)
        for hi, lo in zip(pairs[::2], pairs[1::2]):
            assert refs[hi] == [('R_MIPS_HI16', BASE)] and refs[lo] == [('R_MIPS_LO16', BASE)]
            actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
            assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
    start = elf_slot_offset(elf, syms[NAME], len(data))
    words = bound_blob(data, refs, syms, elf_order=True)
    assert struct.pack('>347I', *words) == elf[start:start+1388] == rom[0x124D64:0x1252D0]
    # The guest suite reads the installed ELF. Verify its code and data first.
    if private:
        current = sections(C/'build/conker.us.elf')
        candidate = sections(private/'test.elf')
        assert current.keys() == candidate.keys()
        assert {k for k in current if current[k] != candidate[k]} <= {'.symtab', '.strtab'}
    assert len(list(cases())) == 768
    MovingTrailTest().test_motion()
    print('347 linked words, five literals and 768 guest cases passed', flush=True)


HARNESS = """
f32 D_800BE9A4 = 1;
OwnerEffectVector150F802C D_800A5480;
u8 D_800A4AA0[4];
static u32 actor[160], child[100];
static int kind, success, sounds, traces, hits, ends, samples, bad;

void *memcpy(void *dst, const void *src, size_t n) {
    for (size_t i=0;i<n;i++) ((u8 *)dst)[i]=((const u8 *)src)[i];
    return dst;
}
void func_1000F9D4(u16 id, s16 x, s16 y, s16 z) {
    sounds++;
    bad |= id!=9 || x!=10 || y!=4 || z!=-5;
}
void func_15081690(u8 *p, f32 x, f32 y, f32 z, f32 a, f32 b, f32 c, void *out,
                   f32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    traces++;
    ((ProjectileContact *)out)->target=0;
    ((ProjectileContact *)out)->kind=kind;
}
void func_151D4DAC(struct127 *t, struct127 *o, struct17 *p, struct17 *n,
                   ProjectileContact *h, s32 damage, struct17 *dir, u8 v, s32 d) {
    hits++;
    bad |= damage!=26 || h->kind!=kind;
}
void func_150F7F8C(struct17 *p, u8 v, s32 d) { ends++; }
void *func_1513D2F0(void *arg, s32 b, u8 c, u8 d, u8 e, u8 f, u8 g, s32 h,
                   s32 i, s32 j, u8 k, s32 l) {
    TrailRequest150F81BC *r=arg;
    bad |= r->kind!=0x7A || r->type!=0x4404 || r->position.unk0!=1+samples || j!=44;
    samples++;
    return success ? child : 0;
}
static int run(void) {
    int times[]={1,2,6}, distances[]={0,35,70,175};
    for(int n=0;n<768;n++) {
        int flags=n%8, sound=n/384;
        kind=1+(n/8)%2;
        success=(n/192)%2;
        float time=times[(n/16)%3]*0.5f, dt=time<1?time:1;
        int distance=distances[(n/48)%4], total=distance+70*dt;
        int count=(total-1)/70, contact=(flags&2)&&kind==2;
        int active=!contact && time>1;
        MovingTrail *t=(MovingTrail *)((u8 *)actor+368);
        TrailPayload150F81BC *p=(TrailPayload150F81BC *)((u8 *)child+272);
        float *pos=(float *)((u8 *)actor+56);
        sounds=traces=hits=ends=samples=bad=0;
        p->angle=0;
        actor[34]=sound?0x10009:0;
        pos[0]=10; pos[1]=4; pos[2]=-5; pos[3]=2; pos[4]=4; pos[5]=6;
        t->remaining=time; t->speed=70; t->flags=flags;
        t->distance=distance; t->age=5; t->ageStep=1;
        t->previous.unk0=1; t->step.unk0=1;
        if(func_150F78B4((u8 *)actor)!=active || bad || sounds!=sound ||
           traces!=!!(flags&2) || hits!=contact || ends!=(!active && (flags&1)) ||
           samples!=count || t->remaining!=(contact?time:time-1) ||
           t->distance!=total-70*count || t->age!=5+dt-count ||
           pos[0]!=10+2*dt || pos[1]!=4+4*dt || pos[2]!=-5+6*dt ||
           p->angle!=(success && count?4.712388992f:0)) return 1;
    }
    return 0;
}
__attribute__((noreturn)) void _start(void) {
    int result=run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(result):"memory");
    __builtin_unreachable();
}
"""


def native(tmp):
    source = (C/SOURCE).read_text()
    def part(begin, end):
        i = source.index(begin)
        return source[i:source.index(end, i)]
    head = part('#include <ultra64.h>', 'extern u8 D_800A1C40')
    head += part('#include "libc/string.h"', 'typedef struct {\n')
    head += 'extern OwnerEffectVector150F802C D_800A5480;\n'
    head += part('extern u8 D_800A4AA0', '/* Emit trail samples')
    head += 'extern f32 D_800BE9A4;\nvoid func_150F7F8C(struct17 *, u8, s32);\n'
    body = part('typedef struct {\n    u8 pad[56];', 'extern f32 D_800A1BC0')
    path, exe = tmp/'trail.c', tmp/'trail'
    for opt in ('-O0', '-O2', '-O3'):
        for limit in ('1.0f', '2.0f'):
            path.write_text(head + body.replace('count > 1.0f', 'count > '+limit) + HARNESS)
            subprocess.run(native_command(opt)+['-mstackrealign', '-fno-strict-aliasing', path,
                                                '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(limit == '2.0f')
    print('768 SDK32 cases and a threshold control passed at each optimization')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        native(Path(tmp))
