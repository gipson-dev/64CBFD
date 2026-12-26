"""Check the indexed pending-view scan with the Note 1377 guest and native models."""
import json
import struct
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_view_pending_queue as suite


def native_checks(out):
    src = (GAME / 'src/game/generated_138520.c').read_text()
    start = src.index('void func_1510B3B0(void) {')
    body = src[start:src.index('\n}', start) + 2]
    rows = suite.native.vectors()
    assert len(rows) == 2352
    assert suite.native.run(out, 'indexed', rows, body) == [0, 0]
    edits = {
        'exclusive-bound': ('index <=', 'index <'),
        'missing-consume': ('[0] = -1.0f;', '[0] = 0.0f;'),
        'wrong-near-packet': ('[0], 0.0f)', '[0], 1.0f)'),
        'swapped-offsets': ('[1], D_800D9AC0[index][2]', '[2], D_800D9AC0[index][1]'),
        'missing-empty-clear': ('D_800D9AF0 = 0;', 'if (D_80082FA0 >= 0) D_800D9AF0 = 0;'),
    }
    for label, _, row, status in suite.native.negatives(rows):
        if label == 'cached-count':
            bad = body.replace('s32 index;', 's32 index, last = D_80082FA0;').replace('<= D_80082FA0', '<= last')
        else:
            bad = body.replace(*edits[label])
        assert bad != body
        assert suite.native.run(out, label, [row], bad) == [status, status]


def main():
    obj = 'build/src/game/generated_138520.c.o'
    check_compiler({obj: [('func_1510B3B0', 168, 9)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    test = suite.ViewPendingQueueTests()
    test.data = elf
    test.rom = (GAME / 'conker.us.bin').read_bytes()
    test.functions = {}
    for name, size in [('func_1510B128', 516), ('func_1510B5F8', 152), ('func_1510B3B0', 168)]:
        pos = elf_slot_offset(elf, symbols[name], size)
        test.functions[name] = {'value': pos}
    test.words = list(struct.unpack_from('>42I', elf, test.functions['func_1510B3B0']['value']))
    test.retail = list(struct.unpack_from('>42I', test.rom, suite.source.ROM))
    # check_compiler already proved raw bytes and relocations equal the fitted slot.
    test.raw = list(bound_blob(*payload(GAME / obj, 'func_1510B3B0'), symbols))
    assert test.raw == test.words == test.retail
    caller = elf_slot_offset(elf, 0x150188C4, 24)
    assert elf[caller:caller+24] == test.rom[0x45D74:0x45D8C]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        test.out = Path(tmp)
        test.test_04_signed_live_count_sentinels_packets_and_callback_mutations()
        test.test_05_every_fired_root_access_prefix()
        test.test_10_actual_queue_projection_parent_and_matrix_child()
        native_checks(test.out)
        for name in ('guest', 'prefixes', 'connected'):
            result = json.loads((test.out / (name + '.json')).read_text())
            print(name, result.get('cases', result.get('fired_prefixes')))
        print('Native cases 4704, six controls per profile')


if __name__ == '__main__':
    main()
