"""Rebuild script acquisition and replay the original caller, guest and SDK32 cases."""
import csv
from pathlib import Path
import runpy
import shlex
import shutil
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_script_node_acquire_1509b5ac_match as source
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game_C8950.c'
NAME = 'func_1509B5AC'
ENTRY = 0x1509B5AC
SUITE = 'tools.tests.game_script_node_acquire_1509b5ac_'


def verify(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+NAME+'=' not in plan
    obj = tmp/'durable-after.o'
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 344 and len(refs) == 13 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))

    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    linked = struct.pack('>86I', *bound_blob(raw, refs, syms, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 344)
    assert linked == elf[at:at+344] == rom[0xC8A5C:0xC8BB4]
    for offset, size in ((0xC8950, 208), (0xCCED8, 4)):
        site = elf_slot_offset(elf, 0x14FD2B50+offset, size)
        assert elf[site:site+size] == rom[offset:offset+size]

    source.link_owner(GAME.parent, tmp, obj, source.OWNER)
    shutil.copyfile(GAME/target, tmp/'durable-padded.o')
    text = (GAME/UNIT).read_text()
    start = text.index('struct248 *'+NAME+'(s32 scriptId, s32 force) {')
    body = text[start:text.index('\n}', start)+2]
    with patch.object(source, 'OUT', tmp), patch.dict(source.MANIFEST, body=body):
        from tools.tests import game_script_node_acquire_1509b5ac_guest as guest
        with patch.object(guest, 'OUT', tmp):
            result = guest.run()
            assert result['cases'] == 2240 and result['stack_aliases'] == 128
            assert result['visited'] == 86 and result['call_paths'] == 4
            runpy.run_module(SUITE+'callers')
            runpy.run_module(SUITE+'native')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
