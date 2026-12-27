"""Verify the menu radial callback with retail stack offsets on all paths."""
import csv
import shlex
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_menu_radial_150b879c_match as match
from tools.experiments.game_remaining_donor_candidates import body
from tools.tests import game_menu_radial_150b879c_callers as callers
from tools.tests import game_menu_radial_150b879c_native as native
from tools.tests import game_menu_radial_150b879c_oracle as guest

GAME = ROOT / 'conker'


def verify(tmp):
    source = (ROOT / match.SOURCE).read_text()
    obj, _ = match.compile_owner(ROOT, tmp, source, 'current')
    raw = guest.words(obj)
    rom = (GAME / 'conker.us.bin').read_bytes()
    truth = struct.unpack_from('>142I', rom, match.ROM)
    assert len(raw) == 142
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == match.NAME]
    differences = [i for i, word in enumerate(raw) if word != truth[i]]
    assert differences == [*range(106, 124), 125]
    assert differences == [int(row['offset'], 16)//4 for row in rows]

    # Rebuild the complete production object, including its jump table.
    plan = subprocess.check_output(['make', '-Bn', 'build/src/game/generated_E4070.c.o'],
                                   cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and 'generated_E4070.c.o.compact ' in line)
    burst = tmp / 'burst.o'
    subprocess.run(cmd[:-2] + [burst.relative_to(GAME), 'src/game/menu_particle_burst.c'], cwd=GAME, check=True)
    assembly = tmp / 'packet.s'
    padded = tmp / 'padded-generated.o'
    subprocess.run([sys.executable, '../tools/pad_generated_object.py', obj, 'asm/E4070.s',
                    assembly, '--word-patches', 'retail_word_patches.us.csv',
                    '--filename', 'generated_E4070', '--rodata-symbol', 'jtbl_8009FD00_game',
                    '--literal-object', 'D_8009FD68=' + str(burst)],
                   cwd=GAME, check=True)
    subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', padded, assembly], cwd=GAME, check=True)
    assert padded.read_bytes() == (GAME / 'build/src/game/generated_E4070.c.o').read_bytes()
    linked = (GAME / 'build/conker.us.elf').read_bytes()
    offset = match.elf_slot_offset(linked, match.ENTRY, match.SIZE)
    assert tuple(guest.words(padded)) == truth == struct.unpack_from('>142I', linked, offset)

    # The original raw oracle translates the descriptor pointer by four bytes.
    # All three programs now use the same stack layout, including nested calls.
    state = dict(raw_words=raw, retail_words=truth, rom=rom)
    programs = [(words, False) for words in (raw, truth, guest.words(padded))]
    with patch.object(guest.proof, 'canonical', lambda off, raw: off):
        assert guest.run(state)['cases'] == 3072
    with patch.object(callers, 'programs', lambda state: programs):
        dispatch = callers.run(state)
        assert (dispatch['cases'], dispatch['table_index']) == (195, 25)
        assert callers.factory(state)['cases'] == 80
    with patch.dict(match.PIN, body=body(source, match.NAME)):
        profiles = native.run()['profiles']
        assert set(profiles) == {'-O0', '-O2', '-O3'}
        assert all((p['cases'], p['negative_controls']) == (8192, 17) for p in profiles.values())


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        with patch.object(match, 'OUT', Path(directory)), patch.object(match, 'FROZEN', ROOT):
            verify(Path(directory))
