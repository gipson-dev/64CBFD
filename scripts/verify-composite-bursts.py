"""Replay both composite bursts against the live IDO build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_composite_preset_150b5a3c_guest as small
from tools.tests import game_composite_preset_150b5a3c_callers as small_callers
from tools.tests import game_composite_preset_150b5a3c_native as small_native
from tools.tests import game_sibling_preset_150b5c38_guest as large
from tools.tests import game_sibling_preset_150b5c38_callers as large_callers
from tools.tests import game_sibling_preset_150b5c38_native as large_native

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_E2DA0.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    obj = tmp / 'owner.o'
    for prefix in ('../ido/', 'python3 ../tools/pad_generated_object.py ', 'mips-linux-gnu-as '):
        line, = [s for s in plan.splitlines() if s.startswith(prefix) and OWNER in s]
        subprocess.run(shlex.split(line.replace(OWNER, str(obj))), cwd=GAME, check=True)
    assert obj.read_bytes() == (GAME / OWNER).read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {r['function'] for r in csv.DictReader(stream)}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    source = GAME / 'src/game/generated_E2DA0.c'
    producer = GAME / 'src/game_981E0.c'
    inputs = dict(selected_source=source.read_text(), selected_producer_source=producer.read_text())
    for guest, callers, native, sites in [(small, small_callers, small_native, 9),
                                         (large, large_callers, large_native, 11)]:
        name = f'func_{guest.ENTRY:08X}'
        assert name not in guards
        out = tmp / name
        for path in ('conker/build/conker.us.elf', 'conker/include/structs.h'):
            dest = out / 'baseline' / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes((ROOT / path).read_bytes())
        code, refs = payload(Path(str(obj) + '.compact'), name)
        assert len(code) == 508 and len(refs) == sites
        assert (code, refs) == payload(obj, name) == payload(GAME / OWNER, name)
        pos = elf_slot_offset(elf, guest.ENTRY, 508)
        offset = guest.ENTRY - 0x15000000 + 0x2D4B0
        linked = elf[pos:pos+508]
        original = rom[offset:offset+508]
        assert linked == original == struct.pack('>127I', *bound_blob(code, refs, symbols))

        # Supply current streams under the five historical fixture names.
        streams = {'normalized-target.o': (linked, {}),
                   'generic.o': payload(GAME / OWNER, name),
                   'generated.o': payload(obj, name),
                   'original-target.o': (original, {}),
                   'owner-candidate.o': (code, refs)}

        def live_payload(path, target):
            assert target == name
            return streams[path.name]

        def installed():
            return (inputs['selected_source'] == source.read_text() and
                    inputs['selected_producer_source'] == producer.read_text())

        with patch.object(guest.p, 'OUT', out), patch.object(guest, 'OUT', out), \
                patch.object(callers, 'o', out), patch.object(guest, 'payload', live_payload), \
                patch.object(guest.p, 'installed', side_effect=installed), \
                patch.dict(guest.p.MANIFEST, inputs):
            guest.main()
            callers.main()
            native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
