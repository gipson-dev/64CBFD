"""Verify the randomized actor effect against IDO, the linked image and the retail ROM."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_actor_randomized_effect_150f97ec_oracle as guest
from tools.tests import game_actor_randomized_effect_150f97ec_native as native

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_124920.c')
NAME = 'func_150F97EC'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 356 and len(refs) == 17
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>89I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 356] == rom[0x126C9C:0x126E00]
    print('All 89 words and 17 relocation sites match without guards.')
    start = text.index('void func_150F97EC(')
    body = text[start:text.index('\n}', start) + 2]
    with patch.object(guest, 'OUT', tmp):
        report = guest.run(list(struct.unpack('>89I', raw)))
        assert report['visited_words'] == [89, 89]
    with patch.object(native, 'OUT', tmp), patch.dict(native.SPEC, {'body': body}):
        native.run()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
