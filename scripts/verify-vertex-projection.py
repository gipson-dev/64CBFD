"""Check per-view vertex projection against the n256 model and installed US build."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments import game_vertex_texture_projection_15109120_match as p
from tools.tests import game_vertex_texture_projection_15109120_models as guest
from tools.tests import game_vertex_texture_projection_15109120_native as native
from tools.tests import game_vertex_texture_projection_15109120_caller as caller
from tools.tests import game_vertex_texture_projection_15109120_normalize as proof


def verify(tmp, source, guards):
    elf = (p.C / 'build/conker.us.elf').read_bytes()
    rom = (p.C / 'conker.us.bin').read_bytes()

    def slot(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        linked = p.elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert len(data) == size and elf[linked:linked+size] == data
        return data

    retail = slot(p.ENTRY, 752)
    assert retail[740:] == bytes(12)
    dispatcher = slot(0x1513B83C, 300)
    assert struct.unpack_from('>I', rom, 0x22E6F8)[0] == p.ENTRY
    obj, _ = compile_owner(ROOT, tmp, source, p.FN)
    raw, refs = p.payload(obj, p.FN)
    # Replay the historical proof in its original operand order. All three
    # unsigned owner additions must already have the retail operand order.
    prior = bytearray(raw)
    for i in (27, 53, 121):
        word = struct.unpack_from('>I', raw, i*4)[0]
        dest = proof.SOURCES.index(i)
        assert word >> 26 == 0 and word & 63 == 33
        assert word == struct.unpack_from('>I', retail, dest*4)[0]
        swap = ((word >> 21) ^ (word >> 16)) & 31
        struct.pack_into('>I', prior, i*4, word ^ (swap << 21) ^ (swap << 16))
    normalized, moved, _ = proof.normalize(bytes(prior), refs)
    expected = tuple(p.bound_blob(normalized, moved, p.SYMBOLS))
    assert struct.pack('>185I', *expected) == retail[:740]

    def instruction(blob, relocations, offset):
        rel = relocations.get(offset, [])
        assert len(rel) <= 1
        return (struct.unpack_from('>I', blob, offset)[0], ':'.join(rel[0]) if rel else '-')

    changes = {}
    for off in range(0, 740, 4):
        before = instruction(raw, refs, off)
        after = instruction(normalized, moved, off)
        if before != after:
            changes[off] = (before, after)
    with guards.open() as stream:
        rows = [r for r in csv.reader(stream) if r[1] == p.FN]
    assert len(rows) == len(changes) == 99
    for row in rows:
        assert changes.pop(int(row[2], 0)) == ((int(row[3], 0), row[5]), (int(row[4], 0), row[6]))

    streams = (struct.unpack('>185I', retail[:740]), tuple(p.bound_blob(raw, refs, p.SYMBOLS)), expected)
    start, end = p.function_span(source, p.FN)
    typedef = source.index('typedef u8 OwnerBytes135D00')
    body = source[typedef:source.index(';', typedef)+1] + '\n' + source[start:end]
    (tmp / 'selected-source.c').write_text(source)
    (tmp / 'original-dispatcher-func_1513B83C.bin').write_bytes(dispatcher)
    with patch.object(p, 'O', tmp), patch.object(guest, 'streams', return_value=streams), \
            patch.object(native, 'body', return_value=body):
        guest.main()
        caller.main()
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=p.C / 'build') as directory:
        verify(Path(directory), (ROOT / p.SRC).read_text(), p.C / 'retail_word_patches.us.csv')
