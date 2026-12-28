"""Verify evaluateScriptQuery against the linked US image and the script VM fixture."""
import csv
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_script_query_1509e3dc_match_model as model
from tools.tests import game_script_query_1509e3dc_match_native as native
from tools.tests import game_script_query_1509e3dc_match_callers as callers

NAME = 'func_1509E3DC'
UNIT = 'src/game/generated_CB3D0.c'
TARGET = 'build/' + UNIT + '.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line]
    obj = tmp/'raw.o'
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    checker = runpy.run_path(str(Path(__file__).with_name('verify-script-query-table.py')))
    checker['check'](obj)
    # A stale switch can preserve the entire instruction stream.
    raw = obj.read_bytes()
    start = checker['parse_object'](obj)[1][NAME]['value']
    targets = struct.pack('>22I', *(start+i for i in checker['OFFSETS']))
    assert raw.count(targets) == 1
    corrupted = tmp/'wrong-case.o'
    corrupted.write_bytes(raw.replace(targets, targets[4:8]+targets[4:]))
    try:
        checker['check'](corrupted)
    except ValueError as error:
        assert 'target or binding' in str(error)
    else:
        raise AssertionError('redirected case 0 accepted')
    elf = (GAME/'build/conker.us.elf').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    syms['.rodata'] = syms['jtbl_8009F304']
    assert syms['.rodata'] + 108 == model.TABLE == syms['jtbl_8009F370_game']
    assert syms[NAME] == model.ENTRY
    with (GAME/'retail_word_patches.us.csv').open() as ledger:
        assert not any(r['function'] == NAME for r in csv.DictReader(ledger))
    rom = (GAME/'conker.us.bin').read_bytes()

    def checked(va, offset, size):
        at = elf_slot_offset(elf, va, size)
        data = elf[at:at+size]
        assert data == rom[offset:offset+size] and len(data) == size
        return data

    table = checked(model.TABLE, 0x2275E0 + model.TABLE - 0x80082B20, 88)
    assert struct.unpack('>22I', table) == tuple(model.ENTRY+i for i in checker['OFFSETS'])
    slot = checked(model.ENTRY, model.ENTRY-0x14FD2B50, 612)
    assert slot[604:] == bytes(8)
    target = slot[:604]
    words = struct.unpack('>151I', target)
    for path in (obj, GAME/TARGET):
        data, refs = payload(path, NAME)
        assert len(refs) == 25 and len(data) == 604
        assert tuple(bound_blob(data, refs, syms, elf_order=True)) == words
    assert table == (model.ARTIFACTS/'original-table-v11.bin').read_bytes()
    assert target == (model.ARTIFACTS/'original-target.bin').read_bytes()
    caller = checked(0x1509BE40, 0x1509BE40-0x14FD2B50, 368)
    assert caller == (model.ARTIFACTS/'original-caller-func_1509BE40-v18.bin').read_bytes()
    with patch.object(model, 'O', model.ARTIFACTS), patch.object(callers, 'O', model.ARTIFACTS), \
            patch.object(native, 'O', model.ARTIFACTS):
        seen = set()
        for count, case in enumerate(model.cases(), 1):
            initial = model.fixture(case)
            expected = model.reference(initial, case)
            machine = model.Machine(words, case, memory=initial)
            machine.run()
            assert model.preserved(machine) and model.public_state(machine) == expected
            seen.update(machine.visits)
        assert set(range(model.ENTRY, model.ENTRY+604, 4)) <= seen
        print(count, 'guest cases, 151 words and 22 switch entries verified', flush=True)
        vectors, meta = native.vectors()
        runtime = native.runtime_source()
    (tmp/'native-v39-vectors.inc').write_text(vectors)
    text = (GAME/UNIT).read_text()
    head = native.preamble(text)
    # These declarations now live alongside the preceding command handler.
    for declaration in ('extern u16 D_8008FDBC;', 'struct127 *func_15083E90(s32);'):
        assert declaration in text
        head += declaration + '\n'

    body = native.definition(text, NAME).replace(NAME+'(', 'selected_impl(', 1)
    parent = native.definition((GAME/'src/game_C8950.c').read_text(), 'func_1509BE40')
    parent = parent.replace('func_1509BE40(', 'selected_caller(', 1)
    decl = '\n#include <stdarg.h>\nextern s32 D_800D2F60[];\nextern s32 (*D_80088498[])(s32,s32,s32*);\n'
    (tmp/'runtime.c').write_text(head+'\n'+runtime)
    (tmp/'query.c').write_text(head+decl+body+'\n'+parent+'\n')
    for opt in ('-O0', '-O2', '-O3'):
        flags = native.native_command(opt) + ['-fno-builtin', '-fstrict-aliasing',
                 '-fno-tree-loop-distribute-patterns', '-Werror=lto-type-mismatch']
        if opt != '-O0':
            flags.append('-flto')
        subprocess.run(flags+[tmp/'query.c', tmp/'runtime.c', '-o', tmp/'run'],
                       cwd=GAME.parent, check=True)
        subprocess.run([tmp/'run'], check=True, timeout=60)
        print(opt, meta['cases'], 'native cases passed', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
