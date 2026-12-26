"""Verify the installed clipping queue using the Note 1378 command and matrix fixtures."""
import json
import struct
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_view_clipping_commands as suite


def native_checks(out):
    src = (GAME / 'src/game/generated_138520.c').read_text()

    def function(name):
        start = src.index('void ' + name + '(')
        return src[start:src.index('\n}', start)+2]

    command = function('func_1510B458')
    queue = function('func_1510B51C')
    rows = suite.native.vectors()
    assert len(rows) == 180
    # The historical driver inserts its own source bodies into a baseline.
    # Provide the installed owner and both installed bodies directly instead.
    (out / 'before-owner').write_text(src)
    with patch.object(suite.source, 'recover', lambda owner: owner), \
            patch.object(suite.source, 'COMMAND_BODY', command), \
            patch.object(suite.source, 'QUEUE_BODY', queue):
        assert suite.native.run(out, 'installed', rows, command, queue) == [0, 0]
        for label, cmd, scan, row, status in suite.native.negatives(rows):
            if label == 'swapped-queue-planes':
                scan = queue.replace('D_800D9AF8[index][0], D_800D9AF8[index][1],',
                                     'D_800D9AF8[index][1], D_800D9AF8[index][0],')
            if label == 'missing-consume':
                scan = queue.replace('[0] = -1.0f;', '[0] = 0.0f;')
            assert (cmd, scan) != (command, queue), label
            assert suite.native.run(out, label, [row], cmd, scan) == [status, status], label


def main():
    obj = 'build/src/game/generated_138520.c.o'
    check_compiler({obj: [('func_1510B51C', 220, 11)]})
    test = suite.ViewClippingCommandsTests()
    test.data = (GAME / 'build/conker.us.elf').read_bytes()
    test.rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(test.data) if n}
    test.retail, test.words, test.raw = {}, {}, {}
    for name, entry, rom, count in suite.source.TARGETS:
        assert symbols[name] == entry
        pos = elf_slot_offset(test.data, entry, count * 4)
        test.retail[entry] = list(struct.unpack_from(f'>{count}I', test.rom, rom))
        test.words[entry] = list(struct.unpack_from(f'>{count}I', test.data, pos))
        test.raw[entry] = list(bound_blob(*payload(GAME / obj, name), symbols))
        assert test.raw[entry] == test.words[entry] == test.retail[entry]
    child = elf_slot_offset(test.data, symbols['func_1510B5F8'], 152)
    test.functions = {'func_1510B5F8': {'value': child}}
    caller = elf_slot_offset(test.data, 0x150188EC, 12)
    assert test.data[caller:caller+12] == test.rom[0x45D9C:0x45DA8]
    assert struct.unpack_from('>3I', test.rom, 0x45D9C) == (0x0D442D47, 0, 0x0D406417)
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        test.out = Path(tmp)
        test.test_04_command_defaults_payloads_aliases_and_live_homes()
        test.test_05_queue_signed_live_count_base_reload_and_consumption()
        test.test_06_every_fired_root_access_prefix()
        test.test_09_actual_matrix_child_connections()
        native_checks(test.out)
        for name in ('command', 'queue', 'prefixes', 'connected'):
            result = json.loads((test.out / (name + '.json')).read_text())
            print(name, result.get('cases', result.get('fired_prefixes')))
        print('Native cases 360, nine controls per profile')


if __name__ == '__main__':
    main()
