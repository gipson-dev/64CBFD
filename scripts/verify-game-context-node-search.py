"""Verify the context search, including ordered reads before branch scheduling."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_context_node_search as model

OBJ = 'build/src/game/generated_1FA770.c.o'
NAME = 'func_151CE634'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    line = next(line for line in plan.splitlines() if '/cc -c ' in line and f' -o {OBJ}.compact ' in line)
    args = shlex.split(line)
    raw = tmp / 'raw.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert refs == bindings and len(refs) == 6
    with (GAME / 'retail_word_patches.us.csv').open() as f:
        guards = [row for row in csv.DictReader(f) if row['function'] == NAME]
    words = list(struct.unpack('>39I', code))
    assert [int(row['offset'], 0) for row in guards] == [56, 60, 64, 112]
    for row in reversed(guards):
        i = int(row['offset'], 0) // 4
        assert words[i] == int(row['expected'], 0)
        if row['omit'] == 'true':
            del words[i]
        else:
            words[i] = int(row['replacement'], 0)
            if row['insert_after']:
                words.insert(i+1, int(row['insert_after'], 0))
    assert struct.pack('>39I', *words) == fitted
    suite = model.ContextNodeSearchTests()
    suite.output = tmp
    suite.receipt = {}
    suite.rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    entry = model.source.ENTRY
    pos = elf_slot_offset(elf, entry, 156)
    assert elf[pos:pos+156] == suite.rom[0x1FBAE4:0x1FBB80]
    suite.raw_words = bound_blob(code, refs, elf_order=True)
    suite.words = bound_blob(fitted, bindings, elf_order=True)
    suite.truth = list(struct.unpack_from('>39I', suite.rom, 0x1FBAE4))
    assert suite.words == suite.truth
    suite.cases = list(model.corpus())
    suite.native_cases = [c for c in suite.cases if not c.null_non_type]
    src = (GAME / args[-1]).read_text()
    body = src[src.index('void *func_151CE634(void *context) {'):].split('\n}', 1)[0] + '\n}'
    # The standalone freestanding harness supplies its own typedefs and no headers.
    body = '#define NULL ((void *)0)\n' + body
    for opt in ('-O0', '-O2', '-O3'):
        assert suite.native(body, 'search', opt) == 0
    for i, (a, b) in enumerate([('== 11', '== 12'), ('row < 2', 'row < 1'),
                                ('phase < 2', 'phase < 1'), ('node + 8', 'node + 4'),
                                ('payload + 0x48', 'payload + 0x44'),
                                ('D_800A5760[phase]', 'D_800A5760[1-phase]')]):
        assert a in body and suite.native(body.replace(a, b), f'wrong{i}') != 0
    print('Native cases per profile', len(suite.native_cases), flush=True)
    seen = [set(), set()]
    for case, phase in itertools.product(suite.cases, (0, 8)):
        initial = model.fixture(case)
        result, reads = model.reference(initial, case)
        for i, image in enumerate((suite.raw_words, suite.words)):
            cpu = model.SearchOracle(image, case, phase).run()
            assert cpu.r[2] == result and cpu.events == reads and cpu.memory == initial
            assert not cpu.calls
            assert all(cpu.r[j] == cpu.before[j] for j in (*range(16, 24), 28, 29, 30, 31))
            seen[i].update(cpu.visits)
    for visited, dead in zip(seen, (26, 25)):
        assert visited == set(range(entry, entry+156, 4)) - {entry+4*dead}
    suite.test_06_real_caller_forwarding_zero_return_and_saved_pointer_boundary()
    print('Guest', len(suite.cases)*2, 'caller windows', suite.receipt['caller_window_phases'])


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
