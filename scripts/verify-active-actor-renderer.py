"""Verify direct IDO, descriptor callers and SDK32 for the active actor renderer."""
import json
import os
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
UNIT = 'src/game/generated_15F680.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def exercise(tmp, words):
    (tmp / 'selected-v17.c').write_bytes((GAME / UNIT).read_bytes())
    for label, offset, size in [('callback-table', 0x22E464, 12),
                                ('descriptor-table-v22', 0x22FF68, 101 * 52)]:
        (tmp / f'original-{label}.bin').write_bytes(ROM[offset:offset+size])
    windows = {}
    for key, start, size in [('1', 0x151677D8, 144), ('2', 0x15167894, 64)]:
        windows[key] = dict(start=hex(start), end=hex(start + size),
                            words=struct.unpack(f'>{size//4}I', linked(start, size)))
    (tmp / 'original-draw-windows-v22.json').write_text(json.dumps(windows))
    with patch.dict(os.environ, {'CBFD_ACTOR_DISPLAY_15132B80_OUT': str(tmp),
                                 'CBFD_ACTOR_DISPLAY_15132B80_LIVE': '1'}):
        from tools.tests import game_actor_display_renderer_15132b80_match_model as model
        from tools.tests import game_actor_display_renderer_15132b80_match_connected as caller
        from tools.tests import game_actor_display_renderer_15132b80_match_native as native
    assert model.O == tmp and model.SYMBOLS == SYMS
    cases = list(model.cases())
    for case in cases:
        model.check(words, case)
    assert len(cases) == 1288
    count = 0
    with patch.object(model, 'effect', caller.linked_effect):
        for column, window, seed, mode, view, flags, selector, budget in itertools.product(
                (25, 72), (1, 2), (0, 255), (0, 15), (-32768, -1, 0, 32767),
                (0, 0x250800, 0x251000), (-1, 0, 2), (0, 1000)):
            case = model.Case(seed=seed, flags=flags, alpha=seed, selector=selector,
                              view=view, page=seed & 1, mode=mode, phase=(seed & 1)*8)
            caller.run_window(words, case, column, window, budget)
            count += 1
    assert count == 1152
    print(len(cases), 'guest cases and', count, 'dispatch cases passed', flush=True)
    native.replay(words, direct=True)
    report = json.loads((tmp / 'native-v21.json').read_text())
    assert report['source_installed']
    assert report['effective_control_runs'] == 24
    assert all(r['exit'] > 0 for r in report['results'] if r['label'] != 'positive')
    print(report['vectors'], 'native vectors', report['native_positive_entries'], 'entries')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_15132B80'
    raw, refs = payload(obj, name)
    assert len(raw) == 604 and len(refs) == 11
    assert (raw, refs) == payload(GAME / TARGET, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    assert SYMS[name] == 0x15132B80
    words = tuple(bound_blob(raw, refs, SYMS))
    assert struct.pack('>151I', *words) == linked(SYMS[name], 604)
    exercise(tmp, words)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
