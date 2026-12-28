"""Rebuild the tagged dynamics constructor and replay the Note 2934 models."""
import csv
import json
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload

GAME = ROOT / 'conker'
NAME = 'func_1518A3C0'
OWNER = 'build/src/game/generated_1B7870.c.o'


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {OWNER}.compact ' in s]
    raw = tmp / 'selected-v31-owner.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    fitted = tmp / 'selected-v23-generated.o'
    shutil.copyfile(GAME / OWNER, fitted)
    shutil.copyfile(GAME / cmd[-1], tmp / 'selected-source-v31.c')
    code, refs = payload(raw, NAME)
    assert (code, refs) == payload(fitted, NAME) and len(code) == 564 and len(refs) == 9

    # Populate only the inputs used by the three behavioral models.
    manifest = ROOT / 'tools/experiments/game_tagged_dynamics_constructor_1518a3c0_match_manifest.json'
    base = tmp / json.loads(manifest.read_bytes())['build'] / 'baseline'
    assert tmp in base.resolve().parents
    for path in ('conker/build/conker.us.elf', 'conker/src/game/generated_185560.c'):
        dest = base / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / path, dest)
    elf = (base / 'conker/build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_layout.us.txt').open() as stream:
        rows = {row['function']: row for row in csv.DictReader(stream)}
    captures = {}
    folder = tmp / 'interfaces-v8'
    folder.mkdir()
    for name in (NAME, 'func_150ADA20', 'func_151580B0', 'memcpy',
                 'func_150B82D0', 'func_150BA55C', 'func_15150F90'):
        row = rows[name]
        addr = int(row['address'], 0)
        size = int(row['end'], 0) - addr
        offset = addr - (0x10000000 if row['section'] == 'init' else 0x15000000 - 0x2D4B0)
        pos = elf_slot_offset(elf, addr, size)
        blob = rom[offset:offset+size]
        assert len(blob) == size and blob == elf[pos:pos+size], name
        (folder / (name + '.bin')).write_bytes(blob)
        captures[name] = {'words': size // 4}
    (tmp / 'interfaces-v8.json').write_text(json.dumps({'captures': captures}))
    target = (folder / (NAME + '.bin')).read_bytes()
    (tmp / 'original-target.bin').write_bytes(target)
    env = {'CBFD_CONSUMER_ROOT': str(tmp), 'CBFD_TAGGED_DYNAMICS_CONSTRUCTOR_1518A3C0_OUT': str(tmp)}
    with patch.dict(os.environ, env):
        from tools.experiments import game_tagged_dynamics_constructor_1518a3c0_match as model
        with patch.object(model, 'R', ROOT), patch.object(model, 'C', GAME):
            from tools.tests import game_tagged_dynamics_constructor_1518a3c0_match_guest as guest
            from tools.tests import game_tagged_dynamics_constructor_1518a3c0_match_caller as caller
            from tools.tests import game_tagged_dynamics_constructor_1518a3c0_match_native as native
    assert all(words == struct.unpack('>141I', target) for words in guest.streams())
    guest.main()
    caller.main()
    native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
