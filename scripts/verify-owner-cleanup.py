"""Check the two registered resource cleanup callbacks directly from production C."""
from unittest.mock import patch
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_cleanup_pair_native as native, game_cleanup_pair_oracle as oracle

OWNER = 'src/game/generated_1F4650.c'
SLOTS = {0x151C94D4: 0x22E9D0, 0x151C95D8: 0x22EA04}


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        names = {f'func_{addr:X}' for addr in SLOTS}
        assert names.isdisjoint(r['function'] for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line.split(" && ")[0])[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    programs = {}
    bodies = {}
    text = source.read_text()
    count = 65
    for addr, registration in SLOTS.items():
        assert struct.unpack_from('>I', rom, registration)[0] == addr
        name = f'func_{addr:X}'
        code, refs = payload(raw, name)
        assert len(code) == 4 * count and len(refs) == 13
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        programs[name] = retail, tuple(words), struct.unpack_from('>65I', elf, pos)
        start = text.index(f'void {name}(u8 *owner) {{')
        bodies[name] = text[start:text.index('\n}', start) + 2]
    print(oracle.qualify(programs))
    # Exercise the installed bodies in place of the historical guarded drafts.
    with patch.object(native.source, 'selected_bodies', return_value=bodies):
        print(native.qualify(GAME.parent, tmp))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
