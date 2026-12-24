"""Check the record-position query against the retail slots."""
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
from tools.tests import test_game_record_position_query_match as query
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

    case = query.RecordPositionQueryTests()
    case.out, case.rom = tmp, rom
    source, obj, case.raw, case.words, case.retail = compile_slot('CDE80', 'func_150A3194', 72)
    case.prepared = {'qualified_owner': obj, 'qualified_compact': obj}
    fixture = query.native.source
    body = fixture.SELECTED.replace('offset + (s32)D_800D3098', 'offset + (u32)D_800D3098')
    assert source.count(body) == 1 and body.count('offset + (u32)D_800D3098') == 2
    with patch.object(fixture, 'SELECTED', body):
        case.test_07_SDK_native32_defined_address_math_and_controls()
    case.test_06_independent_GNU_links_and_all_five_bindings()
    case.test_05_all_four_original_callers_and_return_consumers()
    case.test_04_original_provider_box_plane_and_initialized_read_boundary()
    case.test_03_query_table_global_aliases_homes_and_fault_prefixes()
    case.test_02_filters_unsigned_count_float_rounding_and_mutable_queries()
    for report in sorted(tmp.glob('match-*.json')):
        print(report.stem, report.read_text().strip())


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
