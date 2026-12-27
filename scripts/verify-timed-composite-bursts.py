"""Verify direct timed burst constructors against the retail callback and packet models."""
import csv
from importlib import import_module
import json
from types import SimpleNamespace
from unittest.mock import patch
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
OWNER = 'src/game/generated_1CC440.c'
SLOTS = {0x151A2F0C: 145, 0x151A3150: 142}


def exercise(tmp, source, addr, words, check_inputs):
    # Feed the current source and direct words into the original behavior tests.
    # Their historical build manifests describe the old guarded objects.
    prefix = f'tools.tests.game_composite_burst_{addr:08x}_'
    modules = [import_module(prefix + suffix) for suffix in ('oracle', 'callers', 'native')]
    original = modules[0].m.PIN['replacement']
    declarations = original[:original.index('/* Submit')]
    text = source.read_text()
    start = text.index(declarations)
    fn = text.index(f'void func_{addr:X}(u8 *record) {{', start)
    end = text.index('\n}', fn) + 2
    current = text[start:end]
    assert current.count('func_15152B38(&packet,') == 1
    out = tmp / f'{addr:X}'
    out.mkdir()
    inputs = SimpleNamespace(
        ROOT=GAME.parent, OUT=out, FROZEN=GAME, SOURCE=source.relative_to(GAME),
        PIN={'replacement': current}, check_inputs=check_inputs,
        programs=lambda: {'direct': words}, installed=lambda: source == GAME / OWNER)
    for module in modules:
        with patch.object(module, 'm', inputs):
            module.main()
    guest = json.loads((out / 'guest-report.json').read_text())
    caller = json.loads((out / 'callers.json').read_text())
    native = json.loads((out / 'native.json').read_text())
    assert guest['words_visited']['direct'] == SLOTS[addr]
    assert guest['cases_per_stream'] == native['cases_per_selected_run'] == 1024
    assert caller['cases_per_stream'] == 256 and caller['actual_slot'] == int(addr == 0x151A3150)
    assert len(native['runs']) == 7


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        names = {f'func_{addr:X}' for addr in SLOTS}
        assert names.isdisjoint(r['function'] for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    frozen = {p: p.read_bytes() for p in (source, manifest, raw, GAME / obj)}

    def check_inputs():
        assert all(p.read_bytes() == data for p, data in frozen.items())

    for addr, count in SLOTS.items():
        name = f'func_{addr:X}'
        code, refs = payload(raw, name)
        assert len(code) == 4 * count and len(refs) == 7
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        exercise(tmp, source, addr, words, check_inputs)
    check_inputs()
    print('287 direct words, 14 bindings, both timed burst constructors passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
