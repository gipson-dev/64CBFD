"""Check the direct actor sound constructor against the US image and sound model."""
import csv
import inspect
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_sound_constructor_15103c14_match as match
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_sound_constructor_15103c14_native as native
from tools.tests import game_sound_constructor_15103c14_oracle as guest


def verify(tmp):
    with (ROOT / match.GUARDS).open() as stream:
        assert not any(row['function'] == match.FUNCTION for row in csv.DictReader(stream))
    source = (ROOT / match.SOURCE).read_text()
    start = source.index('struct127 *func_1505EEF4(s32 key);')
    body = source[start:source.index('\n}', start) + 2]
    obj, _ = compile_owner(ROOT, tmp, source, 'current')
    code, refs = match.payload(obj, match.FUNCTION)
    assert len(code) == 548 and len(refs) == 12
    assert (code, refs) == match.payload(ROOT / match.OBJECT, match.FUNCTION)
    elf = (ROOT / match.ELF).read_bytes()
    symbols = {row[1]: row[2][1] for row in match.symbol_rows(elf)}
    raw = list(match.bound_blob(code, refs, symbols))
    rom = (ROOT / 'conker/conker.us.bin').read_bytes()
    retail = list(struct.unpack_from('>139I', rom, match.ROM))
    linked = list(struct.unpack_from('>139I', elf, match.elf_slot_offset(elf, match.ENTRY, 556)))
    assert retail == linked == raw + [0, 0]
    with patch.object(guest, 'streams', return_value=(retail[:137], raw, linked[:137])):
        print(guest.guest_checks(None))
        print(guest.caller_checks(None))

    # Retarget the historical mutation to the indexed store in the live body.
    harness = inspect.getsource(native.native_checks)
    assert harness.count('*cooldown = ') == 2
    namespace = vars(native).copy()
    exec(harness.replace('*cooldown = ', 'D_800D9AB0[cooldownIndex] = '), namespace)
    with patch.object(match, 'SELECTED', body):
        print(namespace['native_checks'](tmp))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as folder:
        verify(Path(folder))
