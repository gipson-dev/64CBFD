"""Verify the compiler-only sine updater using the original Note 1497 oracles."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_sine_phase_update as phase
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_sine_phase_update as model

GAME = ROOT / 'conker'


def verify(tmp, source, guards):
    with guards.open() as stream:
        assert all(row[1] != phase.FUNCTION for row in csv.reader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, phase.FUNCTION)
    raw, refs = phase.parts(obj)
    assert len(raw) == 152 and refs == phase.BINDINGS
    words = list(bound_blob(raw, refs, model.SYMBOLS))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def slot(address, count):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, count * 4)
        data = elf[pos:pos+count*4]
        assert data == rom[offset:offset+count*4]
        return list(struct.unpack(f'>{count}I', data))

    case = model.SinePhaseUpdateTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>38I', rom, phase.ROM))
    case.images = [words, slot(phase.ENTRY, 38)]
    assert words == case.truth and words[4] == 0x008E8021
    slot(model.CALLER, 41)
    case.connected = {}
    for address, count in ((model.SINE, 104), (model.WRAP, 24)):
        for i, word in enumerate(slot(address, count)):
            case.connected[address + i*4] = word
    case.test_02_scripted_ABI_lifetime_reload_alias_and_private_order()
    case.test_03_actual_connected_retail_sine_and_wrap()
    case.test_04_every_real_access_fault_prefix()
    case.test_08_actual_timer_dispatcher_slot_three()
    start = source.index('typedef u8 ActorBytes11F780')
    body = source[start:source.index('\n}', start)+2]
    with patch.object(phase, 'SELECTED', body):
        case.test_06_native32_separate_typed_caller_and_effective_controls()
    for report in sorted(tmp.glob('*.json')):
        print(report.stem, report.read_text()[:145])


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game/generated_11F780.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
