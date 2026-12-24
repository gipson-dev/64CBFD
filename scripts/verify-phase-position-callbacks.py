"""Check both phase-driven position callbacks using current, unpatched IDO output."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests import test_game_dual_phase_position_update_guard_match as outer
from tools.tests import test_game_embedded_dual_phase_position_update_guard_match as embedded
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / 'conker'
TARGETS = (
    ('1BA1D0', 0x15190F9C, 0x22E7A8, outer, outer.GameDualPhasePositionUpdateGuardMatchTests),
    ('1DD500', 0x151B1828, 0x22E7BC, embedded, embedded.GameEmbeddedDualPhasePositionUpdateGuardMatchTests),
)


def native(tmp, module, function):
    source = tmp / 'phase.c'
    exe = tmp / 'phase'
    for label, variant in (
        ('production', function),
        ('wrong angle', function.replace('- 0x40', '- 0x41', 1)),
        ('wrong easing', function.replace('0.5f', '0.25f', 1)),
        ('wrong return', function.replace('return 1;', 'return 0;')),
    ):
        control = label != 'production'
        assert not control or variant != function
        source.write_text(module.native_harness(variant))
        for profile in (('-O2',) if control else ('-O0', '-O2', '-O3')):
            subprocess.run(native_command(profile) + [
                '-mstackrealign', '-fno-strict-aliasing', source, '-o', exe
            ], cwd=ROOT, check=True)
            result = subprocess.run([exe], timeout=60)
            assert (result.returncode > 0 if control else result.returncode == 0), (profile, label)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    for unit, entry, slot, module, suite in TARGETS:
        name = f'func_{entry:08X}'
        assert name not in guards
        assert struct.unpack_from('>I', rom, slot)[0] == entry
        source = (GAME / 'src/game' / f'generated_{unit}.c').read_text()
        obj, _ = compile_owner(ROOT, tmp, source, unit)
        text, symbols, refs = parse_object(obj)
        start = symbols[name]['value']
        assert symbols[name]['size'] == 240
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+240}
        assert reloc == {
            4: [('R_MIPS_HI16', 'D_800BE9E4')],
            8: [('R_MIPS_LO16', 'D_800BE9E4')],
            88: [('R_MIPS_26', 'func_151423D8')],
            124: [('R_MIPS_26', 'func_151423D8')],
        }
        words = bound_blob(text[start:start+240], reloc)
        pos = entry - 0x15000000 + 0x2D4B0
        assert tuple(words) == struct.unpack_from('>60I', rom, pos)
        # The historical suite's class setup loads a frozen guarded object.
        # Reuse only its behavioral checks with the fresh instructions above.
        test = suite('test_02_guest_signed_rates_wrapping_callbacks_and_word_coverage')
        test.words = words
        test.test_02_guest_signed_rates_wrapping_callbacks_and_word_coverage()
        print(name, '60 direct words and 2752 guest cases passed', flush=True)
        native(tmp, module, body(source, name))
        print(name, 'three native profiles passed and three controls rejected', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
