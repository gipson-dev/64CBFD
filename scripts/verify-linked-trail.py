"""Compare the linked trail constructor with retail, including its actual callback."""
import csv
import itertools
import json
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command

UNIT = 'src/game/generated_1E73B0.c'
TARGET = 'build/' + UNIT + '.o'


def schedule(raw, fitted, ledger, model, resources):
    code, refs = raw
    retail, bindings = fitted
    assert refs == bindings and len(refs) == 14
    a, b = [struct.unpack('>155I', data) for data in (code, retail)]
    with ledger.open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == model.FN]
    assert len(rows) == 38
    offsets = [int(row['offset'], 0)//4 for row in rows]
    assert offsets == [i for i in range(155) if a[i] != b[i]]
    for i, row in zip(offsets, rows):
        assert 4*i not in refs and not row['insert_after'] and row['omit'] == 'false'
        assert (a[i], b[i]) == (int(row['expected'], 0), int(row['replacement'], 0))

    # Only the three saved coordinate pointers use these non-escaping stack slots.
    for words, base in ((a, 0x50), (b, 0x54)):
        accesses = []
        for i, word in enumerate(words):
            op, rs, rt, off = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 65535
            if rs == 29 and 0x50 <= off < 0x60:
                assert op in (35, 43)
                accesses.append((i, off))
        assert accesses == list(zip((94, 95, 96, 139, 140, 141),
                                    (base, base+4, base+8, base+8, base+4, base)))
    moved = list(a)
    for i in (94, 95, 96, 139, 140, 141):
        moved[i] += 4
    assert moved[:53] == list(b[:53]) and moved[102:] == list(b[102:])
    remaining = list(range(53, 102))
    for target in b[53:102]:
        index = next(i for i in remaining if moved[i] == target)
        reads, writes = resources(target)
        for earlier in remaining[:remaining.index(index)]:
            r, w = resources(moved[earlier])
            assert not (writes & (r | w) or reads & w)
        remaining.remove(index)
    owner = lambda words: [w for w in words[53:102] if (w >> 21 & 31) == 16 and w >> 26 in (36, 49)]
    assert owner(a) == owner(b)


def native(tmp, source, fixture):
    text = source.read_text()
    head = '#include <ultra64.h>\n#include "structs.h"\n#include <string.h>\n'
    head += text[text.index('extern s32 D_80082FA0;'):text.index('typedef struct', text.index('extern s32 D_80082FA0;'))]
    head += text[text.index('extern f32 D_800AA830,'):text.index('/* Submit the gated position effect')]
    root = fixture.definition(text, 'func_151BC104')
    parent = fixture.definition((GAME / 'src/game/generated_97AA0.c').read_text(), 'func_1506A83C')
    vectors, count, _ = fixture.vectors()
    (tmp/'native-v38-vectors.inc').write_text(vectors)
    runtime = tmp/'runtime.c'
    runtime.write_text(head + fixture.RUNTIME.replace('ACTUAL_PARENT', '__attribute__((noinline,noclone))\n'+parent))
    unit = tmp/'constructor.c'
    exe = tmp/'check'
    for opt in ('-O0', '-O2', '-O3'):
        flags = native_command(opt) + ['-fno-builtin', '-fstrict-aliasing', '-fno-tree-loop-distribute-patterns',
                                       '-fsanitize=float-cast-overflow', '-Wno-unused-local-typedefs', '-Werror=lto-type-mismatch']
        if opt != '-O0':
            flags.append('-flto')
        swapped = root.replace('positionX, positionY, positionZ,', 'positionY, positionX, positionZ,')
        assert swapped != root
        for body in (root, swapped):
            unit.write_text(head + '\n' + body + '\n')
            subprocess.run([*flags, unit, runtime, '-o', exe], check=True)
            status = subprocess.run([exe], timeout=45).returncode
            assert status == 0 if body == root else status > 0
    print(count, 'native cases per profile and axis controls passed')


def replay(tmp, source, ledger):
    # Point the historical model at the live ELF without using archived build output.
    # The native fixture imports the owner-attachment source parser as well.
    for module in ('linked_trail_sprite_151bc104', 'owner_attachment_effect_1519d030'):
        manifest = GAME.parent / f'tools/experiments/game_{module}_match_manifest.json'
        baseline = tmp / json.loads(manifest.read_text())['build'] / 'baseline'
        baseline.mkdir(parents=True)
        (baseline/'conker').symlink_to(GAME, target_is_directory=True)
    with patch.dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp), CBFD_LINKED_TRAIL_SPRITE_151BC104_OUT=str(tmp)):
        from tools.tests import game_linked_trail_sprite_151bc104_match_model as model
        from tools.tests import game_linked_trail_sprite_151bc104_match_native as fixture
        from tools.tests import game_linked_trail_sprite_151bc104_match_callers as callers
        from tools.tests.game_linked_trail_sprite_151bc104_match_normalization import resources

    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(l) for l in plan.splitlines() if ' -o '+TARGET+'.compact ' in l and '/cc -c ' in l]
    obj = tmp/'owner.o'
    subprocess.run([*cmd[:-2], obj, source], cwd=GAME, check=True)
    raw, fitted = [payload(p, model.FN) for p in (obj, GAME / TARGET)]
    schedule(raw, fitted, ledger, model, resources)
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()

    def original(addr, size, filename):
        i = elf_slot_offset(elf, addr, size)
        j = addr - 0x14FD2B50
        assert elf[i:i+size] == rom[j:j+size]
        (tmp/filename).write_bytes(rom[j:j+size])
        return struct.unpack('>%dI' % (size//4), rom[j:j+size])

    parent = original(callers.PARENT, 40, 'original-parent-v3.bin')
    original_words = original(model.ENTRY, 620, 'original-target.bin')
    dispatcher = original(callers.DISPATCH, 152, 'dispatcher.bin')
    assert struct.unpack('>15I', callers.table_bytes())[5] == callers.PARENT
    streams = [original_words] + [tuple(model.bound_blob(*pair, model.SYMBOLS)) for pair in (raw, fitted)]
    assert streams[0] == streams[2]
    seen = set()

    def compare(machines):
        for machine in machines:
            machine.run()
            assert model.preserved(machine)
        assert model.public_state(machines[0]) == model.public_state(machines[1])
        assert model.full_state(machines[0]) == model.full_state(machines[2])
        return machines[0]

    cases = list(model.corpus())
    for case in cases:
        seen.update(compare([model.Machine(w, case) for w in streams]).visits)
        caller = compare([callers.Caller(parent, w, case) for w in streams])
        assert caller.root_calls == [(model.ROOT, 255, 1)]
    assert len(seen) == 155
    for index, outcome, mutation, phase in itertools.product((-2147483648, -1, 0, 1, 5, 14, 15, 2147483647),
                                                            (0, 7), (0, 7), (0, 8)):
        case = model.Case(0, outcome, mutation, phase, (outcome+mutation) % 4)
        compare([callers.Caller(parent, w, case, dispatcher=dispatcher, index=index) for w in streams])
    print(len(cases), 'direct and callback cases each, 64 dispatcher cases, 155 words visited', flush=True)
    native(tmp, source, fixture)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        replay(Path(directory), GAME / UNIT, GAME / 'retail_word_patches.us.csv')
