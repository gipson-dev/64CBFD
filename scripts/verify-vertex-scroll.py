"""Verify direct vertex scrolling and the viewport switch in separate compilation units."""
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
NAME = 'func_1510C8A8'
ENTRY = 0x1510C8A8
SCALE = 0x800A2CC0


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
        assert 'func_1510B9D0' not in {row[1] for row in rows}
    source = (sources / 'generated_138520.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    pool = sections(obj)['.rodata'][1]
    base, data = sections(path)['.game_data']
    assert pool[:4] == data[SCALE-base:SCALE-base+4] == bytes.fromhex('38c90fdb')
    assert symbols[NAME] == ENTRY and symbols['D_800A2CC0'] == SCALE
    raw = tuple(bound_blob(*payload(obj, NAME), {**symbols, '.rodata': SCALE}))
    viewport = (sources / 'viewport_renderer.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, viewport, 'func_1510B9D0')
    pool = sections(obj)['.rodata'][1]
    switch, refs = payload(obj, 'func_1510B9D0')
    assert refs[0x168] == [('R_MIPS_HI16', '.rodata')]
    assert refs[0x170] == [('R_MIPS_LO16', '.rodata')]
    assert switch[0x170:0x174] == bytes.fromhex('8c2a0000')
    _, functions, _ = parse_object(obj)
    start = functions['func_1510B9D0']['value']
    offsets = [x for x, _ in struct.iter_unpack('>II', sections(obj)['.rel.rodata'][1])]
    assert sorted(offsets) == list(range(0, 140, 4))
    table = b''.join(struct.pack('>I', x - start + 0x1510B9D0)
                     for x in struct.unpack_from('>35I', pool, 0))
    at = symbols['jtbl_800A2C2C'] - base
    assert table == data[at:at+140]
    padded = GAME / 'build/src/game/generated_138520.c.o'
    text, bindings = payload(padded, 'func_1510B9D0')
    translated = {i: [(k, 'jtbl_800A2C2C' if sym == '.rodata' else sym) for k, sym in items]
                  for i, items in refs.items()}
    assert switch == text and len(refs) == 100
    assert list(translated.items()) == list(bindings.items())
    words = bound_blob(text, bindings, symbols, elf_order=True)
    assert struct.pack('>356I', *words) == rom[0x138E80:0x138E80+1424]
    caller = 0x151749F8
    for addr, length in ((ENTRY, 616), (0x1510B9D0, 1424), (caller, 172)):
        off = elf_slot_offset(elf, addr, length)
        pos = addr - 0x15000000 + 0x2D4B0
        assert elf[off:off+length] == rom[pos:pos+length]
        if addr == ENTRY:
            linked = struct.unpack_from('>151I', elf, off)
            retail = struct.unpack_from('>151I', rom, pos)
            assert raw == linked == retail and elf[off+604:off+616] == bytes(12)
        if addr == caller:
            (tmp / 'original-caller.bin').write_bytes(rom[pos:pos+length])
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert [i for i in range(0, len(rom), 4) if struct.unpack_from('>I', rom, i)[0] == jal] == [0x1A1ED4]

    # Use the Note 3033 behavioral fixtures with today's compiler, ELF and retail streams.
    os.environ['CBFD_VERTEX_SCROLL_1510C8A8_OUT'] = str(tmp)
    from tools.tests import game_vertex_scroll_1510c8a8_match_guest as guest
    from tools.tests import game_vertex_scroll_1510c8a8_match_native as native
    with patch.object(guest, 'streams', return_value=(retail, raw, linked)), patch.object(guest, 'SYMBOLS', symbols):
        guest.main()
    # Only the scroll declarations and function belong in the isolated SDK harness.
    start = source.index('typedef struct {\n    s16 s, t;')
    end = source.index('/* Preserve the base texture coordinates', start)
    body = source.index('/* Apply a circular texture offset', end)
    stop = source.index('\n}', body) + 2
    (tmp / 'selected-v12.c').write_text(source[start:end] + source[body:stop] + '\n')
    with patch.object(native, 'B', ROOT):
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
