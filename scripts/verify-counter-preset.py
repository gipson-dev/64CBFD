"""Verify the counter-gated preset against IDO, the linked image and the retail ROM."""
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
from tools.tests import test_game_counter_preset as native
from tools.tests import test_game_counter_preset_match as guest

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_1516EED4'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 336 and len(refs) == 3
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>84I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.source.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 336] == rom[0x19C384:0x19C4D4]
    print('All 84 words and 3 relocation sites match without guards.')
    start = text.index('void func_1516EED4(')
    body = text[start:text.index('\n}', start) + 2]
    case = guest.CounterMatchTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>84I', rom, 0x19C384))
    case.words = list(struct.unpack('>84I', raw))
    case.test_02_all_private_registers_stack_events_and_branch_delay_lifetimes()
    case.test_03_all_fired_private_fault_prefixes()
    case.test_07_current_real_factory_allocator_chain()

    # The historical native harness exposes backing[64] as a scalar to allow
    # signed-index probes. Its mutation controls expect the original arg names.
    adapted = body.replace('D_800DD2A0[', '(&D_800DD2A0)[')
    for i, name in enumerate(('slot', 'threshold', 'flags', 'context')):
        adapted = adapted.replace(name, 'arg' + str(i))
    host = native.CounterPresetRecoveryTests()
    host.root, host.out = ROOT, tmp
    with patch.object(native.source, 'SELECTED', adapted):
        assert all(test != adapted for test in native.controls().values())
        host.test_04_native32_backed_array_signed_boundaries_and_controls()
    for receipt in sorted(tmp.glob('*.json')):
        print(receipt.name, receipt.read_text().strip())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
