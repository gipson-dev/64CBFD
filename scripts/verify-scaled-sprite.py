"""Check sprite drawing against the retail callback and paired render-mode table."""
import os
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


UNIT = 'src/game/generated_196DB0.c'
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
    (tmp / 'candidate-v21.c').write_bytes((GAME / UNIT).read_bytes())
    with patch.dict(os.environ, {'CBFD_SPRITE_DRAW_15169A48_OUT': str(tmp),
                                 'CBFD_SPRITE_DRAW_15169A48_ELF': str(GAME / 'build/conker.us.elf')}):
        from tools.tests import game_sprite_draw_15169a48_match_guest as guest
        from tools.tests import game_sprite_draw_15169a48_match_callers as caller
        from tools.tests import game_sprite_draw_15169a48_match_native as native
    assert guest.O == tmp and guest.SYMBOLS == SYMS
    seen = set()
    cases = list(guest.corpus())
    for c in cases:
        machine = guest.Machine(words, c)
        expected = guest.reference(machine.initial, c)
        machine.run()
        machine.verify(expected)
        seen.update(machine.visits)
    # Word 15 is a duplicate dirty-byte store after an unconditional branch.
    assert len(cases) == 476
    assert [i for i in range(135) if guest.ENTRY+4*i not in seen] == [15]
    parent = struct.unpack('>348I', linked(caller.PARENT, 1392))
    selector = struct.unpack('>47I', linked(caller.RANGE, 188))
    address = caller.DESC + caller.COLUMN*52 + 8
    at = elf_slot_offset(ELF, address, 4)
    off = 0x22FF68 + caller.COLUMN*52 + 8
    assert ELF[at:at+4] == ROM[off:off+4] == struct.pack('>I', guest.ENTRY)
    coverage = set()
    callers = list(caller.cases())
    for c in callers:
        memory, nodes = caller.fixture(c, ELF)
        m = caller.Parent(parent, words, selector, c, memory, nodes).run()
        assert len(m.range_args) == 1 and m.memory[caller.DEPTH] == 0
        bounds = caller.range_value(c.selector)
        assert tuple(guest.read(m.memory, p) for p in m.range_args[0][1:]) == bounds
        if c.budget == 1000:
            expected = nodes if bounds[0] <= caller.COLUMN < bounds[1] else []
            assert [a[1] for a in m.called] == expected
        assert m.pending_return is None and len(m.completed) == len(m.called)
        coverage.update(m.visits)
    assert len(callers) == 81 and {0x151677F8, 0x151678B0} <= coverage
    print(len(cases), 'guest cases and', len(callers), 'dispatcher cases passed', flush=True)

    root, vectors = native.prepare()
    for opt in ('-O0', '-O2', '-O3'):
        rc, equal, _ = native.compile_run(opt, 'sprite' + opt, root)
        assert rc == 0 and equal
    text = root.read_text()
    for i, (old, new) in enumerate([('0x2800', '0x2801'), ('[1] | 4', '[0] | 4'),
                                    ('state->phase >> 8', '(u16)state->phase >> 8')]):
        assert text.count(old) == 1
        control = tmp / f'control-{i}.c'
        control.write_text(text.replace(old, new))
        rc, equal, _ = native.compile_run('-O2', f'control-{i}', control)
        assert rc == 0 and not equal
    print(len(vectors), 'SDK32 cases per profile and three negative controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_15169A48'
    raw, refs = payload(obj, name)
    assert len(raw) == 540 and len(refs) == 8
    assert (raw, refs) == payload(GAME / TARGET, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    assert SYMS[name] == 0x15169A48
    words = tuple(bound_blob(raw, refs, SYMS))
    assert struct.pack('>135I', *words) == linked(SYMS[name], 540)
    exercise(tmp, words)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
