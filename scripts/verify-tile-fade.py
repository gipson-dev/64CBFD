"""Verify the tile fade callback in both IDO profiles and on the host."""
import csv
import importlib.util
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments import game_tile_fade_callback_150dfdd0_match as packet
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_actor_burst_consumer_match import AccessBoundary

NAME = 'func_150DFDD0'
OWNER = 'src/game/generated_10CD70.c'


def check_prefixes(oracle, programs):
    cases = [oracle.Case(1, -1., .5, 1., 0, 0, 0, 1),
             oracle.Case(0, 2., .5, .5, 0, 0, 0),
             oracle.Case(0, 2., .5, .5, 1, 0, 0),
             oracle.Case(1, .5, .5, .5, 1, 1, 9),
             oracle.Case(1, 2., .5, -.5, 1, 5, 4095)]
    cuts = 0
    for case in cases:
        full = oracle.Oracle(programs[0], case)
        full.run()
        for cut in range(full.all_accesses):
            states = []
            for words in programs:
                m = oracle.Oracle(words, case)
                m.cut = cut
                try:
                    m.run()
                except AccessBoundary:
                    states.append((m.memory, m.r, m.f, m.calls, m.trace, m.current_pc,
                                   m.delay_of, m.hi, m.lo, m.condition))
                else:
                    raise AssertionError((case, cut))
            assert all(state == states[0] for state in states[1:])
            cuts += 1
    assert cuts == 48
    print(cuts, 'access prefixes matched')


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    retail = (GAME / 'conker.us.bin').read_bytes()[0x10D280:0x10D3AC]
    pos = elf_slot_offset(elf, 0x150DFDD0, 300)
    assert retail == elf[pos:pos+300]
    programs = [struct.unpack('>75I', retail)]
    for suffix, label in [('.compact', 'independent-selected'), ('.motion.compact', 'motion')]:
        line, = [l for l in plan.splitlines() if f' -o {obj}{suffix} ' in l]
        raw = tmp / (label + '.o')
        args = shlex.split(line)
        assert ('-DRETAIL_FUNC_150DFCA8' in args) == (label == 'motion')
        subprocess.run([*args[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
        code, refs = payload(raw, NAME)
        assert len(code) == 300 and len(refs) == 2
        assert (code, refs) == payload(GAME / obj, NAME)
        words = tuple(bound_blob(code, refs, symbols))
        assert words == programs[0]
        programs.append(words)

    packet.out = tmp
    (tmp / 'independent-selected.c').write_text(source.read_text())
    from tools.tests import game_tile_fade_callback_150dfdd0_oracle as oracle
    from tools.tests import game_tile_fade_callback_150dfdd0_window as window
    assert oracle.main()['cases'] == 2161
    assert window.main()['cases'] == 2161
    check_prefixes(oracle, programs)

    # Update the historical negative control to mutate the indexed host scan.
    spec = importlib.util.find_spec('tools.tests.game_tile_fade_callback_150dfdd0_native')
    native = importlib.util.module_from_spec(spec)
    harness = Path(spec.origin).read_text()
    assert harness.count('command->word0 >> 24') == 2
    harness = harness.replace('command->word0 >> 24', 'command[index].word0 >> 24')
    exec(compile(harness, spec.origin, 'exec'), native.__dict__)
    profiles = native.main()['profiles']
    assert len(profiles) == 3
    assert all(p['cases'] == 2161 and p['negative_controls'] == 13 for p in profiles.values())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
