"""Check the current actor exit effects, both callers and the US slot."""
import csv
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_actor_exit_150c3d5c_recovery as source
from tools.experiments import game_type07_parameter_record_match as factory
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_actor_exit_150c3d5c_callers as callers
from tools.tests import game_actor_exit_150c3d5c_native as native
from tools.tests import game_actor_exit_150c3d5c_oracle as guest

UNIT = 'src/game_EF410.c'


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guarded = {row['function'] for row in csv.DictReader(stream)}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}

    assert source.NAME not in guarded
    code, refs = payload(tmp / 'raw.o', source.NAME)
    assert len(code) == 960 and len(refs) == 14
    assert (code, refs) == payload(GAME / obj, source.NAME)
    raw = list(bound_blob(code, refs, symbols))
    retail = list(struct.unpack_from('>240I', rom, source.ROM))
    assert raw == retail
    for address, size in [(source.ENTRY, 964), (guest.DECODE, 20),
                          (guest.FACTORY, 192), (callers.WINDOW, 48), (callers.WRAPPER, 60)]:
        offset = elf_slot_offset(elf, address, size)
        pos = address - 0x14FD2B50
        assert elf[offset:offset+size] == rom[pos:pos+size]
    assert rom[source.ROM+960:source.ROM+964] == bytes(4)

    # Feed the checked, current owner and helpers to the original behavioral tests.
    (tmp / 'recovered.c').write_text(owner)
    for path in (source.SOURCE, factory.SOURCE):
        dest = tmp / 'production-baseline' / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes((GAME.parent / path).read_bytes())
    with patch.multiple(source, OUT=tmp, programs=lambda: (retail, raw)), \
            patch.object(guest, 'rom', return_value=rom):
        guest.main()
        callers.main()
        # The old fixture predates the named radial emitter fields.
        current = (GAME.parent / factory.SOURCE).read_text()
        end = current.index('} RadialBurstEmitter1E6B40;')
        start = current.rindex('typedef struct {', 0, end)
        declarations = current[start:current.index(';', current.index('void *func_15167A68', end))+1]
        declarations += '\n_Static_assert(sizeof(RadialBurstEmitter1E6B40) == 44, "emitter size");\n'
        with patch.multiple(factory, SELECTED=current, DECLARATIONS=declarations):
            native.main()
    assert json.loads((tmp / 'oracle-report.json').read_text())['visited_retail_words'] == 240


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
