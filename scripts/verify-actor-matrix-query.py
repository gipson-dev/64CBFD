"""Check the shared transform ABI and the direct actor matrix query match."""
from pathlib import Path
import csv
import re
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_owner_position_request_match as request
from tools.tests import game_ring_emitter_151a37c0_oracle as ring
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
FN = 'func_151A4E34'

DRIVER = r"""
static u32 actor[128], owner[32], matrices[4096], input[8];
static f32 result[3], *expected;
static u8 *selected;
static int calls, sent, bad;
f32 D_800BE9A4 = 1.0f;
s32 func_150ADA20(void) { return 0; }
void func_15143134(f32 *point, f32 *output, u8 *matrix) {
    calls++;
    if (point != expected || matrix != selected || (result != output && expected == (f32 *)(input+2))) bad = 1;
    output[0] = 2.0f; output[1] = -3.0f; output[2] = 4.0f;
}
void func_15153634(void *data, u8 alpha, u8 channel, u8 context) {
    AttachedEmissionDescriptor151A4A38 *p = data;
    sent++;
    if (p->position.x != 2 || p->position.y != -3 || p->position.z != 4 ||
        alpha != 255 || channel != 19 || context != 27) bad = 1;
}
s32 func_151A4E34(u8 *, void *);
void func_151A4A38(u8 *);
static int run(void) {
    u8 *a = (u8 *)actor, *o = (u8 *)owner, *q = (u8 *)input;
    AttachedEmissionPayload151A4A38 *state = (void *)(o + 0x28);
    actor[0] = 1;
    *(u8 **)q = state->source = a;
    o[1] = 27; o[12] = 19;
    for (int i = 0; i < 256; i++) for (int gate = 0; gate < 4; gate++) {
        int ok = gate >= 2;
        *(u8 **)(a + 0x1D4) = gate ? (u8 *)matrices : NULL;
        a[0x74] = gate == 1 ? 0xAF : gate == 2 ? 0xFE : 0;
        selected = (u8 *)matrices + 64*i;
        q[5] = state->matrixIndex = i;
        expected = (f32 *)(q+8);
        result[0] = 42;
        calls = sent = 0;
        if (func_151A4E34(q,result) != ok || calls != ok || bad || sent ||
            result[0] != (ok ? 2 : 42)) return 1;
        expected = state->point;
        calls = 0;
        state->rate = 1.5f; state->accumulator = 0;
        func_151A4A38(o);
        if (bad || sent != ok || calls != ok || state->accumulator != (ok ? .5f : 0)) return 2;
    }
    return 0;
}
"""


def native(tmp, source):
    first = source.index('typedef struct {\n    u8 *source;\n    u8 identity, reserved05[3];')
    stop, end = function_span(source, 'func_151A4A38')
    head = ('#include <ultra64.h>\ntypedef struct { f32 x, y, z; } RingPosition151A361C;\n'
            's32 func_150ADA20(void);\n' + source[first:stop])
    prototype = 'void func_15143134(f32 *, f32 *, u8 *);'
    assert prototype in source
    assert 'void func_15143134(f32 *point, f32 *output, u8 *matrix)' in (GAME / 'src/game_16EE20.c').read_text()
    query = source.index('typedef u8 MatrixBytes1D0840[];')
    _, last = function_span(source, FN)
    code = head + prototype + '\n' + source[stop:end] + '\n' + source[query:last]
    driver, unit, exe = tmp / 'driver.c', tmp / 'target.c', tmp / 'matrix'
    driver.write_text(head + DRIVER + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)'))
    for old, new in (('', ''), ('arg0[5] << 6', 'arg0[5] << 5'),
                     ('state->matrixIndex << 6', 'state->matrixIndex << 5')):
        assert old in code
        unit.write_text(code.replace(old, new) if old else code)
        for opt in (('-O2',) if old else ('-O0', '-O2', '-O3')):
            flags = native_command(opt) + ['-flto', '-Werror=lto-type-mismatch', '-fno-strict-aliasing']
            subprocess.run([*flags, unit, driver, '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == (0 if not old else 1 if old.startswith('arg') else 2)
    print('1024 matrix cases per profile for both functions and two stride controls passed', flush=True)


def verify(tmp, source, guards):
    with guards.open() as stream:
        assert all(row[1] != FN for row in csv.reader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, FN)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}

    def slot(address, count):
        pos = elf_slot_offset(elf, address, count*4)
        offset = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+count*4] == rom[offset:offset+count*4]
        return list(struct.unpack_from(f'>{count}I', elf, pos))

    raw = list(bound_blob(*payload(obj, FN), symbols))
    assert raw == slot(ring.QUERY, 26)
    assert len(slot(0x151A4A38, 170)) == 170
    instruction = struct.pack('>I', 0x0C000000 | ((ring.QUERY >> 2) & 0x3ffffff))
    sites = [m.start() + 0x15000000 - 0x2D4B0 for m in re.finditer(re.escape(instruction), rom) if m.start() % 4 == 0]
    assert sites == [0x151A3570, 0x151A3850, 0x151A389C], sites
    native(tmp, source)
    case = request.OwnerPositionRequestTests()
    case.rom, case.receipts = rom, {}
    name = 'func_151A3504'
    case.images = [slot(0x151A3504, 70), list(bound_blob(*payload(obj, name), symbols)),
                   list(struct.unpack_from('>70I', rom, 0x1D09B4))]
    case.test_04_original_query_copy_and_factory()
    print(case.receipts, flush=True)
    helpers = ring.helpers()
    helpers.update({ring.QUERY + 4*i: w for i, w in enumerate(raw)})
    parent = slot(ring.ENTRY, 265)
    cases = [c for c in ring.cases() if c.alias == 0 and (c.hit == 1 or not c.qeffects)][::17]
    visited = set()
    with patch.object(ring, 'helpers', return_value=helpers):
        for c in cases:
            visited.update(ring.check(parent, c, True).visits)
    assert set(sites[1:]) <= visited
    print(len(cases), 'connected ring cases including both query sites')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game/generated_1D0840.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
