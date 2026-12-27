"""Verify the captured-object adapter's complete IDO body and output aliases."""
import csv
import json
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_owner_metadata_adapter_candidates as adapter
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests.test_game_owner_metadata_adapter_match import GameOwnerMetadataAdapterMatchTests

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_1E0560.c')


def verify(tmp, source, manifest):
    (tmp / 'owner_points.h').write_bytes((GAME / OWNER.parent / 'owner_points.h').read_bytes())
    obj, _ = compile_owner(ROOT, tmp, source.read_text(), 'adapter')
    code, refs = payload(obj, adapter.FUNCTION)
    fitted, bindings = payload(GAME / 'build' / OWNER.with_suffix('.c.o'), adapter.FUNCTION)
    assert len(code) == len(fitted) == 356
    assert refs == bindings == {60: [('R_MIPS_26', 'func_1502EC34')],
                               324: [('R_MIPS_26', 'func_151B498C')]}
    with manifest.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == adapter.FUNCTION]
    assert len(rows) == 89
    for i, row in enumerate(rows):
        assert int(row['offset'], 0) == 4 * i
        old, new = struct.unpack_from('>I', code, i * 4)[0], struct.unpack_from('>I', fitted, i * 4)[0]
        assert (old, new) == (int(row['expected'], 0), int(row['replacement'], 0))
        if i in (46, 48, 50, 52):
            # The opacity load and its three stores rename only t8 to v0.
            assert old >> 16 & 31 == 24 and new == old ^ ((24 ^ 2) << 16)
        else:
            assert old == new

    case = GameOwnerMetadataAdapterMatchTests()
    case.root, case.out = ROOT, tmp
    case.coverage, case.cases = [set(), set(), set()], 0
    case.raw = list(bound_blob(code, refs, adapter.SYMBOLS))
    case.fitted = list(bound_blob(fitted, bindings, adapter.SYMBOLS))
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    case.retail = list(struct.unpack_from('>89I', rom, adapter.ROM))
    pos = elf_slot_offset(elf, adapter.ENTRY, 356)
    assert case.fitted == case.retail == list(struct.unpack_from('>89I', elf, pos))
    assert struct.unpack_from('>I', rom, 0x2345D4)[0] == adapter.ENTRY
    case.test_02_all_modes_callback_values_flags_and_complete_memory()
    case.test_03_output_aliases_private_status_and_effective_full_negatives()
    case.test_04_every_private_and_public_fault_prefix_and_unused_words()
    print(case.cases, 'cases per stream', json.loads((tmp / 'faults.json').read_text()))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
