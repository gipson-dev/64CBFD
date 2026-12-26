"""Verify the direct packed cosine callback with the original motion oracle."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_packed_cosine_motion_match as source
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_packed_cosine_motion_oracle as oracle


def verify(tmp):
    root = GAME.parent
    unit = root / source.SOURCE
    owner = root / source.OBJECT
    text = unit.read_text()
    start = text.index('void ' + source.FUNCTION + '(')
    body = text[start:text.index('\n}', start)+2]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == source.FUNCTION for row in csv.DictReader(stream))
    obj = str(owner.relative_to(GAME))
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + obj + '.compact ' in line)
    raw, standalone = tmp / 'raw.o', tmp / 'standalone.o'
    single = tmp / 'single.c'
    single.write_text(source.HEADERS + body + '\n')
    for path, src in [(raw, cmd[-1]), (standalone, single)]:
        subprocess.run(cmd[:-2] + [path, src], cwd=GAME, check=True)
    objects = [raw, owner, standalone]
    parts = [payload(path, source.FUNCTION) for path in objects]
    assert parts[0] == parts[1] == parts[2]
    code, refs = parts[0]
    assert len(code) == 332 and refs == source.BINDINGS
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    at = source.elf_slot_offset(elf, source.ENTRY, len(code))
    retail = rom[source.ROM:source.ROM+len(code)]
    assert elf[at:at+len(code)] == retail
    assert struct.pack('>83I', *bound_blob(code, refs, oracle.symbols())) == retail
    (tmp / 'before-conker_build_conker.us.elf').write_bytes(elf)
    oracle.r, oracle.o, oracle.source = root, tmp, source

    def programs(i, alias=0):
        symbols = oracle.symbols(i, alias)
        entry = (source.ENTRY, 0x17038000, 0x1F00FFFC)[i]
        # Compare GNU rebinding of each object with the independent relocation model.
        images = [oracle.link(path, f'link-{i}-{alias}-{j}', entry, symbols)
                  for j, path in enumerate(objects)]
        images.extend(bound_blob(*p, symbols) for p in parts[:2])
        assert all(words == images[0] for words in images)
        return symbols, entry, images

    with patch.object(oracle, 'programs', programs):
        result, program = oracle.guest()
        assert result['cases'] == 6144 and oracle.faults(program)['prefixes'] == 140
        assert oracle.connected(program)['cases'] == 1024
        assert oracle.callers(program)['cases'] == 96
        assert oracle.installer()['table_row'] == 59
        oracle.census()
        print('Guest, fault, cosine, both callers and row 59 passed', flush=True)

    # The two lost-snapshot controls deliberately leave their saved values unused.
    native_command = oracle.native_command
    with patch.object(source, 'SELECTED', body), patch.object(
            oracle, 'native_command', lambda opt: native_command(opt) + ['-Wno-unused-but-set-variable']):
        results = oracle.native()
        assert [r['profile'] for r in results] == ['-O0', '-O2', '-O3']
        assert all(r['cases'] == 2048 and r['all_eight_controls_effective'] for r in results)
        print('2048 native cases and eight controls per profile passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
