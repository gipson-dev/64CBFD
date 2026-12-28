"""Verify trail spray packet stores, relocation guards and linked retail code."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_150D4D58'
ENTRY = 0x150D4D58
OBJ = 'build/src/game/generated_100810.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    command = next(shlex.split(line) for line in plan.splitlines()
                   if '/cc -c ' in line and OBJ + '.compact ' in line)
    raw = tmp / 'generated_100810.c.o.compact'
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    subprocess.run([sys.executable, GAME.parent / 'scripts/verify-game-effect-pools.py',
                    'D_800A0A18', raw], check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == len(fitted) == 972 and len(refs) == len(sites) == 28
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    # Bind the compact literal pool before comparing it with fitted references.
    assert symbols['D_800A0A18'] == 0x800A0A18
    symbols['.rodata'] = symbols['D_800A0A18']
    direct = bound_blob(code, refs, symbols, elf_order=True)
    linked = bound_blob(fitted, sites, symbols, elf_order=True)
    changed = {4 * i for i, (x, y) in enumerate(zip(direct, linked)) if x != y}
    # Padding may rename the pool base but must retain all unguarded addends.
    mapped = {i: [(kind, 'D_800A0A18' if name == '.rodata' else name)
                  for kind, name in entries] for i, entries in refs.items()}
    assert changed == {i for i in range(0, len(code), 4)
                       if code[i:i+4] != fitted[i:i+4] or mapped.get(i) != sites.get(i)}
    assert changed == {int(r['offset'], 16) for r in rows}
    assert len(changed) == len(rows) <= 45
    for row in rows:
        i = int(row['offset'], 16)
        assert struct.unpack_from('>I', code, i)[0] == int(row['expected'], 16)
        assert struct.unpack_from('>I', fitted, i)[0] == int(row['replacement'], 16)

    # The six stores to packet offsets 60, 63, 64, 65, 5C and 66 must emit directly.
    assert changed.isdisjoint(range(0x1A4, 0x1BC, 4))
    offset = elf_slot_offset(elf, ENTRY, len(code))
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(len(code))
    assert struct.pack('>243I', *linked) == retail
    assert elf[offset:offset+len(code)] == retail
    print(f'{NAME} matched all 243 linked words with {len(rows)} guards')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
