"""Verify the compiler-only distance calculation and its record lookup."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_record_actor_distance_match as distance
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game/generated_1A5440.c'
SLOTS = {0x15178C9C: 66}


def exercise(words):
    rom = (GAME / 'conker.us.bin').read_bytes()
    jal = 0x0C000000 | ((0x15178C9C >> 2) & 0x03FFFFFF)
    targets = [(i*4, w) for i, (w,) in enumerate(struct.iter_unpack('>I', rom))
               if w in (jal, 0x15178C9C)]
    assert targets == [(0xCB3A4, jal)]
    caller = (GAME / 'src/game_CB1C0.c').read_text()
    assert 'return func_15178C9C(arg0 & 0xff, func_15084000(((struct215 *)packet)->unk8 & mask));' in caller
    cases = list(distance.cases())
    for x in (46340, 65536, -65536, 65537):
        cases.append(dict(cases[1], record=(0, 0, 0), actor=(x, 3, 4)))
    seen = set()
    for case in cases:
        for phase in (0, 8):
            model = distance.RecordActorDistanceOracle(
                words, distance.fixture(case), case, phase).run()
            assert model.r[2] == distance.reference(case)
            assert model.calls == [(distance.LOOKUP, (case['record_id'],))]
            seen.update(model.visits)
    assert all(0x15178C9C + i*4 in seen for i in range(66))


HARNESS = """
u8 *D_800DCF38;
DistanceActor15178C9C D_800CC2D0[26];
static u32 nodes[2][16];

f32 sqrtf(f32 value) {
    f32 result;
    __asm__("sqrtss %1,%0" : "=x"(result) : "x"(value));
    return result;
}

static int run(void) {
    static const s32 x[] = {0, 12, -12, 46340, 65536, -65536, 65537};
    static const s32 want[] = {5, 13, 13, 46340, 5, 5, 362};
    u8 *first = (u8 *)nodes[0], *second = (u8 *)nodes[1];
    nodes[0][2] = (u32)second;
    nodes[1][6] = 20;
    nodes[1][7] = -15;
    nodes[1][8] = 40;
    for (int id = 0; id < 256; id++) {
        int actor = id % 26;
        first[0x34] = (u8)(id+1);
        second[0x34] = id;
        D_800DCF38 = NULL;
        if (func_15178C9C(id, actor) != 1) return 1;
        D_800DCF38 = first;
        if (func_15178C9C((u8)(id+2), actor) != 1) return 2;
        D_800CC2D0[actor].positionY = -18.75f;
        D_800CC2D0[actor].positionZ = 44.75f;
        for (int i = 0; i < 7; i++) {
            D_800CC2D0[actor].positionX = 20 + x[i] + (x[i] < 0 ? -0.5f : 0.5f);
            if (func_15178C9C(id, actor) != want[i]) return 3;
        }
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
        assert len(code) == 4 * count and len(refs) == 3
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        exercise(words)
    test = tmp / 'distance.c'
    text = source.read_text()
    types = text[:text.index('extern u8 *D_800DCF38;')]
    lookup = text[text.index('s32 func_15178B98(u8 arg0) {'):text.index('void func_15178BE4(', text.index('s32 func_15178B98(u8 arg0) {'))]
    start = text.index('s32 func_15178C9C(u8 recordId')
    body = text[start:text.index('\n}', start)+2]
    harness = types + HARNESS.replace('static int run', lookup + body + '\nstatic int run')
    for opt in ('-O0', '-O2', '-O3'):
        test.write_text(harness)
        exe = tmp / 'distance'
        cmd = [*native_command(opt), '-mstackrealign', '-fno-strict-aliasing', test, '-o', exe]
        subprocess.run(cmd, cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    for before, after, expected in [('deltaZ *= deltaZ;', 'deltaZ = 0;', 3),
                                    ('return 1;', 'return 0;', 1)]:
        assert before in body
        test.write_text(harness.replace(body, body.replace(before, after)))
        subprocess.run(cmd, cwd=GAME.parent, check=True)
        assert subprocess.run([exe]).returncode == expected
    print('66 words, 3 relocations, 248 guest cases and 2304 native queries per profile passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
