"""Replay the directional emitter against the current owner, caller and US image."""
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

ENTRY = 0x150E68B0
NAME = 'func_150E68B0'


def verify(owner, raw, elf):
    image = elf.read_bytes()
    rom = (ROOT/'conker/conker.us.bin').read_bytes()
    symbols = {n: s[1] for _, n, s, _ in symbol_rows(image) if n}
    assert symbols[NAME] == ENTRY

    def words(address, count):
        size = 4*count
        off = elf_slot_offset(image, address, size)
        pos = address - 0x15000000 + 0x2D4B0
        assert image[off:off+size] == rom[pos:pos+size]
        return struct.unpack_from(f'>{count}I', image, off)

    code, refs = payload(raw, NAME)
    assert len(refs) == 24
    actual = tuple(bound_blob(code, refs, symbols))
    assert actual == words(ENTRY, 181)
    caller = words(0x150A25D4, 110)
    print('181 direct emitter words and 110 caller words verified')
    return actual, caller


if __name__ == '__main__':
    base = ROOT/'conker'
    unit = 'src/game/generated_113D60.c'
    obj = 'build/' + unit + '.o'
    assert ',func_150E68B0,' not in (base/'retail_word_patches.us.csv').read_text()
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=base, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and line.endswith(' -o '+obj+'.compact '+unit)]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        raw = Path(tmp)/'emitter.o'
        subprocess.run([*cmd[:-2], str(raw), unit], cwd=base, check=True)
        verify(base/unit, raw, base/'build/conker.us.elf')
