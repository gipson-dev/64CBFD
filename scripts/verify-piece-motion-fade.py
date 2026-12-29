"""Verify the unguarded piece motion, damping, fade and retirement callback."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_piece_update_1517a1ec_oracle as guest
from tools.tests import game_piece_update_1517a1ec_native as native

C = ROOT / 'conker'
SPEC = guest.source
SOURCE = ROOT / SPEC.SOURCE
LEDGER = C / 'retail_word_patches.us.csv'


def check(tmp):
    with LEDGER.open() as fp:
        assert all(row['function'] != SPEC.NAME for row in csv.DictReader(fp))
    source = SOURCE.read_text()
    raw, _ = compile_owner(ROOT, tmp, source, SPEC.NAME)
    fitted = C / 'build/src/game/generated_1A7260.c.o'
    code, refs = guest.payload(raw, SPEC.NAME)
    assert len(code) == SPEC.SIZE and len(refs) == 5
    assert (code, refs) == guest.payload(fitted, SPEC.NAME)
    elf = (C / 'build/conker.us.elf').read_bytes()
    rom = (C / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    for pc, offset, size in [(SPEC.ENTRY, SPEC.ROM, SPEC.SIZE), (0x15167164, 0x194614, 20)]:
        pos = elf_slot_offset(elf, pc, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
    for index in (8, 12, 89):
        pos = elf_slot_offset(elf, 0x8008B4A8 + 0x34*index, 4)
        assert struct.unpack_from('>I', elf, pos)[0] == SPEC.ENTRY
    original = list(struct.unpack_from('>106I', rom, SPEC.ROM))
    programs = [original]
    for obj in (raw, fitted):
        words = list(guest.bound_blob(*guest.payload(obj, SPEC.NAME), symbols))
        assert words == original
        programs.append(words)
    (tmp / 'selected.c').write_text(source)
    with patch.object(SPEC, 'BUILD', tmp), \
            patch.object(SPEC, 'SELECTED', SPEC.body(source, SPEC.NAME)), \
            patch.object(guest, 'load', return_value=(ROOT, tmp, programs)):
        guest.main()
        native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=C / 'build') as folder:
        check(Path(folder))
