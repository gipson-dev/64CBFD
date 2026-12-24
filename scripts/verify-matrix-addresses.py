"""Check actor matrix selection and view projection against the retail slots."""
from pathlib import Path
import csv
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import test_game_selected_actor_matrix_match as actor
from tools.tests import test_game_view_projection_family as view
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

    case = actor.SelectedActorMatrixTests()
    case.fresh, case.rom, case.receipt = tmp, rom, {}
    source, _, case.words, _, _ = compile_slot('15F680', 'func_15133A94', 65)
    start, end = function_span(source, actor.source.FUNCTION)
    body = source[start:end]
    assert 'typedef u8 TableBytes15F680[];' in source[:start]
    with patch.object(actor.source, 'SELECTED', 'typedef u8 TableBytes15F680[];\n' + body):
        case.test_04_native32_actual_C_O0_O2_O3_and_six_controls()
    case.test_02_guest_all_selectors_representations_stack_phases_and_gates()
    case.test_03_helper_clobbers_and_source_selection_are_stable()
    case.test_05_callback_registry_and_indirect_caller_contract()
    print(case.receipt, flush=True)

    case = view.ViewProjectionFamilyTests()
    case.out, case.retail, case.raw, case.words = tmp, {}, {}, {}
    child = view.model.CHILD
    source, _, case.raw[child], case.words[child], case.retail[child] = compile_slot(
        '138520', 'func_1510B5F8', 38)
    for address, count in ((view.model.PARENT, 129), (view.model.WRAPPER, 33)):
        off = elf_slot_offset(elf, address, count * 4)
        words = list(struct.unpack_from(f'>{count}I', elf, off))
        assert words == list(struct.unpack_from(f'>{count}I', rom, address - 0x15000000 + 0x2D4B0))
        case.raw[address] = case.words[address] = case.retail[address] = words
    case.test_02_child_float_bits_pages_reloads_and_normalization_alias()
    case.test_03_actual_parent_wrapper_child_connections()
    start, end = function_span(source, 'func_1510B5F8')
    body = source[source.index('typedef u8 TableBytes138520[];'):end]
    records = view.native.vectors()
    assert len(records) == 216
    assert view.native.run(tmp, 'projection', records, child_body=body) == [0, 0]
    witness = next(r for r in records if r['kind'] == 1 and r['index'] == 0 and r['sdk_mode'] == 1)
    for label, changed in {
        'cached': body.replace('D_800BE628', 'cached').replace('    guPerspectiveF(',
            '    u8 *cached = D_800BE628;\n    guPerspectiveF(', 1),
        'scale': body.replace('farPlane, scale);', 'farPlane, scale + 1.0f);'),
        'fov': body.replace('fovY, fovX, nearPlane', 'fovX, fovY, nearPlane'),
    }.items():
        assert changed != body
        result = view.native.run(tmp, label, [witness], child_body=changed)
        assert len(result) == 2 and all(code in (1, 2) for code in result), (label, result)
    print('projection passed', (tmp / 'connections.json').read_text())


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
