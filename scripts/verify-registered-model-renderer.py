"""Verify the registered model renderer against the cartridge and SDK32 C."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_registered_model_renderer_15157420_guest as guest
from tools.tests import game_registered_model_renderer_15157420_native as native

UNIT = 'src/game/generated_183640.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def sdk32(tmp):
    cases = [c for c in guest.corpus() if not c.alias]
    fixture = tmp / 'rows.bin'
    fixture.write_bytes(b''.join(native.row(c) for c in cases))
    asm = tmp / 'rows.S'
    asm.write_text(f'.section .rodata\n.balign 4\n.global rows\nrows:\n.incbin "{fixture}"\n'
                   '.section .note.GNU-stack,"",@progbits\n')
    source = (GAME / UNIT).read_text()
    start = source.rfind('typedef struct', 0, source.index('} ModelVisibility15157420;'))
    body = source[start:source.index('\n}', source.index('Gfx *func_15157420(', start)) + 2]
    runtime = native.RUNTIME + native.START.replace(
        'void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    variants = [(body, opt) for opt in ('-O0', '-O2', '-O3')]
    for old, new in [('(1 << view)', '(2 << view)'), ('0x2800', '0x2801'),
                     ('if (accepted == 0)', 'if (accepted == 2)'),
                     ('[owner->textureIndex][1]', '[owner->textureIndex][0]')]:
        assert body.count(old) == 1
        variants.append((body.replace(old, new), '-O2'))
    for variant, opt in variants:
        src, exe = tmp / 'model.c', tmp / 'model'
        src.write_text(native.HEADER + variant + f'\n#define ROW_COUNT {len(cases)}\n' + runtime)
        subprocess.run(native.native_command(opt, True) + [
            '-fstrict-aliasing', '-fno-inline', src, asm, '-o', exe],
            cwd=GAME.parent, check=True)
        result = subprocess.run([exe], capture_output=True)
        assert not result.stderr
        assert result.returncode == 0 if variant == body else result.returncode > 0
    print(len(cases) * 3, 'SDK32 executions and four negative controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_15157420'
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / TARGET, name)
    assert len(raw) == len(fitted) == 1088 and refs == bindings and len(refs) == 24
    assert SYMS[name] == guest.ENTRY
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = [r for r in csv.DictReader(stream) if r['function'] == name]
    assert not guards and raw == fitted
    for addr, size in [(guest.ENTRY, 1088), (0x151441A4, 344), (0x151442FC, 480)]:
        (tmp / f'original-func_{addr:08X}.bin').write_bytes(linked(addr, size))
    with patch.object(guest.r, 'O', tmp):
        assert tuple(bound_blob(fitted, refs, SYMS)) == guest.truth()
        images = [('retail', guest.truth()), ('raw', tuple(bound_blob(raw, refs, SYMS)))]
        cases = list(guest.corpus())
        assert len(cases) == 1088
        for case in cases:
            guest.compare(case, images)
        for mode, view in itertools.product(range(16), (0, 3)):
            guest.compare(guest.Case(view=view, env_mode=mode, prim_mode=mode, seed=mode),
                          images, True)
        for count in (1, 7, 255):
            guest.compare(guest.Case(alias=1, count=count), images)
        assert guest.caller_screen(images) == 24
        print('1088 guest, 32 connected, three alias and 24 dispatcher cases passed', flush=True)
        sdk32(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
