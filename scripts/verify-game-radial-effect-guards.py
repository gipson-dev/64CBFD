"""Verify radial effect emission and the four surviving stack/store guards."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from dataclasses import replace
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_radial_effect_150c29f0_qualification as suite
from tools.tests.test_game_actor_burst_consumer_match import AccessBoundary

UNIT = 'src/game_EF410.c'
g, source = suite.g, suite.s


def exercise(programs):
    seen = set()
    count = 0

    def run(case):
        initial = g.fixture(case)
        machines = []
        for words in programs:
            model = g.Oracle(words, initial, case)
            model.run()
            g.verify(model, initial, case)
            seen.update(model.visits)
            machines.append(model)
        assert suite.state(machines[0]) == suite.state(machines[2])
        assert machines[0].observed == machines[1].observed

    for case in g.cases():
        run(case)
        count += 1
    assert set(range(source.ENTRY, source.ENTRY + source.SIZE, 4)) <= seen
    print(count, 'finite cases per stream')

    # The recovered multiply now agrees with retail for both NaN selection rules.
    exceptional = 0
    for rule in ('left', 'right'):
        with patch.object(g, 'fp', lambda a, b, op: suite.ieee(a, b, op, rule)):
            for value, slot in itertools.product(
                    (0, 0x80000000, 1, 0x7F7FFFFF, 0x7F800000, 0xFF800000, 0x7F800001, 0x7FC30002),
                    range(7)):
                case = g.Case()
                draws, position = list(case.randoms), list(case.position)
                if slot < 3:
                    draws[(1, 3, 4)[slot]] = value
                else:
                    position[slot-3] = value
                run(replace(case, randoms=tuple(draws), position=tuple(position)))
                exceptional += 1
            run(g.Case(randoms=(0, 0x7FC00001, 0xFFFFFFFF, 0x3E800000, 0x3F400000, 0x80000000),
                       position=(0x3F800000, 0xC0200000, 0x7FC30002, 0x40400000)))
            exceptional += 1
    print(exceptional, 'exceptional cases per stream')

    cuts = 0
    for case in (g.Case(), g.Case(mutation=1, phase=8),
                 g.Case(randoms=(0, 0x7FC00001, 1, 0x3E800000, 0x3F400000, 2),
                        position=(0x3F800000, 0xC0200000, 0x7FC30002, 0x40400000))):
        initial = g.fixture(case)
        full = g.Oracle(programs[0], initial, case)
        full.run()
        for cut in range(full.all_accesses):
            states = []
            for words in (programs[0], programs[2]):
                model = g.Oracle(words, initial, case)
                model.cut = cut
                try:
                    model.run()
                except AccessBoundary:
                    states.append(suite.state(model))
                else:
                    raise AssertionError('missing access boundary')
            assert states[0] == states[1]
            cuts += 1
    print(cuts, 'retail/fitted access boundaries')


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    raw = tmp / 'raw.o'
    code, refs = payload(raw, source.NAME)
    fitted, bindings = payload(GAME / obj, source.NAME)
    assert len(code) == len(fitted) == 528 and refs == bindings and len(refs) == 25
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    truth = list(struct.unpack_from('>132I', rom, source.ROM))
    actual = list(bound_blob(code, refs, symbols))
    linked = list(bound_blob(fitted, bindings, symbols))
    offset = elf_slot_offset(elf, source.ENTRY, 528)
    assert truth == linked == list(struct.unpack_from('>132I', elf, offset))
    expected = {0x6C: (0xA7AF005C, 0xA7B8005E), 0x70: (0xA7B8005E, 0xA7AF005C),
                0x9C: (0xAFA30084, 0xAFA30020), 0xD0: (0x8FA30084, 0x8FA30020)}
    assert {4*i: (x, y) for i, (x, y) in enumerate(zip(actual, truth)) if x != y} == expected
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    assert len(rows) == 4 and expected.keys().isdisjoint(refs)
    assert {int(r['offset'], 16): (int(r['expected'], 16), int(r['replacement'], 16))
            for r in rows} == expected

    programs = [truth, actual, linked]
    (tmp / 'recovered.c').write_text(owner)
    with patch.multiple(source, OUT=tmp, programs=lambda: programs), \
            patch.object(g, 'rom', return_value=rom), patch.object(g, 's', source), \
            patch.object(suite.caller, 's', source), patch.object(suite.native, 's', source):
        exercise(programs)
        suite.caller.main()
        suite.native.main(controls_override={
            'owner': ('sender[0xC]', 'sender[0xB]'),
            'scale': ('D_800A02AC * firstScale', 'D_800A02AC * radius'),
        })


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
