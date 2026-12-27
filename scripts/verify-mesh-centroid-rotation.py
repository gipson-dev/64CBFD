"""Compare direct IDO mesh grouping and rotation with the installed and retail code."""
import csv
import hashlib
import json
import os
from pathlib import Path
import shlex
import subprocess
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_151196D4'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == FUNCTION for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    assert len(code) == 612 and len(refs) == 6
    assert (code, refs) == payload(GAME / obj, FUNCTION)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def original(address, size):
        start = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset+size]
        assert data == elf[start:start+size], hex(address)
        return data

    (tmp / 'original-target.bin').write_bytes(original(0x151196D4, 612))
    (tmp / 'original-random-v11.bin').write_bytes(original(0x151EF610, 48))
    (tmp / 'selected-v16-owner.o').symlink_to(raw)
    (tmp / 'selected-v16-generated.o').symlink_to(GAME / obj)
    fixture = tmp / 'interfaces-v4'
    fixture.mkdir()
    windows = {}
    for address, size in [(0x151194D4, 512), (0x150484A0, 320), (0x15048A40, 48),
                          (0x150489B0, 144), (0x15119938, 1672)]:
        data = original(address, size)
        name = f'func_{address:X}'
        (fixture / (name + '.bin')).write_bytes(data)
        windows[name] = {'sha256': hashlib.sha256(data).hexdigest()}
    (tmp / 'interfaces-graph-v4.json').write_text(json.dumps({'windows': windows}))

    # Resolve the original test suite's baseline to the current verified build.
    config = GAME.parent / 'tools/experiments/game_mesh_centroid_rotation_151196d4_match_manifest.json'
    baseline = tmp / json.loads(config.read_bytes())['build'] / 'baseline'
    baseline.mkdir(parents=True)
    (baseline / 'conker').symlink_to(GAME, target_is_directory=True)
    with patch.dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp), CBFD_MESH_CENTROID_151196D4_OUT=str(tmp)):
        from tools.tests import game_mesh_centroid_rotation_151196d4_match_guest as guest
        from tools.tests import game_mesh_centroid_rotation_151196d4_match_caller as caller
        from tools.tests import game_mesh_centroid_rotation_151196d4_match_native as native
    retail, direct, installed = guest.streams()
    assert retail == direct == installed
    guest.main()
    caller.main()
    from tools.tests.game_mesh_centroid_rotation_151196d4_match_cached import Machine, state
    from tools.tests.test_game_actor_burst_consumer_match import AccessBoundary

    class Fault(Machine):
        def access(self):
            if getattr(self, 'own_instruction', False) and guest.ENTRY <= self.current_pc < guest.ENTRY + 612:
                if self.root_accesses == self.cut:
                    raise AccessBoundary
                self.root_accesses += 1

    case = guest.Case
    pairs = 0
    for c in (case(count=0), case(pattern=3), case(code=0), case(code=127), case(code=255, mutation=15),
              case(pattern=7, mode=7), case(pattern=2, mode=2), case(count=65535, mutation=1),
              case(code=127, mutation=16)):
        total = Fault(retail, c).run().root_accesses
        for cut in range(total + 1):
            states = []
            for words in (retail, direct):
                machine = Fault(words, c)
                machine.cut = cut
                try:
                    machine.run()
                    assert cut == total
                except AccessBoundary:
                    assert cut < total
                states.append((state(machine), machine.current_pc, machine.dispatched_word))
            assert states[0] == states[1]
            pairs += 1
    print('access boundaries', pairs, flush=True)
    # The archived harness uses the former parent signature as a text delimiter.
    body = native.definition(source.read_text(), FUNCTION)
    (tmp / 'selected-source-v16.c').write_text('extern f32 D_800A315C;\n' + body + '\ns32 func_15119938')
    harness, count = native.harness()
    assert body in harness

    def check(test, profile, valid):
        path = tmp / 'mesh.c'
        path.write_text(test)
        exe = tmp / 'mesh'
        cmd = native.native_command(profile) + ['-fstrict-aliasing', '-fno-builtin', '-flto',
              '-Werror=lto-type-mismatch', '-Wno-error=maybe-uninitialized', str(path), '-o', str(exe)]
        subprocess.run(cmd, cwd=GAME.parent, check=True)
        status = subprocess.run([str(exe)]).returncode
        assert (status == 0 if valid else status > 0), status

    for profile in ('-O0', '-O2', '-O3'):
        check(harness, profile, True)
    for old, new in [('*(s32 *)(mesh + 0x84) = 1;', '*(s32 *)(mesh + 0x84) = 2;'),
                     ('threshold = 100;', 'threshold = 101;'), ('threshold < x', 'threshold <= x'),
                     ('((group - 1) & 3)', '((group - 1) & 1)'),
                     ('cosine = func_150489B0(inverseAngle);',
                      'cosine = func_150489B0(inverseAngle); cursor = *(Vtx **)(mesh + 0x28);')]:
        assert body.count(old) == 1
        check(harness.replace(body, body.replace(old, new)), '-O2', False)
    print('native cases per profile', count, 'controls', 5)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
