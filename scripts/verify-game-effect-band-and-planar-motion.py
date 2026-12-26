"""Verify the two EF410 callbacks directly from today's IDO object and US image."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_effect_band_packet_callback_match as band
from tools.tests import test_game_planar_motion_state_match as planar

UNIT = 'src/game_EF410.c'


def verify_band(tmp, body, programs):
    visited = set()
    for seed, (pattern, channel, phase) in enumerate(itertools.product(
            range(8), (0, 1, 0xFF, 0x12345678), (0, 8))):
        case = band.Case(*(band.PATTERNS[(pattern+i) % 8] for i in (0, 3, 5, 1, 2, 6)),
                         channel, phase, seed)
        initial = band.fixture(case)
        desc, packet, header, data = band.packet_bytes(initial, case)
        for words in programs:
            model = band.PacketOracle(words, initial, case).run()
            assert band.public(model.memory) == band.public(initial)
            assert model.calls == [(band.SUBMIT, (desc, packet, 0, channel & 255, 1))]
            assert model.snapshots == [(header, data)] and model.r[2] == 1
            visited.update(model.visits)
    assert visited == set(range(0x150C2700, 0x150C2804, 4))
    test = band.GameEffectBandPacketCallbackMatchTests()
    test.retail, test.natural = programs[:2]
    test.receipt = lambda name, data: print(name, data)
    with patch.object(band.candidate, 'SELECTED', body), patch.object(band.match, 'BUILD', tmp):
        test.test_03_native_profiles_and_effective_controls()
        test.test_04_callback_registry_and_fault_boundaries()


def verify_planar(tmp, body, programs, rom):
    test = planar.PlanarMotionStateTests()
    test.truth, test.raw, test.words = programs
    test.receipt, test.fresh, test.rom = {}, tmp, rom
    test.test_02_guest_float_boundaries_and_provider_effects()
    test.test_03_original_indirect_dispatcher_and_registration()
    test.test_05_all_access_prefixes_and_sparse_skips()
    # The existing native generator mutates the old magnitude variable by name.
    # Carry the new expression into the positive body and all six controls.
    harness = planar.oracle.native_harness()
    harness = (harness.replace('    f32 *motion;', '    f32 lengthSquared;\n    f32 *motion;')
               .replace('x = x * x + z * z;', 'lengthSquared = x * motion[0] + z * z;')
               .replace('if (x <', 'if (lengthSquared <'))
    assert body.replace('func_150C308C', 'test_selected') in harness
    assert harness.count('lengthSquared = x * motion[0] + z * z;') == 7
    with patch.object(planar.oracle, 'native_harness', return_value=harness):
        test.test_04_native32_and_six_negative_controls()
    print(test.receipt)


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guarded = {row['function'] for row in csv.DictReader(stream)}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}

    for entry, size, sites in [(0x150C2700, 65, 7), (0x150C308C, 53, 9)]:
        name = f'func_{entry:08X}'
        assert name not in guarded
        code, refs = payload(tmp / 'raw.o', name)
        assert len(code) == size * 4 and len(refs) == sites
        assert (code, refs) == payload(GAME / obj, name)
        offset = elf_slot_offset(elf, entry, size * 4)
        fmt = '>%dI' % size
        programs = [list(struct.unpack_from(fmt, rom, entry - 0x14FD2B50)),
                    list(bound_blob(code, refs, symbols)),
                    list(struct.unpack_from(fmt, elf, offset))]
        assert programs[0] == programs[1] == programs[2]
        start = owner.rindex('s32 ' + name + '(')
        body = owner[start:owner.index('\n}', start)+2]
        if entry == 0x150C2700:
            verify_band(tmp, body, programs)
        else:
            verify_planar(tmp, body, programs, rom)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
