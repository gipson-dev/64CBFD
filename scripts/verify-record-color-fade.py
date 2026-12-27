"""Verify the record color fade against IDO, the linked image and the retail ROM."""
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
from tools.tests import test_game_record_color_fade as native
from tools.tests import test_game_record_color_fade_match as guest

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_1516FBCC'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 388 and len(refs) == 6
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>97I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.source.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 388] == rom[0x19D07C:0x19D200]
    print('All 97 words and 6 relocation sites match without guards.')
    start = text.index('s32 func_1516FBCC(')
    body = text[start:text.index('\n}', start) + 2]
    assert struct.unpack_from('>I', rom, 0x231670)[0] == guest.source.ENTRY
    case = guest.ColorFadeMatchTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>97I', rom, 0x19D07C))
    case.words = list(struct.unpack('>97I', raw))
    case.raw_words = case.words.copy()
    case.test_03_full_private_and_independent_public_pairs()
    case.test_04_all_fired_fault_prefixes_and_bounded_aliases()
    case.test_07_dispatcher_callback_and_full_cleanup_chain()

    host = native.ColorFadeTests()
    host.root, host.out = ROOT, tmp
    with patch.object(native.source, 'SELECTED', body):
        controls = native.controls()
        controls['signed-target'] = body.replace('end = record[0x29];', 'end = (s8)record[0x29];')
        assert all(test != body for test in controls.values())
        with patch.object(native, 'controls', return_value=controls):
            host.test_05_native32_defined_math_O2_O0_and_eight_negatives()
    for receipt in sorted(tmp.glob('*.json')):
        print(receipt.name, receipt.read_text().strip())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
