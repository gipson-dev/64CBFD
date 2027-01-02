"""Verify motion ring literals, the sampler and ground emitter against the US build and SDK32."""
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


C = ROOT / 'conker'
UNITS = [
    ('motion_sampler', 0x151CD7BC, 246, 0x800AAFC8, 7),
    ('ground_emitter', 0x151CE6D0, 212, 0x800AAFFC, 3),
]


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_1FA770.o' if private else C/'build/src/game/generated_1FA770.c.o'
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    ring = ('motion_ring', 0x151CD674, 82, 0x800AAFC0, 2)
    for unit, entry, count, address, size in [ring, *UNITS]:
        name, base = f'func_{entry:08X}', f'D_{address:08X}'
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        pos = elf_slot_offset(elf, address, size*4)
        literals = elf[pos:pos+size*4]
        orig = 0x24FA88 + address - 0x800AAFC8
        assert literals == rom[orig:orig+size*4]
        if private:
            raw = Path(str(obj)+'.'+unit+'.compact')
            body, original = payload(raw, name)
            translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                          for i, rows in original.items()}
            assert body == data and list(translated.items()) == list(refs.items())
            assert sections(raw)['.rodata'][1][:size*4] == literals
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == size*2
        assert sorted(int.from_bytes(data[i+2:i+4], 'big') for i in pairs[1::2]) == list(range(0, size*4, 4))
        for address in range(0x80408000-size*4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and literal bindings verified')
    for addr, value in [(0x8008A23C+9*4, 0x151CD7BC), (0x8008A4E8+33*4, 0x151CE6D0)]:
        assert struct.unpack_from('>I', elf, elf_slot_offset(elf, addr, 4))[0] == value
    for addr, size in [(0x15147740, 400), (0x15149264, 180), (0x151D014C, 489*4)]:
        pos = elf_slot_offset(elf, addr, size)
        off = addr-0x15000000+0x2D4B0
        assert elf[pos:pos+size] == rom[off:off+size]
    return guest(elf, syms)


def guest(elf, syms):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn import mips_const as reg

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    for _, addr, count, _, _ in UNITS:
        at = elf_slot_offset(elf, addr, count*4)
        cpu.mem_write(addr, elf[at:at+count*4])
    for addr, size in [(0x800AAFC8, 28), (0x800AAFF0, 24)]:
        at = elf_slot_offset(elf, addr, size)
        cpu.mem_write(addr & 0xffffff, elf[at:at+size])
    actor, state, ring, sp, end = 0x100000, 0x101000, 0x102000, 0x180000, 0x190000
    angle, sine, draw, pick, bounds, height, emit = [syms[n] for n in (
        'func_15144B68', 'sinf', 'func_150ADA68', 'func_150ADA20', 'func_151432BC',
        'func_1504530C', 'func_1513D2F0')]

    def put(addr, fmt, *values):
        cpu.mem_write(addr, struct.pack('>'+fmt, *values))

    def read(addr, fmt):
        return struct.unpack('>'+fmt, cpu.mem_read(addr, struct.calcsize('>'+fmt)))

    def hook(m, pc, length, user):
        calls.append(pc)
        a, b, c, d = (m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        result = 0
        if pc in (angle, sine, draw):
            result = {angle: 0x3F000000, sine: 0x3E800000, draw: 0x3F400000}[pc]
        elif pc == bounds:
            put(b, 'f', 2)
            put(c, 'f', 3)
            put(d, 'f', 12)
            put(read(m.reg_read(reg.UC_MIPS_REG_SP)+16, 'I')[0], 'f', 7)
        elif pc == height:
            put(c, 'f', 4)
            result = (case+calls.count(height)) & 1
        elif pc == pick:
            result = 101
        elif pc == emit:
            assert (b, c, d) == (syms['D_800A4AA0'], 28, 0)
            assert read(a, 'BBHh') == (106, 0, 0x2203, 100)
            assert read(a+28, '3f') == (2, 4, 3) and read(a+68, 'B') == (155,)
            effects.append(read(a+40, 'I')[0])
            effects.append(read(a+52, 'I')[0])
        m.reg_write(reg.UC_MIPS_REG_V0, result)

    for pc in (angle, sine, draw, pick, bounds, height, emit):
        cpu.mem_write(pc, bytes.fromhex('03e00008' + ('44820000' if pc in (angle, sine, draw) else '00000000')))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def execute(entry):
        calls.clear()
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.emu_start(entry, end, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp

    rows, calls = [], []
    for case in range(256):
        dt = (case%4)*0.5
        put(0xBE9A4, 'f', dt)
        cpu.mem_write(actor, bytes(160))
        cpu.mem_write(state, bytes(80))
        cpu.mem_write(ring, bytes(28*5))
        put(actor+16, '3f', 3, 9, 12)
        put(actor+37, 'B', 5)
        put(actor+44, '3B', 4, 0, 4)
        put(actor+148, 'II', ring, state)
        put(state, '2f', 4, 8)
        put(state+36, '2f', 3, 8)
        put(state+60, '2f', 16380 if case & 32 else 10, (case//4)%8)
        execute(0x151CD7BC)
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
        assert calls == [angle]*3+[draw]+[sine]*3*(int((case//4)%8+0.273013*dt>1))
        count, first, last = read(actor+44, '3B')
        assert count == 4 and (first+count)%5 == last
        row = [first, last, *read(state+24, '3I'), *read(state+52, '4I')]
        for i in range(5):
            row.extend(read(ring+28*i, '5Ih2xI'))
        cpu.mem_write(actor, bytes(100))
        put(0x82FA0, 'i', 1)
        put(state+2, 'h', 1 if case & 64 else 4)
        put(actor+40, 'IffI', ring, 100000 if case & 128 else 0, (case//4)%8, state)
        effects = []
        execute(0x151CE6D0)
        assert calls[0] == draw
        if not case & 64:
            assert calls == [draw]
        assert len(effects) <= 8
        row.extend((read(actor+48, 'I')[0], calls.count(draw), calls.count(height), calls.count(emit)))
        rows.append(row + effects + [0]*(8-len(effects)))
    return rows


HARNESS = """
f32 D_800BE9A4, D_800AAFF0=5624, D_800AAFF4=3973, D_800AAFF8=1e-10f;
s32 D_80082FA0=1, D_800A4AA0;
static int idx, draws, queries, emissions, bad;
static u32 values[8];
static u32 bits(f32 x) { union { f32 f; u32 u; } b={x}; return b.u; }
f32 func_15144B68(f32 a) { return 0.5f; }
f32 sinf(f32 a) { return 0.25f; }
f32 func_150ADA68(void) { draws++; return 0.75f; }
s32 func_150ADA20(void) { return 101; }
void func_151432BC(TrailBounds151432BC *b,f32 *x,f32 *z,f32 *top,f32 *y) {
    *x=2; *z=3; *top=12; *y=7;
}
s32 func_1504530C(f32 *p,f32 top,HeightResult71820 *result) {
    result->height=4;
    return (idx+(++queries))&1;
}
void *func_1513D2F0(void *p,s32 table,u8 c,u8 d,u8 e,u8 f,u8 g,s32 h,s32 i,s32 j,u8 k,s32 l) {
    GroundEffect151CE6D0 *effect=p;
    if (effect->type!=106 || effect->intensity!=155 || effect->position[1]!=4 ||
        emissions>=4 || table!=(s32)&D_800A4AA0 || c!=28) { bad=1; return 0; }
    values[2*emissions]=bits(effect->field28);
    values[2*emissions+1]=bits(effect->field34);
    emissions++;
    return 0;
}
static int run(void) {
    for (idx=0; idx<256; idx++) {
        MotionSample151CD7BC samples[5]={0};
        MotionState151CD7BC state={0};
        MotionOwner151CD7BC actor={0};
        GroundEmitterRecord151CE6D0 record={0};
        GroundEmitterGate151CE6D0 gate={0};
        TrailBounds151432BC bounds={0};
        const u32 *next=expected[idx];
        D_800BE9A4=(idx%4)*0.5f;
        actor.samples=samples; actor.state=&state;
        actor.x=3; actor.y=9; actor.z=12;
        actor.count=4; actor.end=4; actor.capacity=5;
        state.radiusX=4; state.radiusZ=8;
        state.baseWidth=3; state.amplitude=8;
        state.cycle=(idx&32)?16380:10; state.pending=(idx/4)%8;
        if(func_151CD7BC((u8 *)&actor)!=1 || actor.count!=4) return 1;
#define CHECK(v) do { if ((u32)(v)!=*next++) return 1; } while(0)
        CHECK(actor.first); CHECK(actor.end);
        CHECK(bits(state.position.x)); CHECK(bits(state.position.z)); CHECK(bits(state.elapsed));
        CHECK(bits(state.width)); CHECK(bits(state.previous)); CHECK(bits(state.cycle)); CHECK(bits(state.pending));
        for(int i=0;i<5;i++) {
            MotionSample151CD7BC *s=&samples[i];
            CHECK(bits(s->x)); CHECK(bits(s->y)); CHECK(bits(s->z)); CHECK(bits(s->velocity));
            CHECK(bits(s->width)); CHECK(s->alpha); CHECK(bits(s->cycle));
        }
        draws=queries=emissions=0;
        gate.visibleViews=idx&64?1:4;
        record.emitter.gate=&gate; record.emitter.bounds=&bounds;
        record.emitter.rate=idx&128?100000:0; record.emitter.accumulator=(idx/4)%8;
        func_151CE6D0(&record.header);
        CHECK(bits(record.emitter.accumulator)); CHECK(draws); CHECK(queries); CHECK(emissions);
        for(int i=0;i<emissions*2;i++) CHECK(values[i]);
        if(bad) return 1;
    }
    return 0;
}
__attribute__((noreturn)) void _start(void) {
    int result=run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(result):"memory");
    __builtin_unreachable();
}
"""


def native(tmp, rows, private=None):
    folder = private or C/'src/game'
    source = '\n'.join((folder/(name+'.c')).read_text() for name, *_ in UNITS)
    assert len(rows) == 256 and all(len(r) == 56 for r in rows)
    expected = 'static const u32 expected[][56]={\n' + ',\n'.join(
        '{'+','.join(hex(x) for x in row)+'}' for row in rows) + '};\n'
    path, exe = tmp/'callbacks.c', tmp/'callbacks'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new in (('0.273013f', '0.273013f'), ('0.273013f', '0.21f'), ('409.0f', '410.0f')):
            assert old in source
            path.write_text(source.replace(old, new) + expected + HARNESS)
            flags = ['-I', private] if private else []
            subprocess.run(native_command(opt)+flags+['-mstackrealign', path, '-o', exe],
                           cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(old != new), (opt, old, new)
    print('256 paired SDK32 cases and two negative controls passed at each optimization')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        native(Path(tmp), verify())
