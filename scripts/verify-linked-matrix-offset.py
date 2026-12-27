"""Check direct IDO output, guest execution and both linked matrix transform callers."""
import csv
from pathlib import Path
import struct
import shutil
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_linked_scaled_matrix_151b76cc_oracle as guest
from tools.tests import game_linked_scaled_matrix_151b76cc_window as caller

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_1E37D0.c')
NAME = 'func_151B76CC'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 296 and len(refs) == 2
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>74I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 296] == rom[0x1E4B7C:0x1E4CA4]
    print('All 74 words and two relocation sites match without guards.')
    shutil.copyfile(obj, tmp / 'independent-selected.o')
    with patch.object(guest, 'out', tmp), patch.object(guest, 'root', ROOT):
        report = guest.main()
        assert report['cases'] == 600 and report['retail_words_visited'] == 74
        assert caller.main()['cases'] == {'constructor': 300, 'update': 300}


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
