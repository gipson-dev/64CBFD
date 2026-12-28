"""Rebuild the sliding menu callback and exercise its retail and SDK32 paths."""
import csv
import re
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
from tools.tests import game_menu_frame_opacity_150b6e3c_match_callers as dispatch
from tools.tests import game_menu_frame_opacity_150b6e3c_match_model as model
from tools.tests import game_menu_frame_opacity_150b6e3c_match_native as native

UNIT = 'src/game/generated_E4070.c'
TARGET = 'build/' + UNIT + '.o'
NAME = 'func_150B6E3C'


def check_native(tmp, vectors, count):
    source = (GAME/UNIT).read_text()
    record = re.search(r'typedef struct\s*\{[^{}]*\}\s*SlidingMenuRecord150B6E3C;', source)
    header = '''#include <ultra64.h>
#include <stddef.h>
extern s32 D_800BE9E4;
extern u8 D_80091918[], cbfd_initial_image[];
void func_150B6E3C(void *);
typedef void (*MenuCallback)(void *);
extern MenuCallback D_8008CA20[11];
void cbfd_run(unsigned, void *);
''' + record[0] + '\n'
    for name, expr in native.PINS:
        header += f'_Static_assert({expr}, "{name}");\n'
    (tmp/'native-v20.h').write_text(header)
    root = '#include "native-v20.h"\n' + native.function(source)
    driver = native.DRIVER.replace('VECTOR_PATH', vectors.relative_to(GAME.parent).as_posix())
    driver = driver.replace('VECTOR_COUNT', str(count))
    for role, text in [('root', root), ('driver', driver), ('provider', native.PROVIDER),
                       ('caller', native.CALLER)]:
        (tmp/(role+'.c')).write_text(text)
    for opt in ('-O0', '-O2', '-O3'):
        objects = []
        for role in ('root', 'driver', 'provider', 'caller'):
            obj = tmp/(role+'.o')
            flags = native.compile_one(tmp/(role+'.c'), obj, opt, role)
            objects.append(obj)
        native.link(objects, tmp/'test', flags, 'link')
        subprocess.run([tmp/'test'], cwd=GAME.parent, check=True, timeout=60)
        print(opt, count*3, 'native calls passed', flush=True)
    for i, (before, after) in enumerate([('D_800BE9E4 * 3', 'D_800BE9E4 * 2'),
                                          ('transitionPhase == 3', 'transitionPhase == 2'),
                                          ('opacity = 255;', 'opacity = 254;')]):
        assert before in root
        (tmp/'bad.c').write_text(root.replace(before, after))
        flags = native.compile_one(tmp/'bad.c', tmp/'bad.o', '-O3', 'bad')
        native.link([tmp/'bad.o', *objects[1:]], tmp/'bad', flags, 'bad-link')
        assert subprocess.run([tmp/'bad'], cwd=GAME.parent, timeout=60).returncode == 4, i
    print('three native mutations rejected')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    assert '--function-object '+NAME+'='+TARGET+'.paired.compact' in plan
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o '+TARGET+'.paired.compact ' in line]
    assert '-O2' in cmd and '-g3' not in cmd
    raw = tmp/'raw.o'
    subprocess.run(cmd[:-2]+[raw.relative_to(GAME), cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert (code, refs) == payload(GAME/TARGET, NAME)
    assert len(code) == 608 and len(refs) == 6
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def checked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        offset = addr-0x14FD2B50 if addr < 0x80000000 else addr-0x80082B20+0x2275E0
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return elf[pos:pos+size]

    assert syms[NAME] == model.ENTRY
    words = bound_blob(code, refs, syms, elf_order=True)
    assert tuple(words) == struct.unpack('>152I', checked(model.ENTRY, 608))
    registry = checked(dispatch.TABLE, 44)
    assert struct.unpack_from('>I', registry, 20)[0] == model.ENTRY
    (tmp/'original-registry-v11.bin').write_bytes(registry)
    seen = set()
    rows = model.cases()
    vectors = tmp/'vectors.bin'
    with vectors.open('wb') as stream:
        for case in rows:
            m = model.compare(words, case)
            seen.update(m.visits)
            stream.write(struct.pack('<2I', case.seed, case.phase))
            stream.write(model.wire(model.fixture(case), case) + model.wire(m.memory, case))
    assert seen == model.static_reachable(words)
    print(len(rows), 'guest cases,', len(seen), 'reachable words', flush=True)
    with patch.object(dispatch, 'O', tmp):
        for window in dispatch.WINDOWS:
            checked(window[1], (window[3] or 0x15168BE4)-window[1])
            for phase in (0, 8):
                dispatch.execute(words, model.Case(phase=phase), window, rom, skip=True)
                for case in rows[::max(1, len(rows)//32)]:
                    dispatch.execute(words, replace(case, phase=phase), window, rom)
    print('four caller windows including skip paths passed', flush=True)
    with patch.object(native, 'O', tmp):
        check_native(tmp, vectors, len(rows))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME/'build') as folder:
        verify(Path(folder))
