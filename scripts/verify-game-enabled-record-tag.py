"""Verify the indexed enabled-record query with the Note 1537 models."""
import itertools
import json
import struct
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_enabled_record_tag_query as suite


def guest(words):
    seen = set()
    entry = suite.source.ENTRY
    cases = itertools.product((0, 1, 2, 3, 127, 128, 255), range(4), range(4),
                              (0, 127, 128, 255), range(3), (0, 8))
    for count, (n, pattern, match, tag, layout, phase) in enumerate(cases, 1):
        memory, args = suite.fixture(n, pattern, match, tag, layout, layout, phase)
        expected = suite.reference(memory, args)
        run = suite.QueryOracle(words, memory, args, phase).run()
        assert (run.memory, run.r[2], run.io) == expected and not run.calls
        assert all(run.r[i] == run.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        seen.update(run.visits)
    assert set(range(entry, entry + 156, 4)) - seen == {entry + 128}
    assert words[32] == 0x24420001
    for mode, high, phase in itertools.product(range(5), (0, 1), (0, 8)):
        memory, args = suite.fixture(4, 1, 0, 128, 1, 1, phase, high)
        expected = suite.reference(memory, args, mode=mode, high=high)
        run = suite.QueryOracle(words, memory, args, phase, mode=mode, high=high).run()
        assert (run.memory, run.r[2], run.io) == expected
    print('Guest', count, 'plus 20 pointer and count lifetime cases', flush=True)


def native(test):
    src = (GAME / 'src/game/generated_49D30.c').read_text()
    start = src.index('s32 func_15022B08(s32 recordIndex, s32 category) {')
    body = src[start:src.index('\n}', start) + 2]
    with patch.object(suite.source, 'SELECTED', body):
        bad = suite.controls()
        check = 'D_800C35C8[category][i] != 0'
        bad['only-enable-one'] = body.replace(check, 'D_800C35C8[category][i] == 1')
        bad['ignore-enables'] = body.replace(check, '1')
        assert len(set([body, *bad.values()])) == 8
        with patch.object(suite, 'controls', return_value=bad):
            test.test_02_native32_O2_O0_UBSan_and_result_changing_controls()


def main():
    obj = 'build/src/game/generated_49D30.c.o'
    name = 'func_15022B08'
    check_compiler({obj: [(name, 156, 8)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    test = suite.RecordTagTests()
    test.root = GAME.parent
    test.rom = (GAME / 'conker.us.bin').read_bytes()
    pos = elf_slot_offset(elf, suite.source.ENTRY, 156)
    test.truth = list(struct.unpack_from('>39I', test.rom, 0x4FFB8))
    test.normal = list(struct.unpack_from('>39I', elf, pos))
    # Raw bytes and bindings are identical to the fitted slot by check_compiler.
    test.raw = list(bound_blob(*payload(GAME / obj, name), symbols))
    assert test.raw == test.normal == test.truth
    guest(test.normal)
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        test.out = Path(tmp)
        test.test_05_raw_access_prefixes_and_exact_normalized_fault_state()
        test.test_06_full_C_caller_and_two_stubbed_parent_return_windows()
        native(test)
        for name in ('fault-prefixes', 'callers', 'native'):
            result = json.loads((test.out / (name + '.json')).read_text())
            print(name, {k: v for k, v in result.items() if type(v) is int})


if __name__ == '__main__':
    main()
