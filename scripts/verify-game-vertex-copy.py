"""Check the installed vertex texture-coordinate copy against retail and the Note 4324 fixtures."""
import struct
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_record_pair_copy_match as suite


def main():
    obj = 'build/src/game/generated_6A3D0.c.o'
    name = 'func_1503D804'
    check_compiler({obj: [(name, 384, 7)]}, suffix='.unrolled.compact')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    offset = elf_slot_offset(elf, 0x1503D804, 384)
    start = 0x1503D804 - 0x14FD2B50
    retail = (GAME / 'conker.us.bin').read_bytes()[start:start + 384]
    slot = payload(GAME / obj, name)
    assert struct.pack('>96I', *bound_blob(*slot, symbols)) == retail == elf[offset:offset + 384]

    src = (GAME / 'src/game/generated_6A3D0.c').read_text()
    i = src.index('s32 func_1503D804(s32 identity) {')
    body = src[i:src.index('\n}', i) + 2]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        t = suite.GameRecordPairCopyMatchTests()
        t.root = GAME.parent
        t.out = Path(tmp)
        # Run the legacy harness at its own callback and table addresses.
        assert all(symbols[k] == v for k, v in suite.screen.SYMBOLS.items())
        t.retail = list(struct.unpack('>96I', retail))
        t.raw = list(bound_blob(*slot, symbols))
        type(t)._padded_words = list(struct.unpack_from('>96I', elf, offset))
        t.test_02_identity_gate_present_failure_and_payloads()
        t.test_03_cached_inputs_live_callback_data_and_alias_order()
        with patch.object(suite.screen, 'QUALIFIED', body):
            t.test_09_native32_complete_C_aliases_callbacks_and_all_halfword_values()
        print('Vertex copy compiler, retail, guest and native checks passed')


if __name__ == '__main__':
    main()
