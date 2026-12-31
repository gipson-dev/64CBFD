"""Verify queue dispatch through the original sequence, insert and router code."""
from pathlib import Path
import csv
import itertools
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
from tools.tests import game_sequence_event_dispatch_150242f8_match_model as sequence
from tools.tests import game_queued_event_router_1502a8a0_match_connected as router
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
FN = 'func_15024130'

DRIVER = r"""
_Static_assert(sizeof(Struct15024130) == 12, "stride");
static Struct15024130 banks[2][256];
Struct15024130 *D_800C3D50;
static s32 calls, failed, context, alternate;
void func_15024130(s32, s32);
void func_1502A8A0(s32 value, s32 channel, s32 parameter, s32 priority, s32 group) {
    int i = calls++;
    int bank = alternate & i;
    if (value != bank*256+i || channel != (255-i) ||
        parameter != 65535-i-bank || priority != -1-i || group != context) failed = 1;
    if (alternate) D_800C3D50 = banks[bank^1];
}
static int run(void) {
    for (int b=0; b<2; b++) for (int i=0; i<256; i++) {
        Struct15024130 *e = &banks[b][i];
        e->unk0 = b*256+i; e->unk4 = -1-i; e->unk8 = 255-i;
        e->pad9 = 0xa5; e->unkA = 65535-i-b;
    }
    for (alternate=0; alternate<2; alternate++) for (int count=-2; count<=256; count++) {
        calls = 0;
        context = count ^ 0x7ffffff0;
        D_800C3D50 = count <= 0 ? NULL : banks[0];
        func_15024130(count, context);
        if (failed || calls != (count > 0 ? count : 0)) return 1;
    }
    return 0;
}
"""


def native(tmp, source):
    first, end = function_span(source, FN)
    head = '#include <ultra64.h>\n' + source[source.index('typedef struct {'):source.index('void func_150238D0')]
    target, driver, exe = tmp / 'target.c', tmp / 'driver.c', tmp / 'test'
    driver.write_text(head + DRIVER + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)'))
    body = source[first:end]
    for before, after in (('', ''), ('entry->unk8', 'entry->pad9'), ('entry->unkA', '(s16)entry->unkA'),
                          ('entry->unk4, arg1', 'entry->unk4, 0')):
        assert before in body
        target.write_text(head + (body.replace(before, after) if before else body))
        for opt in (('-O2',) if before else ('-O0', '-O2', '-O3')):
            flags = native_command(opt) + ['-flto', '-Werror=lto-type-mismatch', '-fstrict-aliasing']
            subprocess.run([*flags, target, driver, '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(bool(before))
    print('518 native cases per profile and three controls passed', flush=True)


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

    blob, refs = payload(obj, FN)
    assert sorted(refs) == [44, 48, 80]
    raw = list(bound_blob(blob, refs, symbols))
    assert raw == slot(sequence.FLUSH, 33) and raw[15] == 0x01D11021
    instruction = struct.pack('>I', 0x0C000000 | ((sequence.FLUSH >> 2) & 0x3ffffff))
    sites = [m.start() + 0x15000000 - 0x2D4B0 for m in re.finditer(re.escape(instruction), rom) if m.start() % 4 == 0]
    assert sites == [0x150241F0, 0x150245B4], sites
    native(tmp, source)
    (tmp / 'original-parent-func_15024130.bin').write_bytes(struct.pack('>33I', *raw))
    for addr, count in ((router.PRIMARY, 72), (router.SECONDARY, 28)):
        (tmp / f'original-helper-func_{addr:08X}.bin').write_bytes(struct.pack(f'>{count}I', *slot(addr, count)))
    child = slot(router.ENTRY, 147)
    visits = set()
    with patch.object(router, 'O', tmp):
        for n, kind, mode, mutation, phase in itertools.product((-1, 0, 1, 2, 3), (0, 2, 3), (0, 2), (0, 4, 2, 10), (0, 8)):
            c = router.Case(kind=kind, mode=mode, mutation=mutation, phase=phase, parameter=0x1234FFFF, group=phase//8)
            visits.update(router.verify(child, c, 1, 7, n).visits)
    assert set(range(sequence.FLUSH, sequence.INSERT, 4)) <= visits
    print('240 router cases passed', flush=True)
    helpers = {}
    for addr, words in ((sequence.FLUSH, raw), (sequence.INSERT, slot(sequence.INSERT, 81))):
        helpers.update({addr + 4*i: word for i, word in enumerate(words)})
    parent = slot(sequence.ENTRY, 197)
    name = 'func_150242F8'
    code, links = payload(obj, name)
    fitted, targets = payload(GAME / 'build/src/game/generated_50D80.c.o', name)
    assert len(code) == len(fitted) == 788 and len(links) == len(targets) == 26
    assert code[:4] == fitted[:4] == bytes.fromhex('27bdff68')
    assert list(bound_blob(fitted, targets, symbols)) == parent
    offsets = [i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or links.get(i) != targets.get(i)]
    with guards.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == name]
    assert len(rows) == len(offsets) == 132
    for i, row in zip(offsets, rows):
        assert int(row['offset'], 0) == i and row['omit'] == 'false'
        assert not row['insert_after'] and not row['insert_after_relocations']
        for key, data, relocations in (('expected', code, links), ('replacement', fitted, targets)):
            assert int(row[key], 0) == struct.unpack_from('>I', data, i)[0]
            spec = '|'.join(f'{kind}:{symbol}' for kind, symbol in relocations.get(i, ()))
            assert row[key + '_relocations'] == (spec or '-')
    compiler = list(bound_blob(code, links, symbols))
    visits = set()
    with patch.object(sequence, 'helper_code', return_value=helpers):
        for i, (cap, pattern, mutation, phase) in enumerate(itertools.product((1, 3, 20), range(4), range(8), (0, 8))):
            c = sequence.Case(capacity=cap, pattern=pattern, mutation=mutation, phase=phase, seed=i, group=phase//8)
            visits.update(sequence.compare(parent, c).visits)
            sequence.compare(compiler, c)
    assert set(sites) <= visits
    print('192 sequence cases each for retail and raw IDO passed, 132 guards verified')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game/generated_50D80.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
