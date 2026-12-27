"""Check the directional particle against retail using the Note 2897 frozen test baseline."""
import csv
from pathlib import Path
import struct
import json
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_directional_particle_150e03f8_models as guest
from tools.tests import game_directional_particle_150e03f8_caller as caller
from tools.tests import game_directional_particle_150e03f8_native as native

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_10CD70.c')
NAME = 'func_150E03F8'


def restore_roles(index, word):
    # In this straight-line interval only the multiplier and speed change registers.
    if not 34 <= index <= 63:
        return word
    op = word >> 26
    if op == 49:  # lwc1
        shifts = (16,)
    elif op == 17 and (word >> 21) & 31 == 16:  # single precision arithmetic
        shifts = (16, 11, 6)
    else:
        return word
    for shift in shifts:
        reg = (word >> shift) & 31
        if reg in (2, 12):
            word ^= (2 ^ 12) << shift
    return word


def native_checks(text):
    # Keep the historical provider's argument checks with today's narrow ABI.
    start = text.rindex('#include "structs.h"', 0, text.index('void ' + NAME + '('))
    body = text[start:text.index('\n}', text.index('void ' + NAME + '(')) + 2]
    provider = native.PROVIDER.replace('void func_151A26EC(', 's32 func_151A26EC(')
    provider = provider.replace('s32 n0,s32 n1,s32 n2,s32 n3,s32 n4,s32 n5,s32 n6,s32 n7,s32 n8,',
                                's16 n0,u8 n1,s16 n2,s16 n3,s16 n4,s8 n5,u8 n6,u8 n7,u8 n8,')
    stop = provider.index('\n}', provider.index('s32 func_151A26EC('))
    provider = provider[:stop] + '\n return 0;' + provider[stop:]
    assert 's16 n0,u8 n1' in provider
    with patch.object(native, 'BODY', body), patch.object(native, 'PROVIDER', provider):
        native.main()


def verify(tmp, source, manifest):
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    target, bindings = payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    assert len(code) == len(target) == 512 and refs == bindings and len(refs) == 22
    raw = struct.unpack('>128I', code)
    expected = struct.unpack('>128I', target)
    assert tuple(restore_roles(i, w) for i, w in enumerate(raw)) == expected
    diffs = {i: (a, b) for i, (a, b) in enumerate(zip(raw, expected)) if a != b}
    assert set(diffs) == {34, 42, 47, 50, 55, 58, 61, 63}
    with manifest.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert len(rows) == 8
    assert {int(r['offset'], 16): (int(r['expected'], 16), int(r['replacement'], 16))
            for r in rows} == {i*4: pair for i, pair in diffs.items()}

    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    pos = elf_slot_offset(elf, guest.ENTRY, 512)
    retail = rom[0x10D8A8:0x10DAA8]
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    assert retail == elf[pos:pos + 512] == struct.pack('>128I', *bound_blob(target, bindings, symbols))
    programs = struct.unpack('>128I', retail), tuple(bound_blob(code, refs, symbols)), tuple(bound_blob(target, bindings, symbols))
    (tmp / 'original-table.bin').write_bytes(rom[0x22E530:0x22E560])
    # The private stack locations now agree directly. Disable the old slot remapping.
    with patch.object(guest.p, 'O', tmp), patch.object(guest.p, 'B', ROOT), \
            patch.object(guest, 'CELLS', {}), patch.object(guest, 'streams', return_value=programs):
        guest.main()
        caller.main()
        assert json.loads((tmp / 'semantic-screen.json').read_bytes())['cases'] == 360
        assert json.loads((tmp / 'caller-qualification.json').read_bytes())['cases'] == 384
        native_checks(text)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder, \
            tempfile.TemporaryDirectory() as scratch, patch.object(tempfile, 'tempdir', scratch):
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
