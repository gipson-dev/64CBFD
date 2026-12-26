"""Verify the actor audio handle path against the US image and helper model."""
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_actor_audio_handle_15060778_callers as callers
from tools.tests import game_actor_audio_handle_15060778_native as native
from tools.tests import game_actor_audio_handle_15060778_oracle as guest
from tools.tests.test_game_projected_packet_draw import native_command

UNIT = 'src/game_83300.c'
OBJ = 'build/' + UNIT + '.o'
NAME = 'func_15060778'


def check_guest():
    check_compiler({OBJ: [(NAME, 696, 6)]})
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    offset = elf_slot_offset(elf, guest.ENTRY, 696)
    retail = rom[0x8DC28:0x8DEE0]
    words = list(guest.words(GAME / OBJ))
    assert struct.pack('>174I', *words) == retail == elf[offset:offset+696]
    cases = guest.cases()
    seen = set()
    for case in cases:
        machine = guest.Oracle(words, guest.fixture(case), case)
        machine.run()
        guest.check(machine, case)
        seen.update(machine.visits)
    assert len(cases) == 1447 and set(range(guest.ENTRY, guest.ENTRY+696, 4)) <= seen
    print(len(cases), 'actor cases, all 174 words visited')
    report = callers.caller_suite(rom, {'direct': words})
    assert report['full_parent_runs'] == 296 and report['window_runs'] == 12
    assert report['connected_target_calls'] == 288
    print(report)
    assert len(callers.v0_liveness(rom)) == 5


def check_native(tmp):
    # The SDK32 harness expects snapshots of both translation units.
    audit = tmp / 'public-audit'
    audit.mkdir()
    (audit / 'game-proposal.c').write_bytes((GAME / UNIT).read_bytes())
    (audit / 'init-proposal.c').write_bytes((GAME / 'src/init_EB00.c').read_bytes())
    with patch.object(native, 'out', tmp):
        native.main()
        source, expected, _ = native.source_and_expected()
    for old, new in [('soundId |= 0x8000;', 'soundId |= 0x4000;'),
                     ('*slot = handle;', '*slot = 0;'),
                     ('volume + effect * 50', 'volume + effect * 49')]:
        assert old in source
        path, exe = tmp / 'control.c', tmp / 'control'
        path.write_text(source.replace(old, new))
        subprocess.run(native_command('-O2') + ['-fno-strict-aliasing', path, '-o', exe], check=True)
        result = subprocess.run([exe], capture_output=True, timeout=60, check=True)
        assert not result.stderr and result.stdout != expected
    print('Three native negative controls detected')


if __name__ == '__main__':
    check_guest()
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        check_native(Path(directory))
