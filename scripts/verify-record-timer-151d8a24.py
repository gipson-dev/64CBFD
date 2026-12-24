"""Verify the unguarded timer callback and player notifications."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import test_game_record_state_update_match as record
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
NAME = 'func_151D8A24'


def native(tmp, selected):
    src = tmp / 'native.c'
    src.write_text(record.NATIVE_PREFIX + selected + '\n' + record.NATIVE_REFERENCE +
                   '\nstatic int run(void) {\n' + record.NATIVE_RUN + '\nreturn 0;\n}\n' + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '1,607,424 native cases passed', flush=True)


def guest(tmp, words, rom):
    test = record.GameRecordStateUpdateTests()
    test.out = tmp
    test.words = test.raw = words
    test.retail = list(struct.unpack_from('>64I', rom, 0x205ED4))
    assert words == test.retail
    assert struct.unpack_from('>I', rom, 0x230C34)[0] == 0x151D8A24
    wrapper = struct.unpack_from('>8I', rom, 0x206090)
    clearer = struct.unpack_from('>13I', rom, 0x4962C)
    assert struct.unpack_from('>4I', rom, 0x234780) == (record.WRAPPER, 0, 0, 0)
    connected = dict(zip(range(record.WRAPPER, record.WRAPPER+32, 4), wrapper))
    connected.update(zip(range(0x1501C17C, 0x1501C17C+52, 4), clearer))
    count = 0
    for timer, mask, mapping, mode, phase in itertools.product(
            (0, 1, 32768), range(16), ((0, 1, 2, 3), (255, 0, 1, 2), (3, 2, 1, 0)),
            (0, 1, 3, 5), (0, 8)):
        memory = record.fixture(timer, 1, 1, 0, 7, 0, mask, callback=record.WRAPPER)
        for i, value in enumerate(mapping):
            record.put(memory, record.MAP+i, value, 1)
            record.put(memory, record.STATE+i, 0x5A+i, 1)
        test.compare(memory, phase=phase, mode=mode, callback=record.WRAPPER,
                     connected=connected, connected_callback=True, real_clear=True)
        count += 1
    test.test_04_mutations_captured_expiry_and_complete_raw_schedule()
    print(count, 'connected wrapper cases and mutation suite passed', flush=True)
    test.test_02_timer_mask_selector_bytes_and_reachable_words()
    print('timer, mask, selector and coverage checks passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_205C90.c').read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != NAME for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'owner')
    text, symbols, refs = parse_object(obj)
    start = symbols[NAME]['value']
    assert symbols[NAME]['size'] == 256
    reloc = {k-start: v for k, v in refs.items() if start <= k < start+256}
    words = list(bound_blob(text[start:start+256], reloc))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert struct.pack('>64I', *words) == rom[0x205ED4:0x205FD4]
    native(tmp, body(source, NAME))
    guest(tmp, words, rom)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
