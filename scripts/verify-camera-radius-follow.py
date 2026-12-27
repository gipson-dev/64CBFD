"""Check the camera radius dispatch, direct IDO frame and complete retail slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OWNER = 'src/game/generated_156160.c'
FUNCTION = 'func_15129934'
ENTRY = 0x15129934


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == FUNCTION for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(GAME / obj, FUNCTION)
    assert len(code) == 760 and len(refs) == 18
    assert (code, refs) == (target, bindings)
    words = struct.unpack('>190I', code)
    assert words[0] == 0x27BDFF88 and words[187] == 0x27BD0078
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}

    def original(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset + size]
        assert data == elf[pos:pos + size]
        return data

    assert original(0x1512843C, 8) == struct.pack('>II', 0x0D44A64D, 0)
    linked = struct.pack('>190I', *bound_blob(code, refs, symbols))
    assert linked + bytes(4) == original(ENTRY, 764)
    print('190 direct words, one alignment word, 18 bindings and caller passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
