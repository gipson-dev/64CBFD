"""Verify the current side-offset constructor without historical schedule guards."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_side_effect_constructor_1519f1c8_match as spec
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_side_effect_constructor_1519f1c8_callers as callers
from tools.tests import game_side_effect_constructor_1519f1c8_native as native
from tools.tests import game_side_effect_constructor_1519f1c8_oracle as oracle
from tools.tests import game_side_effect_constructor_1519f1c8_proof as proof

UNIT = 'src/game/generated_1CC440.c'
TARGET = 'build/' + UNIT + '.o'


def replay(tmp, source, ledger):
    with ledger.open() as stream:
        assert all(row['function'] != spec.NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if ' -o ' + TARGET + '.compact ' in line and '/cc -c ' in line]
    raw = tmp / 'constructor.o'
    subprocess.run([*command[:-2], raw, source], cwd=GAME, check=True)
    code, refs = payload(raw, spec.NAME)
    fitted = payload(GAME / TARGET, spec.NAME)
    assert len(code) == 496 and len(refs) == 10 and (code, refs) == fitted
    rom = (GAME / 'conker.us.bin').read_bytes()[spec.ROM:spec.ROM+spec.SIZE]
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    at = elf_slot_offset(elf, spec.ENTRY, spec.SIZE)
    assert elf[at:at+spec.SIZE] == rom
    # The original fixture calls the fitted stream "guarded".
    streams = dict(retail=list(struct.unpack('>124I', rom)),
                   candidate=list(spec.bound_blob(code, refs, spec.symbols())),
                   guarded=list(spec.bound_blob(*fitted, spec.symbols())))
    assert streams['candidate'] == streams['guarded'] == streams['retail']
    text = source.read_text()
    assert spec.PIN['declarations'] in text
    start = text.index('u8 *func_1519F1C8(u8 *state')
    body = text[start:text.index('\n}', start)+2]
    with patch.object(spec, 'OUT', tmp), patch.object(spec, 'programs', return_value=streams), \
            patch.dict(spec.PIN, source=body):
        proof.main()
        native.main()
        callers.main()
        oracle.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        replay(Path(directory), GAME / UNIT, GAME / 'retail_word_patches.us.csv')
