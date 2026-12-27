"""Verify the attachment effect frame, sample locations and linked retail code."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_151C5280'
ENTRY = 0x151C5280
OBJ = 'build/src/game/generated_1F2730.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    command = next(shlex.split(line) for line in plan.splitlines()
                   if '/cc -c ' in line and OBJ + '.compact ' in line)
    raw = tmp / 'raw.o'
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == len(fitted) == 776 and refs == sites and len(refs) == 20
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    changed = {i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != sites.get(i)}
    assert changed == {int(r['offset'], 16) for r in rows}
    assert len(changed) == len(rows) == 2
    for row in rows:
        i = int(row['offset'], 16)
        assert struct.unpack_from('>I', code, i)[0] == int(row['expected'], 16)
        assert struct.unpack_from('>I', fitted, i)[0] == int(row['replacement'], 16)

    # IDO spills length to its retail slot. Only width needs a stack adjustment.
    assert changed == {0x1C4, 0x228}
    assert struct.unpack_from('>I', code, 0x1CC)[0] == 0xE7A0008C
    assert struct.unpack_from('>I', code, 0x24C)[0] == 0xC7B0008C
    assert struct.unpack_from('>I', code)[0] == 0x27BDFF20
    assert struct.unpack_from('>I', code, 0x2FC)[0] == 0x27BD00E0
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    offset = elf_slot_offset(elf, ENTRY, len(code))
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(len(code))
    assert struct.pack('>194I', *bound_blob(fitted, sites, symbols)) == retail
    assert elf[offset:offset+len(code)] == retail
    print(f'{NAME} matched all 194 linked words with {len(rows)} guards')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
