"""Verify the scaled random spray against IDO, the linked image and the retail ROM."""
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
from tools.tests import test_game_scaled_random_spray as spray

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_151709B4'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 472 and len(refs) == 2
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>118I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, spray.source.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 472] == rom[0x19DE64:0x19E03C]
    print('All 118 words and 2 relocation sites match without guards.')
    start = text.index('void func_151709B4(')
    body = text[start:text.index('\n}', start) + 2]
    assert rom[0x19E03C:0x19E040] == elf[pos+472:pos+476] == bytes(4)
    case = spray.ScaledRandomSprayTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>119I', rom, 0x19DE64))
    case.words = list(struct.unpack('>118I', raw))
    case.raw_words = case.words.copy()
    (tmp / 'before-preset_owner').write_text(text)
    (tmp / 'before-elf').write_bytes(elf)

    # The historical harness targets the pre-recovery spelling of three mutations.
    with patch.object(spray.source, 'SELECTED', body):
        controls = spray.controls()
        controls.update({
            'skip-single': body.replace('count <= 0', 'count <= 1'),
            'wrong-z-source': body.replace('directionZ *= scale', 'directionZ = directionX * scale'),
            'missing-escaped-write': body.replace('        directionX *= scale;\n', ''),
        })
        assert all(value != body for value in controls.values())
        with patch.object(spray, 'controls', return_value=controls):
            case.test_10_native32_coordinate_bits_and_escaped_provider_contract()
    case.test_07_three_original_caller_windows_and_word_coordinate_ABI()
    case.test_03_whole_loops_physical_packets_and_escaped_objects()
    case.test_04_fired_fault_prefixes_empty_reads_and_invalid_guest_only_cases()
    case.test_12_actual_direction_trig_factory_and_allocator_chain()
    for receipt in sorted(tmp.glob('qualification-*.json')):
        print(receipt.name, receipt.read_text().strip())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
