"""Check the menu particle emitter and its random draw order on MIPS and SDK32."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from verify_menu_burst_pool import BASE, NAME, check
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_burst_emitter_150b82d0_native as native
from tools.tests import game_burst_emitter_150b82d0_oracle as guest

UNIT = 'src/game/menu_particle_burst.c'
OWNER = 'build/src/game/generated_E4070.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and OWNER + '.compact ' in line)
    raw = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [raw, UNIT], cwd=GAME, check=True)
    rom = (GAME / 'conker.us.bin').read_bytes()
    check(raw, rom)
    for i in range(8):
        altered = bytearray(rom[:0x244848])
        altered[0x244828 + 4*i] ^= 1
        try:
            check(raw, altered)
        except ValueError as error:
            assert 'literals differ' in str(error)
        else:
            raise AssertionError(i)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert code == fitted and len(code) == 752 and len(refs) == 31
    assert bindings == {at: [(kind, BASE if name == '.rodata' else name) for kind, name in rows]
                        for at, rows in refs.items()}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[BASE] == 0x8009FD68 and symbols[NAME] == guest.ENTRY
    symbols['.rodata'] = symbols[BASE]
    words = bound_blob(code, refs, symbols)
    at = elf_slot_offset(elf, guest.ENTRY, 752)
    assert struct.pack('>188I', *words) == rom[0xE5780:0xE5A70] == elf[at:at+752]
    assert rom[0xE5228:0xE522C] == struct.pack('>I', 0x0D42E0B4)
    guest.p = tmp
    guest.main([('direct', words, False)])
    source = (GAME / UNIT).read_text()
    (tmp / 'candidate.body').write_text(source[source.index('void ' + NAME + '('):])
    native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
