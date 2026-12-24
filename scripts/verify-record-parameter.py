"""Check the record parameter updater against the retail slots."""
from pathlib import Path
import csv
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import test_game_record_parameter_150a2940_match as updater
from tools.tests import game_particle_ring_tick_150b40e8_guest as guest

GAME = ROOT / 'conker'


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        guarded = {row[1] for row in csv.reader(stream)}

    def compile_slot(unit, name, count):
        assert name not in guarded
        source = (sources / ('generated_' + unit + '.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, name)
        address = int(name[5:], 16)
        assert symbols[name] == address
        start = address - 0x15000000 + 0x2D4B0
        off = elf_slot_offset(elf, address, count * 4)
        raw = list(guest.bound_blob(*guest.payload(obj, name), symbols))
        linked = list(struct.unpack_from(f'>{count}I', elf, off))
        retail = list(struct.unpack_from(f'>{count}I', rom, start))
        assert raw == linked == retail
        return source, obj, raw, linked, retail

    case = updater.RecordParameterTests()
    case.root, case.out, case.rom, case.receipts = ROOT, tmp, rom, {}
    source, obj, case.raw, case.words, case.truth = compile_slot('CDE80', 'func_150A2940', 34)
    start = source.index('void func_150A2940(')
    body = source[start:source.index('\n}', start) + 2]
    assert updater.source is updater.guest.source
    with patch.object(updater.source, 'SELECTED', body):
        case.test_05_native32_SDK_layout_and_effective_negative_controls()
    case.test_03_retail_caller_window_and_pointer_census()
    case.test_04_all_executed_memory_fault_prefixes()
    case.test_02_ordered_model_full_width_sentinels_and_aliases()
    print(case.receipts)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
