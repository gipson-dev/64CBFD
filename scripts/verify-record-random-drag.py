"""Verify the record drag callback against IDO, the linked image and the retail ROM."""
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
from tools.tests import test_game_record_random_drag as drag

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_151707E0'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 468 and len(refs) == 14
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>117I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, drag.source.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 468] == rom[0x19DC90:0x19DE64]
    print('All 117 words and 14 relocation sites match without guards.')
    start = text.index('s32 func_151707E0(')
    body = text[start:text.index('\n}', start) + 2]
    case = drag.RecordRandomDragTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>117I', rom, 0x19DC90))
    case.words = list(struct.unpack('>117I', raw))
    case.raw_words = case.words.copy()
    (tmp / 'before-elf').write_bytes(elf)

    # Adapt two historical mutations to the direct packed-X expression.
    with patch.object(drag.source, 'SELECTED', body):
        controls = drag.controls()
        controls['xz-threshold'] = body.replace(
            'record[0x27] + *(s8 *)(record + 0x26)', 'record[0x29] + *(s8 *)(record + 0x28)')
        controls['cached-mode'] = controls['cached-mode'].replace(
            '    s32 packedX;', '    u8 flags = record[0x2F];\n    s32 packedX;')
        assert all(value != body for value in controls.values())
        with patch.object(drag, 'controls', return_value=controls):
            case.test_10_native32_all_packed_velocity_bits_and_effective_negatives()
    case.test_03_literal_private_raw_public_and_independent_reference()
    case.test_04_fired_fault_prefixes_aliases_and_conditional_reads()
    case.test_11_actual_slot6_wrapper_movement_scalers_and_rng()
    for receipt in sorted(tmp.glob('qualification-*.json')):
        print(receipt.name, receipt.read_text().strip())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
