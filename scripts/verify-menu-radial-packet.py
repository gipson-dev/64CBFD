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
from tools.tests import game_scaled_radial_150b85c0_oracle as scaled
from tools.tests import game_scaled_radial_150b85c0_native as scaled_native
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from verify_ido_slots import payload

GAME = ROOT / 'conker'


def verify(tmp):
    source = (ROOT / match.SOURCE).read_text()
    obj, _ = match.compile_owner(ROOT, tmp, source, 'current')
    raw = guest.words(obj)
    rom = (GAME / 'conker.us.bin').read_bytes()
    truth = struct.unpack_from('>142I', rom, match.ROM)
    assert tuple(raw) == truth
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] in (match.NAME, 'func_150B85C0')
                       for row in csv.DictReader(stream))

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

    symbols = {name: row[1] for _, name, row, _ in symbol_rows(linked) if name}
    for name, words, count in [(match.NAME, 142, 21), ('func_150B85C0', 119, 7)]:
        code, refs = payload(obj, name)
        assert len(code) == words * 4 and len(refs) == count
        assert (code, refs) == payload(padded, name)

    # The scaled variant is called directly by the actor burst routine.
    offset = match.elf_slot_offset(linked, scaled.ENTRY, 476)
    assert rom[0xE5A70:0xE5C4C] == linked[offset:offset + 476]
    programs = [('retail', list(struct.unpack_from('>119I', rom, 0xE5A70)))]
    for label, path in [('raw', obj), ('fitted', padded)]:
        words = bound_blob(*payload(path, 'func_150B85C0'), symbols)
        assert words == programs[0][1]
        programs.append((label, words))
    with patch.object(scaled, 'p', tmp), patch.object(scaled, 'f', ROOT):
        from tools.tests import game_scaled_radial_150b85c0_callers as parent
        assert scaled.main(programs)['passes']
        with patch.object(scaled, 'streams', lambda: programs):
            assert parent.main()['passes']
        (tmp / 'candidate.body').write_text(body(source, 'func_150B85C0'))
        assert scaled_native.main()['passes']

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
