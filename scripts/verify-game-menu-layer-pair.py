"""Check both menu layers from the current owner, object, dispatcher and US image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_menu_layers_150b77a8_oracle as guest
from tools.tests import game_menu_layers_150b77a8_native as native

UNIT = 'src/game/generated_E4070.c'
NAME = 'func_150B77A8'


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    assert len(code) == 372 and len(refs) == 15
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))

    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    offset = elf_slot_offset(elf, guest.ENTRY, 372)
    programs = [('retail', list(struct.unpack_from('>93I', rom, 0xE4C58))),
                ('raw', list(bound_blob(code, refs, symbols))),
                ('linked', list(struct.unpack_from('>93I', elf, offset)))]
    assert programs[0][1] == programs[1][1] == programs[2][1]

    owner = (GAME / UNIT).read_text()
    start = owner.index('void ' + NAME + '(void) {')
    (tmp / 'proposed-owner.c').write_text(owner)
    (tmp / 'candidate.body').write_text(owner[start:owner.index('\n}', start)+2])
    # Use today's images and compiled streams in place of the old guarded fixture.
    with patch.multiple(guest, f=GAME.parent, p=tmp, streams=lambda: programs):
        from tools.tests import game_menu_layers_150b77a8_callers as callers
        result = guest.main()
        assert result['passes'] and all(row['coverage'] == 93 for row in result['streams'])
        print('Access prefixes', result['exact_access_prefixes'])
        assert callers.main()['passes']
        report = native.main()
        assert report['passes']
        print('Native cases per profile', report['cases_per_positive_run'])


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
