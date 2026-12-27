"""Check both wave surface dispatch sites and the installed texture rotation slots."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload, compile_literal_slot
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_wave_surface_1511cb44_native as native


def verify(source, manifest):
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    code, refs = payload(GAME / 'build/src/game/generated_142560.c.o', 'func_1511CB44')
    assert len(code) == 2128 and len(refs) == 31
    start = elf_slot_offset(elf, 0x1511CB44, len(code))
    installed = struct.pack('>532I', *bound_blob(code, refs, symbols))
    assert installed == elf[start:start + len(code)]

    native.check(source, GAME)
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        raw = Path(tmp) / 'wave.bin'
        direct, relocations = compile_literal_slot(
            Path(tmp), 'build/src/game/generated_142560.c.o', 'wave_surface',
            'D_800A3200', (0.81, 12000.), 0x1511CB44, 2128)
        assert (direct, relocations) == (code, refs)
        assert installed == (GAME / 'conker.us.bin').read_bytes()[0x149FF4:0x14A844]
        native.compile_raw(source, GAME, raw, manifest)
        assert raw.read_bytes() == installed
        guest = GAME.parent / 'tools/tests/game_wave_surface_1511cb44_guest.py'
        subprocess.run([sys.executable, '-B', guest, raw], check=True)


if __name__ == '__main__':
    verify(GAME / 'src/game/generated_142560.c', GAME / 'retail_word_patches.us.csv')
