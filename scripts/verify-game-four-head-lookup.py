"""Qualify the seven remaining branch guards for the four-head lookup."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_four_head_lookup_match as model

OBJ = 'build/src/game/generated_1D92F0.c.o'
NAME = 'func_151AE590'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    line = next(line for line in plan.splitlines() if '/cc -c ' in line and f' -o {OBJ}.compact ' in line)
    args = shlex.split(line)
    raw = tmp / 'raw.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert refs == bindings and len(refs) == 4
    with (GAME / 'retail_word_patches.us.csv').open() as f:
        guards = [row for row in csv.DictReader(f) if row['function'] == NAME]
    words = list(struct.unpack('>43I', code))
    assert [int(row['offset'], 0) for row in guards] == [92, 108, 112, 124, 128, 136, 152]
    for row in reversed(guards):
        i = int(row['offset'], 0) // 4
        assert words[i] == int(row['expected'], 0)
        words[i] = int(row['replacement'], 0)
        if row['insert_after']:
            words.insert(i+1, int(row['insert_after'], 0))
    assert struct.pack('>44I', *words) == fitted
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, model.source.ENTRY, 176)
    assert elf[pos:pos+176] == rom[0x1DBA40:0x1DBAF0]
    assert struct.unpack_from('>2I', rom, 0x24DD30) == (47, 78)
    suite = model.FourHeadLookupTests()
    suite.out = tmp
    suite.raw = bound_blob(code, refs, elf_order=True)
    suite.words = bound_blob(fitted, bindings, elf_order=True)
    suite.truth = list(struct.unpack_from('>44I', rom, 0x1DBA40))
    assert suite.words == suite.truth
    suite.parent = list(struct.unpack_from('>96I', rom, model.PARENT_ROM))
    text = (GAME / args[-1]).read_text()
    body = text[text.index('LookupNode1D92F0 *func_151AE590(u8 key) {'):].split('\n}', 1)[0] + '\n}'
    edits = [('outer < 2', 'outer < 1'), ('row < 2', 'row < 1'),
             ('D_800A9270[outer]', 'D_800A9270[1 - outer]'),
             ('node->key == key', 'node->key != key'), ('next = node->next', 'next = NULL'),
             ('return node;', 'return next;'), ('node->key == key', 'node->key == (s8)key')]
    controls = {f'wrong{i}': body.replace(a, b) for i, (a, b) in enumerate(edits)}
    with patch.dict(model.source.SELECTED, {NAME: body}), patch.object(model, 'controls', lambda: controls):
        suite.test_05_native32_semantic_C_and_effective_controls()
    suite.test_02_guest_keys_priority_shared_lists_and_home_aliases()
    suite.test_04_actual_original_caller_windows()
    suite.test_06_fault_prefixes_and_next_load_on_success()
    # Check the compiler-only path reads the successor even on a first-node hit.
    case = model.Case(37, 2)
    memory = model.fixture(case)
    head = model.read(memory, model.TABLE + 47*4)
    memory[head+16] = 37
    model.put(memory, head+8, 0xDEADBEEF)
    counts = []
    for image in (suite.raw, suite.truth):
        machine = model.LookupOracle(image, memory, case).run()
        assert machine.r[2] == head and machine.r[6] == 0xDEADBEEF
        counts.append(machine.root_accesses)
    assert counts[0] == counts[1]
    print('Guest', suite.receipt['guest']['cases'], 'Native', suite.receipt['native'])


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
