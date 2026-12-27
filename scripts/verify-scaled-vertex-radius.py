"""Verify scaled vertex bounds, counter updates and the scene loader call site."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_scaled_vertex_radius_15004aac_oracle as guest
from tools.tests import game_scaled_vertex_radius_15004aac_callers as caller
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game_30E90.c'
SLOTS = {0x15004AAC: 81}


def cases():
    yield from guest.cases()
    for point in [(-32768, 32767, 0), (32767, 0, -1), (1, 1, 1), (120, -35, 4)]:
        for scale in [(0.25, 0.25, 0.25), (1., 1., 1.)]:
            yield guest.Case((point, (0, 0, 0)), scale, 0, 0, 1)


def exercise(words):
    rom = (GAME / 'conker.us.bin').read_bytes()
    window = struct.unpack_from('>3I', rom, 0x31660)
    assert window == (0x02002025, 0x0D4012AB, 0x8FA5004C)
    refs = [4*i for i, (word,) in enumerate(struct.iter_unpack('>I', rom))
            if word in (window[1], guest.ENTRY)]
    assert refs == [0x31664]
    seen = set()
    for case in cases():
        model = guest.Oracle(words, case)
        model.run()
        assert guest.public(model.memory) == guest.public(guest.reference(case, model.initial))
        assert model.r[16:24] == model.before[16:24] and model.r[28:] == model.before[28:]
        assert model.f[20:] == model.before_f[20:]
        seen.update(model.visits)

        m = caller.Caller(words, case)
        m.r[16] = guest.RECORD
        caller.put(m.memory, guest.STACK + 0x4C, 0xABCDEF12)
        expected = guest.reference(case, dict(m.memory))
        code = dict(zip(range(caller.START, caller.END, 4), window))
        code.update({guest.ENTRY + 4*i: w for i, w in enumerate(words)})
        code[caller.END] = 0
        m.code = caller.WindowCode(code, m)
        m.code.ends = (caller.END,)
        m.entry = caller.START
        try:
            m.run()
        except caller.WindowBoundary:
            pass
        else:
            raise AssertionError('missing caller return')
        assert m.args == (guest.RECORD, 0xABCDEF12) and m.r[31] == caller.END
        assert caller.END in m.visits and guest.public(m.memory) == guest.public(expected)
    assert all(guest.ENTRY + 4*i in seen for i in range(81))


def native_rows():
    for case in cases():
        expected = guest.reference(case, guest.fixture(case))
        fields = [guest.RECORD + 0x50, guest.RECORD + 0x52] + [guest.COUNTERS + 2*i for i in range(3)]
        values = [guest.read(expected, p, 2) for p in fields]
        vertices = ','.join('{%d,%d,%d,{0}}' % v for v in case.vertices) or '{0,0,0,{0}}'
        args = [len(case.vertices), *case.scales, case.radius, case.maximum, case.seed, *values]
        yield '{{' + vertices + '},' + ','.join(map(str, args)) + '},'


HARNESS = """
u16 D_800BE2A0, D_800BE2A2, D_800BE2A4;
f32 sqrtf(f32 x) { __asm__("sqrtss %1,%0":"=x"(x):"x"(x)); return x; }
typedef struct {
    BoundsVertex vertices[3];
    u16 count;
    f32 sx, sy, sz;
    u16 radius, maximum, wrap, r, m, small, first, fits;
} Case;
static Case inputs[] = {
ROWS
};
static int run(void) {
    for (unsigned i = 0; i < sizeof(inputs)/sizeof(Case); i++) {
        Case *c = &inputs[i];
        BoundsRecord b = {0};
        b.vertices = c->vertices;
        b.count = c->count;
        b.sx = c->sx;
        b.sy = c->sy;
        b.sz = c->sz;
        b.radius = c->radius;
        b.maximum = c->maximum;
        D_800BE2A0 = c->wrap ? 65535 : 17;
        D_800BE2A2 = c->wrap ? 65535 : 18;
        D_800BE2A4 = c->wrap ? 65535 : 19;
        func_15004AAC(&b, 0x12345678);
        if (b.radius != c->r || b.maximum != c->m || D_800BE2A0 != c->small ||
            D_800BE2A2 != c->first || D_800BE2A4 != c->fits) return 1;
    }
    return 0;
}
void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(status):"memory");
    __builtin_unreachable();
}
"""


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        names = {f'func_{addr:X}' for addr in SLOTS}
        assert names.isdisjoint(r['function'] for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    for addr, count in SLOTS.items():
        name = f'func_{addr:X}'
        code, refs = payload(raw, name)
        assert len(code) == 4 * count and len(refs) == 6
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        exercise(words)
    test = tmp / 'bounds.c'
    text = source.read_text()
    types = text[:text.index('typedef struct { u8 reserved[0x72]')]
    body = text[text.index('#define BOUNDS_SQUARE'):text.index('#undef BOUNDS_SQUARE')]
    harness = types + 'f32 sqrtf(f32);\n' + body + HARNESS.replace('ROWS', '\n'.join(native_rows()))
    for opt in ('-O0', '-O2', '-O3'):
        test.write_text(harness)
        exe = tmp / 'bounds'
        cmd = [*native_command(opt), '-mstackrealign', '-fno-builtin', '-fno-strict-aliasing', test, '-o', exe]
        subprocess.run(cmd, cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    for before, after in [('record->sz', 'record->sx'), ('||', '&&'), ('D_800BE2A2++', 'D_800BE2A2 += 2')]:
        assert before in body
        test.write_text(harness.replace(body, body.replace(before, after)))
        subprocess.run(cmd, cwd=GAME.parent, check=True)
        assert subprocess.run([exe]).returncode == 1
    print('81 direct words, 6 relocations,', len(list(cases())), 'cases per guest, caller and native profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
