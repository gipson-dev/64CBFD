"""Verify the two-layer fade renderer against IDO, the linked image and the retail ROM."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
import importlib.util

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_215960.c')
NAME = 'func_151ED09C'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 324 and len(refs) == 13
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>81I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, 0x151ED09C, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 324] == rom[0x21A54C:0x21A690]
    print('All 81 words and 13 relocation sites match without guards.')

    from tools.experiments import game_fade_graphic_151ed09c_match as packet
    packet.OUT = tmp
    packet.MANIFEST['selected_source'] = text
    # The historical harness expects three object names. All refer to the
    # same unpatched object here, so only count each case once.
    for name in ('after', 'generated', 'generic'):
        (tmp / (name + '.o')).symlink_to(obj.resolve())
    from tools.tests import (game_fade_graphic_151ed09c_oracle as oracle,
                             game_fade_graphic_151ed09c_connected as connected,
                             game_fade_graphic_151ed09c_faults as faults)
    oracle.run()
    connected.run()
    faults.run()

    # The combine negative control now targets the SDK macro argument.
    native = (ROOT / 'tools/tests/game_fade_graphic_151ed09c_native.py').read_text()
    old = "'combine':('0xFCFFD3FF','0xFCFFD3FE')"
    assert native.count(old) == 1
    test = tmp / 'native.py'
    test.write_text(native.replace(old, "'combine':('0xFFD3FF','0xFFD3FE')"))
    spec = importlib.util.spec_from_file_location('fade_native', test)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    module.run()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
