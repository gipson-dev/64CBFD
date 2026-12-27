"""Verify the timed HUD panel against IDO, the linked image and the retail ROM."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
import importlib.util

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_215960.c')
NAME = 'func_151EC1F0'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 504 and len(refs) == 22
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>126I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, 0x151EC1F0, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 504] == rom[0x2196A0:0x219898]
    print('All 126 words and 22 relocation sites match without guards.')

    # Redirect the historical fixture to the current image and a scratch
    # directory. Its raw and padded comparison slots now use the same code.
    prefix = 'tools.tests.game_timed_hud_151ec1f0_'

    def adapted(name, edits):
        spec = importlib.util.find_spec(name)
        module = importlib.util.module_from_spec(spec)
        source = Path(spec.origin).read_text()
        for old, new in edits:
            assert old in source, old
            source = source.replace(old, new)
        sys.modules[name] = module
        exec(compile(source, spec.origin, 'exec'), module.__dict__)
        return module

    packet = adapted('tools.experiments.game_timed_hud_151ec1f0_match',
                     [("B=R/BUILD/'baseline'", 'B=R')])
    packet.O = tmp.resolve()
    (tmp / 'original-target.bin').write_bytes(rom[0x2196A0:0x219898])
    (tmp / 'selected-source.c').write_text(text)
    for name in ('selected-owner.o', 'selected-generated.o'):
        (tmp / name).symlink_to(obj.resolve())

    # The old compiler output was one instruction shorter. Require all
    # 126 words to execute in every stream across the full corpus.
    models = adapted(prefix + 'models', [('[126,125,126]', '[126,126,126]')])
    models.main()
    for test in ('caller', 'faults'):
        importlib.import_module(prefix + test).main()
    native = adapted(prefix + 'native', [('s32 timer;', 's32 alpha;'),
                                         ('timer >=', 'D_800E0A90 >='),
                                         ('(u32)timer <<', '(u32)D_800E0A90 <<')])
    native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
