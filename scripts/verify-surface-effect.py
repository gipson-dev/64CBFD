"""Check emitSurfaceSample against the US image and Note 2751 behavioral models."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_effect_surface_dispatcher_150f695c_native as native
from tools.tests import game_effect_surface_dispatcher_150f695c_guest as guest
from verify_ido_slots import compile_literal_slot

GAME = ROOT / 'conker'
ENTRY = 0x150F695C
NAME = 'func_150F695C'


def verify(tmp):
    owner = 'build/src/game/generated_1228D0.c.o'
    raw, refs = compile_literal_slot(tmp, owner, 'surface_effect', 'D_800A1B74', 0.6, ENTRY, 412)
    assert (raw, refs) == payload(GAME / owner, NAME) and len(refs) == 12
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}

    def retail(address, size):
        offset = (address - 0x80082B20 + 0x2275E0 if address >= 0x80000000
                  else address - 0x15000000 + 0x2D4B0)
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return rom[offset:offset+size]

    assert retail(0x800A1B74, 4) == struct.pack('>f', 0.6)
    assert retail(0x80089B38 + 8*4, 4) == struct.pack('>I', ENTRY)
    retail(0x15134E48, 1188)
    slot = retail(ENTRY, 420)
    assert slot[412:] == bytes(8)
    original = list(struct.unpack('>103I', slot[:412]))
    candidate = list(bound_blob(raw, refs, symbols))
    assert candidate == original

    # Feed the historical harness the verified live unit and both independent streams.
    source = GAME / 'src/game/surface_effect.c'
    selected = tmp / 'selected-source.c'
    actor = Path('conker/src/game/generated_71820.c')
    fixture = tmp / 'baseline' / actor
    fixture.parent.mkdir(parents=True)
    fixture.write_bytes((ROOT / actor).read_bytes())
    selected.write_bytes(source.read_bytes())

    def installed():
        return selected.read_bytes() == source.read_bytes()

    def prepare():
        assert installed() and (raw, refs) == payload(GAME / owner, NAME)

    with patch.object(native, 'O', tmp), patch.object(guest, 'O', tmp), \
            patch.object(native.target_packet, 'prepare', prepare), \
            patch.object(native.target_packet, 'installed', installed), \
            patch.object(native.objects, 'original', return_value=original), \
            patch.object(guest.objects, 'bound', return_value=candidate):
        guest.main()
        native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
