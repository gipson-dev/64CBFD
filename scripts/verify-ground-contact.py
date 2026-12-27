"""Check the direct ground-contact build, its callers and retail binding."""
import sys
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_contact_effect_1516a3f4_match as packet


def verify(directory):
    packet.OUT = directory
    from tools.tests import game_contact_effect_1516a3f4_oracle as guest
    from tools.tests import game_contact_effect_1516a3f4_connected as connected
    from tools.tests import game_contact_effect_1516a3f4_native as native
    from tools.tests import game_contact_effect_1516a3f4_faults as faults
    from tools.tests import game_contact_effect_1516a3f4_rebase as rebase

    assert packet.direct_installed()
    result = packet.prepare()
    assert result['installed']
    name = 'func_1516A3F4'
    raw, refs = payload(result['after'], name)
    assert len(raw) == 324 and len(refs) == 7
    assert (raw, refs) == payload(GAME / 'build/src/game/generated_197120.c.o', name)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[name] == guest.ENTRY
    assert all(symbols[key] == value for key, value in guest.S.items())
    pos = elf_slot_offset(elf, guest.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    bound = b''.join(word.to_bytes(4, 'big') for word in bound_blob(raw, refs, symbols))
    assert bound == elf[pos:pos+324] == rom[0x1978A4:0x1978A4+324]
    guest.run()
    connected.run()
    faults.run()
    native.run()
    rebase.run()


if __name__ == '__main__':
    if not __debug__:
        sys.exit('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
