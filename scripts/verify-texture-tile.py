"""Verify the texture tile builder against IDO, the linked image and the retail ROM."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
import os
import subprocess

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_215960.c')
NAME = 'func_151ED29C'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 404 and len(refs) == 8
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>101I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, 0x151ED29C, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 404] == rom[0x21A74C:0x21A8E0]
    print('All 101 words and 8 relocation sites match without guards.')
    shift = elf_slot_offset(elf, 0x8009DEB4, 4)
    assert elf[shift:shift + 4] == bytes((2, 1, 0, 0))

    # Redirect historical test outputs to an isolated tree. Both the guest
    # tests and the fault harness consume the fresh, unpatched IDO object.
    game = tmp / 'conker'
    out = game / 'build/game-texture-tile-151ed29c-durable'
    out.mkdir(parents=True)
    for path in ('conker.us.bin', 'build/conker.us.elf'):
        (game / path).symlink_to(GAME / path)
    (out / 'guarded.o').symlink_to(obj.resolve())
    (out / 'formatted.c').write_text(text)
    env = dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp), TILE_OBJECT='guarded.o',
               TILE_SOURCE='formatted.c', PYTHONDONTWRITEBYTECODE='1',
               PYTHONPATH=str(ROOT) + os.pathsep + os.environ.get('PYTHONPATH', ''))
    prefix = 'game_texture_tile_151ed29c_'
    # Only the late-format negative control used the former syncCommand local.
    native = (ROOT / 'tools/tests' / (prefix + 'native.py')).read_text()
    assert native.count('gDPPipeSync(syncCommand)') == 2
    test = tmp / 'native.py'
    test.write_text(native.replace('gDPPipeSync(syncCommand)', 'gDPPipeSync(commands++)'))
    for strict in ('0', '1'):
        subprocess.run([sys.executable, '-B', str(test)], cwd=ROOT,
                       env=dict(env, TILE_STRICT_ALIASING=strict), check=True)
    for name in ('guest', 'size', 'alias', 'caller', 'fault'):
        subprocess.run([sys.executable, '-B', '-m', 'tools.tests.' + prefix + name],
                       cwd=ROOT, env=env, check=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
