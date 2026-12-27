"""Verify the direct coordinate table initializer and its original caller window."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_coordinate_table_1512abf8_connected as caller
from tools.tests import game_coordinate_table_1512abf8_guest as guest
from tools.tests import game_coordinate_table_1512abf8_native as native

OWNER = 'src/game/generated_157840.c'
FUNCTION = 'func_1512ABF8'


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
    assert len(code) == 348 and len(refs) == 11
    assert (code, refs) == (target, bindings)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    programs = [list(struct.unpack_from('>87I', rom, 0x1580A8)),
                bound_blob(code, refs, symbols), bound_blob(target, bindings, symbols),
                list(struct.unpack_from('>87I', elf, pos))]
    assert all(p == programs[0] for p in programs)
    with patch.object(guest, 'words', return_value=programs):
        guest.run()
        caller.run()
    case = guest.Case(3, 30, 1)
    machine = guest.Machine(programs[1], case, guest.fixture(case)).run()
    reads = [event[1] for event in machine.trace if event[0] == 'R']
    assert reads[:2] == [guest.MODE, guest.PLAYERS]
    assert reads.count(guest.MODE) == reads.count(guest.PLAYERS) == 1
    (tmp / 'after.c').write_bytes(source.read_bytes())
    native.run(tmp)
    print('87 direct words, 11 bindings and retail input read order passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
