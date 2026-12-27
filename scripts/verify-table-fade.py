"""Verify the table fade callback against IDO, the linked image and the retail ROM."""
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
from tools.tests import test_game_table_fade_callback as native
from tools.tests import test_game_table_fade_match as guest

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_1516F024'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 412 and len(refs) == 16
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>103I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.source.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 412] == rom[0x19C4D4:0x19C670]
    print('All 103 words and 16 relocation sites match without guards.')
    start = text.index('s32 func_1516F024(')
    body = text[start:text.index('\n}', start) + 2]
    assert struct.unpack_from('>I', rom, 0x231668)[0] == guest.source.ENTRY
    case = guest.TableFadeMatchTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>103I', rom, 0x19C4D4))
    case.words = list(struct.unpack('>103I', raw))
    case.test_02_literal_private_guest_states_and_live_provider_semantics()
    case.test_06_real_helper_chain_and_full_private_aliases()

    # The guarded suite expected raw mismatches. Direct IDO output must now
    # agree with the retail state at every injected memory fault.
    faults = 0
    for memory in (guest.fixture(0, 0, 0), guest.fixture(3, 128, 1),
                   guest.fixture(6, 1, 0, 0xFFFFFFFF)):
        for phase in (0, 8):
            whole = guest.Oracle(case.truth, memory, phase=phase, mode=3).run()
            for fault in range(whole.accesses):
                pair = [guest.Oracle(w, memory, fault=fault, phase=phase, mode=3)
                        for w in (case.words, case.truth)]
                for model in pair:
                    with case.assertRaises(guest.AccessFault):
                        model.run()
                case.assertEqual(guest.state(pair[0]), guest.state(pair[1]))
                faults += 1
    assert faults > 0
    print(faults, 'fault prefix pairs')
    host = native.TableFadeRecoveryTests()
    host.root, host.out = ROOT, tmp
    with patch.object(native.source, 'SELECTED', body):
        assert all(test != body for test in native.controls().values())
        host.test_05_native32_all_intensity_modes_and_live_provider_boundaries()
    for receipt in sorted(tmp.glob('*.json')):
        print(receipt.name, receipt.read_text().strip())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
