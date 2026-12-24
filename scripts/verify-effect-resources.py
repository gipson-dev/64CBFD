"""Verify compiler-only fixed effect construction and resource scrolling."""
from pathlib import Path
import csv
import itertools
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_fixed_effect_factory_1513bae8_match as factory
from tools.tests import test_game_resource_scroll_update_1513beb0_match as scroll

GAME = ROOT / 'conker'


def check_creator(case):
    # Note 2156 predates recovery of the creator. Check its live slot below
    # and exercise the original creation and copy windows together.
    g = factory.g
    seen = set()
    for mode, outcome, views, extent in itertools.product((1, 3), (0, 1), (0, 1), (64, 1120, 2240)):
        if views and extent == 2240:
            continue
        c = g.Case(connected=mode, outcome=outcome, views=views, extent=extent)
        seen.update(case.compare(c)[0].visits)
    for entry, count in ((g.CREATE, 110), (g.COPY, 11)):
        assert set(range(entry, entry + count*4, 4)) <= seen


def verify(tmp, source, guards):
    elf_path = GAME / 'build/conker.us.elf'
    elf = elf_path.read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        guarded = {row[1] for row in csv.reader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, 'game_168A90')
    start = source.index('typedef u8 ResourceBytes168A90')
    typedef = source[start:source.index(';', start)+1] + '\n'

    def slot(entry, size):
        offset = entry - 0x15000000 + 0x2D4B0 if entry >= 0x15000000 else entry - 0x10000000
        at = elf_slot_offset(elf, entry, size)
        linked = elf[at:at+size]
        assert linked == rom[offset:offset+size]
        return linked

    slot(factory.g.CREATE, 440)
    slot(factory.g.COPY, 44)
    slot(factory.g.CALLER, 72)
    for suite, case, count in ((factory, factory.FixedEffectTests(), 69),
                               (scroll, scroll.ResourceScrollTests(), 107)):
        entry = suite.g.ENTRY
        name = f'func_{entry:08X}'
        assert name not in guarded and symbols[name] == entry
        case.root, case.out, case.rom = ROOT, tmp, rom
        case.q = {'predecessor_elf': elf_path}
        case.receipts = {}
        case.words = list(struct.unpack(f'>{count}I', slot(entry, count*4)))
        case.truth = list(struct.unpack_from(f'>{count}I', rom, entry-0x15000000+0x2D4B0))
        direct = list(bound_blob(*payload(obj, name), symbols))
        assert direct == case.words == case.truth
        first, last = function_span(source, name)
        with patch.object(suite.c, 'SELECTED', typedef + source[first:last]):
            if suite is factory:
                case.raw = direct
                case.test_02_descriptor_payload_handle_and_guest_aliases()
                check_creator(case)
                case.test_04_complete_original_caller_and_census()
                case.test_05_fired_fault_prefixes_private_frames()
                case.test_06_native32_SDK_and_effective_compiled_negatives()
            else:
                assert slot(entry+428, 4) == bytes(4)
                case.compact = direct
                case.test_02_float32_model_strict_endpoints_live_reads_and_aliases()
                case.test_03_original_complete_angle_wrapper()
                case.test_04_real_callback_table_and_complete_update_dispatcher()
                case.test_05_fired_access_prefixes_and_saved_lifetimes()
                case.test_06_native32_float_fixtures_and_effective_negatives()
        for group, data in case.receipts.items():
            print(name, group, {k: v for k, v in data.items() if type(v) is int}, flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game_168A90.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
