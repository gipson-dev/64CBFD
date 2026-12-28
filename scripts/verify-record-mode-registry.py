"""Check the record registry's unpatched register allocation against the US slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OBJ = 'build/src/game/generated_14CE30.c.o'
NAME = 'func_1511F990'
ENTRY = 0x1511F990


def verify():
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OBJ + '.compact ' in line]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        obj = Path(tmp) / 'registry.o'
        subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
        reset = 'func_1511F980'
        assert payload(obj, reset) == payload(GAME / OBJ, reset)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert refs == bindings and len(refs) == 12
    assert raw == fitted and len(raw) == 162 * 4
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as f:
        guards = [r for r in csv.DictReader(f) if r['function'] == NAME]
    assert not guards
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    syms = {name: info[1] for _, name, info, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, ENTRY, len(raw))
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(ENTRY - 0x15000000 + 0x2D4B0)
        truth = rom.read(len(raw))
        jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
        for offset in (0x145E74, 0x1463E8, 0x148608):
            rom.seek(offset)
            site = elf_slot_offset(elf, 0x15000000 + offset - 0x2D4B0, 4)
            assert elf[site:site+4] == rom.read(4) == jal
    assert syms[NAME] == ENTRY and elf[at:at+len(raw)] == truth
    assert list(bound_blob(fitted, refs, syms)) == list(struct.unpack('>162I', truth))
    print('Record registry verified: 162 words, 12 bindings, zero guards')


if __name__ == '__main__':
    verify()
