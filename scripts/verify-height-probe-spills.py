"""Verify the four height callbacks before padding and after retail scheduling."""
import csv
import itertools
from importlib import import_module
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'

def guest(module, raw, retail):
    count = 0
    tops = [module.bits(-9501.), module.bits(-9500.), module.bits(-9499.),
            0x7FC12345, 0x7F800000, 0xFF800000]
    assert module.THRESHOLD == tops[1]
    for top, y, result, mode, phase in itertools.product(
            tops, (module.bits(-150.), module.bits(200.), 0x7FC12345),
            (0, 1, 0xFFFFFFFF), (0, 1, 2, 4, 7, 15), (0, 8)):
        case = module.Case(top=top, y=y, outcome=result, mode=mode, phase=phase)
        initial = module.fixture(case)
        wanted, calls = module.reference(initial, case)
        for words in (raw, retail):
            model = module.Oracle(words, initial, case).run()
            assert model.calls == calls
            assert module.public(model.memory) == module.public(wanted)
        count += 1
    return count


def native(tmp, module, stem, selected):
    if stem == 'sound':
        from tools.tests.test_game_height_sound_probe_guard_match import native_harness
        harness = native_harness(selected)
    else:
        match = import_module('tools.experiments.game_height_' + stem + '_probe_match')
        harness = module.native_harness(match.HEADERS + '/* Probe */\n' + selected + '\n')
    src, exe = tmp / 'native.c', tmp / 'native'
    src.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + ['-mstackrealign', '-fno-strict-aliasing',
                                              src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    source = (GAME / 'src/game/generated_1D6E80.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'probe')
    text, symbols, refs = parse_object(obj)
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['filename'] == 'generated_1D6E80']
    for stem in ('effect', 'sound', 'effect_four', 'effect_next'):
        module = import_module('tools.tests.game_height_' + stem + '_probe_oracle')
        entry = module.ENTRY
        name = f'func_{entry:08X}'
        size = 256 if stem == 'sound' else 212
        start = symbols[name]['value']
        assert symbols[name]['size'] == size
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+size}
        raw = list(bound_blob(text[start:start+size], reloc))
        pos = entry - 0x15000000 + 0x2D4B0
        retail = list(struct.unpack_from(f'>{size//4}I', rom, pos))
        offsets = [int(r['offset'], 0) for r in rows if r['function'] == name]
        assert offsets == list(range(20, 48 if stem == 'sound' else 44, 4)), offsets
        assert sorted(raw) == sorted(retail)
        assert [4*i for i, word in enumerate(raw) if word != retail[i]] == offsets
        count = guest(module, raw, retail)
        native(tmp, module, stem, body(source, name))
        print(name, count, 'guest cases per image, native O0/O2/O3 passed', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
