"""Check the height-sampled region emitter against the US image and native SDK."""
from contextlib import ExitStack
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_region_emitter_151a5660_recovery as source
from tools.tests import game_region_emitter_151a5660_oracle as guest
from tools.tests import game_region_emitter_151a5660_native as native
from tools.tests import game_region_emitter_151a5660_callers as callers
from tools.tests import game_region_emitter_151a5660_return_range as ranges
from tools.tests import game_region_emitter_151a5660_prefix_proof as prefix
from tools.tests import game_region_emitter_151a5660_proof as iteration

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_1D2B10.c.o'


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    assert len(rows) == 33
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {OWNER}.compact ' in s]
    obj = tmp / 'qualified.o'
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, source.NAME)
    fit, bindings = payload(GAME / OWNER, source.NAME)
    assert len(code) == len(fit) == 1612 and len(refs) == len(bindings) == 36
    changed = {i for i in range(0, 1612, 4)
               if code[i:i+4] != fit[i:i+4] or refs.get(i) != bindings.get(i)}
    assert changed == {int(r['offset'], 0) for r in rows}
    for row in rows:
        offset = int(row['offset'], 0)
        assert not row['insert_after'] and row['omit'] == 'false'
        for key, data, relocations in (('expected', code, refs), ('replacement', fit, bindings)):
            assert int(row[key], 0) == struct.unpack_from('>I', data, offset)[0]
            entries = relocations.get(offset, [])
            assert row[key + '_relocations'] == (';'.join(':'.join(pair) for pair in entries) or '-')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    streams = dict(retail=source.retail(), raw=bound_blob(code, refs, symbols),
                   padded=bound_blob(fit, bindings, symbols))
    assert streams['padded'] == streams['retail']
    expected = struct.pack('>403I', *streams['retail'])
    pos = elf_slot_offset(elf, source.ENTRY, 1612)
    assert expected == elf[pos:pos+1612]
    (tmp / 'retail.bin').write_bytes(expected)
    live = (GAME / cmd[-1]).read_text()
    begin = live.index('void ' + source.NAME + '(')
    body = live[begin:live.index('\n}', begin)+2]
    assert source.PIN['declarations'].strip() in live
    with ExitStack() as stack:
        for module in (guest, native, callers, ranges, prefix, iteration):
            stack.enter_context(patch.object(module, 'O', tmp))
        stack.enter_context(patch.dict(source.PIN, body=body))
        stack.enter_context(patch.object(source, 'programs', lambda: streams))
        stack.enter_context(patch.object(source, 'installed',
                                         lambda: body in (ROOT / source.SOURCE).read_text()))
        for module in (ranges, prefix, iteration, guest, callers, native):
            module.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
