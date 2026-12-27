"""Check direct IDO code, caller arguments and surface impact descriptors."""
from contextlib import ExitStack
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body
from tools.tests import game_surface_impact_150b9ed0_factory as factory
from tools.tests import game_surface_impact_150b9ed0_native as native
from tools.tests import game_surface_impact_150b9ed0_oracle as guest

GAME = ROOT / 'conker'
screen = guest.s


class RetailFrame(guest.Oracle):
    """The raw program now uses the same 344-byte frame as the linked one."""

    def __init__(self, words, c, kind='retail', *args, **kwargs):
        super().__init__(words, c, 'retail', *args, **kwargs)


def verify(tmp, source_path, manifest):
    with manifest.open() as stream:
        assert not any(row['function'] == screen.NAME for row in csv.DictReader(stream))
    source = source_path.read_text()
    obj, _ = screen.compile_owner(ROOT, tmp, source, 'current')
    code, refs = screen.payload(obj, screen.NAME)
    owner = GAME / 'build/src/game/generated_E7380.c.o'
    assert (code, refs) == screen.payload(owner, screen.NAME)
    assert len(code) == 1164 and len(refs) == 33
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    addresses = {row[1]: row[2][1] for row in screen.symbol_rows(elf)}
    raw = tuple(screen.bound_blob(code, refs, addresses))
    truth = struct.unpack_from('>291I', rom, screen.ROM)
    offset = screen.elf_slot_offset(elf, screen.ENTRY, screen.SIZE)
    linked = struct.unpack_from('>291I', elf, offset)
    assert raw == truth == linked and raw[0] == 0x27BDFEA8
    assert struct.unpack_from('>I', rom, 0x860A8)[0] == 0x0C000000 | ((screen.ENTRY >> 2) & 0x3FFFFFF)
    state = dict(raw_words=raw, retail_words=truth, rom=rom)
    layout = guest.layout

    def linked_stream(words):
        assert tuple(words) == linked
        return linked

    # Select retail addresses for the fixtures too. Feed the actual ELF to the
    # factory test in place of its historical normalized program.
    with ExitStack() as stack:
        stack.enter_context(patch.object(screen, 'OUT', tmp))
        stack.enter_context(patch.object(factory.s, 'OUT', tmp))
        stack.enter_context(patch.object(factory.s, 'FROZEN', ROOT))
        stack.enter_context(patch.object(guest, 'layout', lambda home, kind: layout(home, 'retail')))
        stack.enter_context(patch.object(guest, 'Oracle', RetailFrame))
        stack.enter_context(patch.object(factory.s.normalizer, 'derive', linked_stream))
        stack.enter_context(patch.dict(screen.PIN, body=body(source, screen.NAME)))
        report = native.run(state)
        assert (report['cases_per_positive_run'], report['positive_runs'],
                report['effective_negatives']) == (1024, 3, 10)
        assert guest.run(state)['cases_per_stream'] == 1792
        assert guest.caller(state)['cases'] == 576
        assert factory.run(state)['cases'] == 192


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), ROOT / screen.SOURCE, GAME / 'retail_word_patches.us.csv')
