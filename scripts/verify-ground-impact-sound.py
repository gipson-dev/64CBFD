"""Check the unguarded type-5 ground effect callback against the US ROM."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests import test_game_owner_height_sound_probe_guard_match as probe

GAME = ROOT / 'conker'


def native(tmp, function):
    changes = [
        ('D_800A9D70 <', 'D_800A9D70 <='),
        ('+ 100.0f', '+ 101.0f'),
        ('+ 150.0f', '+ 151.0f'),
        ('PROBE_DEPTH = 300', 'PROBE_DEPTH = 299'),
        ('position[1] = *(f32 *)(owner + 0x34);', ''),
        ('5, owner[0xC]', '3, owner[0xC]'),
        ('0x5208', '0x5209'),
        ('0x11,', '0x10,'),
        ('0, 0, actor);', '0, 0, *(u8 **)(owner + 0x18));'),
        ('func_10010FFC(0,', 'if (0) func_10010FFC(0,'),
    ]
    cases = [(opt, function, 0) for opt in ('-O0', '-O2', '-O3')]
    for old, new in changes:
        assert function.count(old) == 1, old
        cases.append(('-O2', function.replace(old, new), 10))
    cached = function.replace('u8 *owner = input;', 'u8 *owner = input; u8 category = owner[0xC];')
    cases.append(('-O2', cached.replace('5, owner[0xC]', '5, category'), 10))
    path, exe = tmp / 'probe.c', tmp / 'probe'
    for index, (opt, source, expected) in enumerate(cases):
        path.write_text(probe.native_harness(source))
        subprocess.run(probe.native_command(opt) + ['-mstackrealign', '-fno-strict-aliasing',
                                                    path, '-o', exe], cwd=ROOT, check=True)
        result = subprocess.run([exe], timeout=60).returncode
        assert result == expected, (index, result, expected)
    print('864 native cases per profile and 11 negative controls passed')


def verify(tmp, source, manifest):
    match = probe.match
    with manifest.open() as stream:
        assert not any(row['function'] == probe.oracle.FUNCTION for row in csv.DictReader(stream))
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    assert struct.unpack_from('>I', rom, 0x22FAE8)[0] == match.ENTRY
    assert struct.unpack_from('>I', rom, 0x2275E0 + 0x800A9D70 - 0x80082B20)[0] == probe.oracle.THRESHOLD
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    symbol = symbols[probe.oracle.FUNCTION]
    start = symbol['value']
    assert symbol['size'] == match.SIZE == 256
    relocs = {i-start: v for i, v in refs.items() if start <= i < start+256}
    assert len(relocs) == 5
    case = probe.GameOwnerHeightSoundProbeGuardMatchTests()
    case.raw = tuple(bound_blob(text[start:start+256], relocs))
    case.words = struct.unpack_from('>64I', rom, match.ROM)
    case.qualified = struct.unpack_from('>64I', elf, elf_slot_offset(elf, match.ENTRY, 256))
    assert case.raw == case.words == case.qualified
    case.test_02_guest_probe_effect_sound_lifetimes_and_word_coverage()
    print('64 direct words, 5 relocations and 1728 guest cases passed')
    native(tmp, body(source, probe.oracle.FUNCTION))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game/generated_1D92F0.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
