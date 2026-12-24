"""Verify animation effect dispatch and the launch switches after constant reordering."""
import csv
import os
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / 'conker'
NAME = 'func_1506DE84'
ENTRY = 0x1506DE84
TABLE = 0x80099D54


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = (sources / 'game_981E0.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    pool = sections(obj)['.rodata'][1]
    base, data = sections(path)['.game_data']
    assert symbols[NAME] == ENTRY and symbols['jtbl_80099D54_game'] == TABLE
    raw = tuple(bound_blob(*payload(obj, NAME), {**symbols, '.rodata': TABLE}))
    for name, at, addend, target in (
            ('func_1506C460', 0x374, 0x38, 'jtbl_80099C4C_game'),
            ('func_1506C460', 0x934, 0x7C, 'jtbl_80099C98_game'),
            ('func_1506CE6C', 0x298, 0xBC, 'jtbl_80099CE8_game')):
        text, refs = payload(obj, name)
        assert refs[at] == [('R_MIPS_LO16', '.rodata')]
        word = struct.unpack_from('>I', text, at)[0]
        row, = [r for r in rows if r[1] == name and int(r[2], 0) == at]
        assert word == int(row[3], 0) and word & 65535 == addend
        assert row[6] == 'R_MIPS_LO16:' + target
    _, functions, _ = parse_object(obj)
    start = functions[NAME]['value']
    table = b''.join(struct.pack('>I', x - start + ENTRY) for x in struct.unpack_from('>14I', pool))
    assert table == data[TABLE-base:TABLE-base+56]
    for addr, length in ((ENTRY, 616), (0x1506AD30, 580), (0x1506C460, 2572), (0x1506CE6C, 1148)):
        off = elf_slot_offset(elf, addr, length)
        pos = addr - 0x15000000 + 0x2D4B0
        assert elf[off:off+length] == rom[pos:pos+length]
        if addr == ENTRY:
            linked = struct.unpack_from('>154I', elf, off)
            retail = struct.unpack_from('>154I', rom, pos)
            assert raw == linked == retail

    # Replay Note 3032 with the current switch table, walker and dispatch body.
    os.environ['CBFD_ANIMATION_EFFECT_DISPATCH_1506DE84_OUT'] = str(tmp)
    # The next three floats are read by the first two effects.
    (tmp / 'original-switch.bin').write_bytes(data[TABLE-base:TABLE-base+68])
    from tools.tests import game_animation_effect_dispatch_1506de84_match_guest as guest
    from tools.tests import game_animation_effect_dispatch_1506de84_match_native as native
    with patch.object(guest, 'streams', return_value=(retail, raw, linked)), patch.object(guest, 'SYMBOLS', symbols):
        guest.main()
    # Isolate the same source fragments the historical native harness expects.
    end = source.index('\n}', source.index('void func_1506DE84(void) {')) + 2
    (tmp / 'try-v4-local.c').write_text(source[:end] + '\n' + source[source.index('extern f32 D_80099D98,'):])
    native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src', GAME / 'retail_word_patches.us.csv')
