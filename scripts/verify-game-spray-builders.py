"""Exercise the fixed and randomized spray builders without word guards."""
import csv
import importlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game_EF410.c'


def fixed_caller(g, programs, rom):
    # The older caller fixture also expects a superseded empty emitter stub.
    # Run just the actual three-word caller window with the current builder.
    begin, end = 0x150295E0, 0x150295EC
    words = struct.unpack_from('>3I', rom, 0x56A90)
    for case in [g.Case(0), g.Case(255, 7, 8, 3, 1), g.Case(0x87654321, 91, 0, 1)]:
        sp = g.STACK + case.phase
        initial = g.fixture(case)
        g.put(initial, sp + 0xE0, case.channel)
        want = g.expected(initial, sp - 136)
        states = []
        for target in programs.values():
            code = dict(zip(range(g.ENTRY, g.ENTRY + 404, 4), target))
            code[end] = 0
            m = g.Oracle(words, initial, case, entry=begin, connected=code)
            m.code = g.WindowCode(m.code, m)
            m.code.ends = (end,)
            try:
                m.run()
            except g.WindowBoundary:
                pass
            else:
                raise AssertionError('caller escaped')
            assert m.snapshots == [want] and m.r[31] == end and m.r[29] == sp
            states.append(g.state(m))
        assert all(row == states[0] for row in states)
    return {'fixed_caller_cases': 3}


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guarded = {row['function'] for row in csv.DictReader(stream)}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}

    for tag, size, sites in [('fixed_spray_150c2290', 101, 9), ('random_spray_150c2558', 106, 4)]:
        work = tmp / tag
        baseline = work / 'baseline/conker/build'
        baseline.mkdir(parents=True)
        (baseline / 'conker.us.elf').write_bytes(elf)
        packet = importlib.import_module('tools.experiments.game_' + tag + '_match')
        name = packet.FUNCTION
        assert name not in guarded
        code, refs = payload(tmp / 'raw.o', name)
        assert len(code) == size * 4 and len(refs) == sites
        fitted = payload(GAME / obj, name)
        assert (code, refs) == fitted
        entry = int(name[5:], 16)
        offset = elf_slot_offset(elf, entry, size * 4)
        fmt = '>%dI' % size
        programs = dict(retail=list(struct.unpack_from(fmt, rom, entry - 0x14FD2B50)),
                        raw=list(bound_blob(code, refs, symbols)),
                        fitted=list(bound_blob(*fitted, symbols)),
                        linked=list(struct.unpack_from(fmt, elf, offset)))
        assert len({tuple(v) for v in programs.values()}) == 1
        with patch.object(packet, 'OUT', work), patch.dict(packet.MANIFEST, selected_source=owner):
            guest = importlib.import_module('tools.tests.game_' + tag + '_guest')
            native = importlib.import_module('tools.tests.game_' + tag + '_native')
            with patch.object(guest, 'streams', return_value=programs):
                report = guest.main()
                assert report['visited_words'] == size
                print(guest.faults())
                print(fixed_caller(guest, programs, rom) if size == 101 else guest.callers())
                native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
