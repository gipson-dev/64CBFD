"""Verify camera floor code generation and the remaining actor and mode guards."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.tests.test_game_camera_floor import CameraFloorTests

OWNER = 'src/game/generated_157840.c'
FUNCTION = 'func_1512A390'


def verify(tmp, source, manifest):
    CameraFloorTests.setUpClass()
    checks = CameraFloorTests()
    checks.test_floor_words()
    checks.test_floor_calls()
    checks.check_allocation(manifest)
    with manifest.open() as stream:
        guards = {int(row['offset'], 0): (int(row['expected'], 0), int(row['replacement'], 0))
                  for row in csv.DictReader(stream) if row['function'] == FUNCTION}
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(GAME / obj, FUNCTION)
    assert len(code) == len(target) == 2152 and refs == bindings and len(refs) == 35
    differences = {i * 4: (x, y) for i, (x, y) in enumerate(zip(
        struct.unpack('>538I', code), struct.unpack('>538I', target))) if x != y}
    assert len(differences) == 9 and guards == differences
    assert not differences.keys() & refs.keys()
    print('529 direct words, nine guards, 35 bindings and seven caller sites passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
