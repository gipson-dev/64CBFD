"""Check the raw asset lookup and its seven direct callers."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game_57FA0.c'
NAME = 'func_1502AC88'
ENTRY = 0x1502AC88

def verify(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+NAME+'=' not in plan
    obj = tmp/'raw.o'
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 636 and len(refs) == 20 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    linked = struct.pack('>159I', *bound_blob(raw, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 636)
    assert linked == elf[at:at+636] == rom[0x58138:0x583B4]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    callers = (0x1502B020, 0x1502B110, 0x1502B5C8, 0x1502B6BC, 0x1502B7F0, 0x1502B8E0, 0x1502B9B4)
    sites = (0x58548, 0x5864C, 0x58AF8, 0x58BEC, 0x58D18, 0x58E00, 0x58ED4)
    for address, site in zip(callers, sites):
        name = f'func_{address:08X}'
        code, bindings = payload(GAME/target, name)
        offset = address-0x14FD2B50
        pos = elf_slot_offset(elf, address, len(code))
        assert elf[pos:pos+len(code)] == rom[offset:offset+len(code)]
        assert bindings[site-offset] == [('R_MIPS_26', NAME)]
        assert rom[site:site+4] == jal
    print(NAME, '159 direct words, 20 bindings, seven linked callers')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
