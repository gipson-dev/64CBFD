"""Verify the compiler-only actor oscillation envelope against the US image."""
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
NAME = 'func_1512D748'
OWNER = 'build/src/game/generated_15ABA0.c.o'


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {OWNER}.compact ' in s]
    raw = tmp / 'candidate-v55-owner.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    fitted = tmp / 'selected-v57-generic.o'
    shutil.copyfile(GAME / OWNER, fitted)
    shutil.copyfile(GAME / cmd[-1], tmp / 'candidate-v55.c')
    code, refs = payload(raw, NAME)
    assert (code, refs) == payload(fitted, NAME) and len(code) == 568 and len(refs) == 4

    # Populate only the inputs used by the three behavioral models.
    manifest = ROOT / 'tools/experiments/game_oscillation_envelope_1512d748_match_manifest.json'
    base = tmp / json.loads(manifest.read_bytes())['build'] / 'baseline'
    assert tmp in base.resolve().parents
    for path in ('conker/build/conker.us.elf',):
        dest = base / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / path, dest)
    elf = (base / 'conker/build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    # The imported definition helper also opens its owner ELF at import.
    helper = tmp / 'conker/build/game-next-function-1519d030-n328-private/baseline/conker/build'
    helper.mkdir(parents=True)
    (helper / 'conker.us.elf').symlink_to(GAME / 'build/conker.us.elf')
    import hashlib
    (base / 'fingerprints.json').write_text(json.dumps({
        'inputs': {'conker/conker.us.bin': hashlib.sha256(rom).hexdigest()}}))
    target = rom[0x15ABA0 + 0x58:0x15ABA0 + 0x58 + 568]
    presets = rom[0x22E090:0x22E0F0]
    for addr, data in ((0x1512D748, target), (0x800895D0, presets)):
        pos = elf_slot_offset(elf, addr, len(data))
        assert data == elf[pos:pos + len(data)]
    (tmp / 'original-target.bin').write_bytes(target)
    (tmp / 'preset-data-v58.bin').write_bytes(presets)
    env = {'CBFD_CONSUMER_ROOT': str(tmp), 'CBFD_OSCILLATION_ENVELOPE_1512D748_OUT': str(tmp)}
    with patch.dict(os.environ, env):
        from tools.experiments import game_oscillation_envelope_1512d748_match as model
        with patch.object(model, 'R', ROOT), patch.object(model, 'C', GAME):
            from tools.tests import game_oscillation_envelope_1512d748_match_guest as guest
            from tools.tests import game_oscillation_envelope_1512d748_match_caller as caller
            from tools.tests import game_oscillation_envelope_1512d748_match_native as native
    assert tuple(model.bound_blob(code, refs, model.SYMBOLS)) == struct.unpack('>142I', target)
    head, body, support, count = native.prepare()
    pins = {'elapsed': 40, 'amplitude': 44, 'phaseEnd': 48, 'phase': 80, 'mode': 100}
    head += '\ntypedef char stride[sizeof(D_800DC2C0Record)==104 ? 1 : -1];\n'
    for field, offset in pins.items():
        head += f'typedef char pin_{field}[__builtin_offsetof(D_800DC2C0Record,{field})=={offset} ? 1 : -1];\n'
    for opt in ('-O0', '-O2', '-O3'):
        assert native.build_run(head, body, support, opt[1:], opt)['exit'] == 0
    for i, (old, new) in enumerate([
        ('phase = 0;', 'phase = 1;'), ('peak - sustain', 'peak + sustain'),
        ('unk120 == 0', 'unk120 != 0'), ('release + holdEnd', 'release - holdEnd'),
        ('sustain[0] / release', 'sustain[0] / attack'), ('mode = mode;', 'mode = 0;'),
        ('[actor->unk23D]', '[0]'), ('(u32)preset[0]', '(s8)preset[0]'),
        ('[presetIndex]', '[(u8)presetIndex]'),
    ]):
        assert body.count(old) == 1
        assert native.build_run(head, body.replace(old, new), support, f'bad{i}', '-O2')['exit'] == 11
    print('native cases per profile', count, 'nine controls rejected')
    (tmp / 'interfaces-v59.json').write_text(json.dumps({'passed': True, 'offsets': pins}))
    guest.main()
    caller.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
