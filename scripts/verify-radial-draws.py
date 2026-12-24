"""Verify the radial callback's sequenced draws and sole multiply correction."""
import csv
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_owner_radial_height_match as radial
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / 'conker'
NAME = 'func_151A8F6C'


def verify(tmp):
    source = (GAME / 'src/game/generated_1D4E00.c').read_text()
    start = source.index('void ' + NAME + '(u8 *owner,')
    body = source[start:source.index('\n}', start)+2] + '\n'
    with (GAME / 'retail_word_patches.us.csv').open() as manifest:
        patch, = [r for r in csv.DictReader(manifest) if r['function'] == NAME]
    assert int(patch['offset'], 0) == 0x44
    assert patch['expected_relocations'] == patch['replacement_relocations'] == '-'
    assert patch['omit'] == 'false' and not patch['insert_after']
    obj, _ = compile_owner(ROOT, tmp, source, 'radial')
    text, symbols, refs = parse_object(obj)
    i = symbols[NAME]['value']
    assert symbols[NAME]['size'] == 184
    bindings = {k-i: v for k, v in refs.items() if i <= k < i+184}
    assert sorted(bindings) == [0x1C, 0x24, 0x5C]
    radial.raw = list(bound_blob(text[i:i+184], bindings))
    radial.rom = (GAME / 'conker.us.bin').read_bytes()
    radial.truth = list(struct.unpack_from('>46I', radial.rom, 0x1D641C))
    elf = (GAME / 'build/conker.us.elf').read_bytes()

    def slot(address, size):
        offset = radial.source.elf_slot_offset(elf, address, size)
        return elf[offset:offset+size]

    radial.normalized = list(struct.unpack('>46I', slot(radial.ENTRY, 184)))
    assert radial.normalized == radial.truth
    assert [j for j in range(46) if radial.raw[j] != radial.truth[j]] == [17]
    assert radial.raw[17] == int(patch['expected'], 0) == 0x46002182
    assert radial.truth[17] == int(patch['replacement'], 0) == 0x46040182

    radial.r, radial.w = ROOT, tmp
    radial.table = slot(radial.TABLE, 260)
    radial.factor, = struct.unpack('>I', slot(radial.FACTOR, 4))
    radial.base_connected = {}
    for address, at, n in [(radial.DIRECTION, 0x170D24, 25), (radial.LOOKUP, 0x16F888, 27)]:
        words = struct.unpack_from(f'>{n}I', radial.rom, at)
        radial.base_connected.update(zip(range(address, address+n*4, 4), words))
    radial.window = list(struct.unpack_from('>17I', radial.rom, 0x1D62BC)) + [0x03C00008, 0]
    test = radial.OwnerRadialHeightTests()
    test.receipt = {}
    test.test_02_actual_math_helpers_aliases_all_angles_and_fired_faults()
    test.test_04_actual_callback_selector_and_stack_outputs()
    print(test.receipt, flush=True)
    for opt in ('-O0', '-O2', '-O3'):
        assert radial.native('current', body, opt) == 0
    for key, old, new in [('angle', '0xFF', '0x7F'), ('scale', 'state[8]', 'state[7]'),
                          ('origin', 'state[4]', 'state[5]'), ('height', '*out1 = state[7]', '*out1 = state[6]')]:
        assert body.count(old) == 1
        assert radial.native(key, body.replace(old, new), '-O2') == 23
    reversed_draws = body.replace('s32 code = func_150ADA20();\n    draw = func_150ADA68();',
                                  'draw = func_150ADA68();\n    s32 code = func_150ADA20();')
    assert reversed_draws != body and radial.native('reversed', reversed_draws, '-O2') == 23
    print('Three native profiles passed and five negative controls fired')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
