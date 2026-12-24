"""Check actor water and script flags with the current dispatcher and query helper."""
import csv
import os
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
NAME = 'func_15103430'
ENTRY = 0x15103430
TABLE = 0x80089670


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = (sources / 'generated_1308E0.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    raw = tuple(bound_blob(*payload(obj, NAME), symbols))

    def linked(addr, size):
        offset = elf_slot_offset(elf, addr, size)
        pos = addr - 0x15000000 + 0x2D4B0 if addr < 0x80000000 else addr - 0x80000000 + 0x1A4AC0
        data = elf[offset:offset+size]
        assert data == rom[pos:pos+size] and len(data) == size
        return data

    slot = linked(ENTRY, 608)
    retail = struct.unpack_from('>149I', rom, 0x1308E0)
    assert raw == retail and slot[596:] == bytes(12)
    assert raw[25] == 0x1462000F and raw[127] == 0x14620010
    table = linked(TABLE, 192)
    assert struct.unpack('>48I', table).count(ENTRY) == 1
    assert struct.unpack_from('>I', table, 15 * 4)[0] == ENTRY
    linked(0x15130230, 68)
    (tmp / 'original-callback-table-v11.bin').write_bytes(table)
    (tmp / 'original-func_1509BE40.bin').write_bytes(linked(0x1509BE40, 368))
    bank = GAME / 'build/game-next-function-15103430-n390-private'
    (tmp / 'providers-v11.json').write_bytes((bank / 'providers-v11.json').read_bytes())

    def extract(text, signature):
        start = text.index(signature)
        return text[start:text.index('\n}', start)+2] + '\n'

    caller = (GAME / 'src/game/generated_15D6E0.c').read_text()
    helper = (GAME / 'src/game_C8950.c').read_text()
    (tmp / 'original-caller-source-v11.c').write_text(extract(caller, 'void func_15130230(s32 arg0, s32 arg1) {'))
    (tmp / 'original-query-body-v11.c').write_text(extract(helper, 's32 func_1509BE40(s32 count, ...) {'))
    (tmp / 'selected-v12.c').write_text(source)
    os.environ['CBFD_ACTOR_WATER_SCRIPT_FLAGS_15103430_OUT'] = str(tmp)
    from tools.tests import game_actor_water_script_flags_15103430_match_guest as guest
    from tools.tests import game_actor_water_script_flags_15103430_match_native as native
    streams = (retail, raw, struct.unpack_from('>149I', slot))
    with patch.object(guest, 'streams', return_value=streams):
        guest.main()
    with (patch.object(native, 'B', ROOT), patch.object(native, 'SYMBOLS', symbols),
          patch.object(native, 'streams', return_value=streams)):
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
