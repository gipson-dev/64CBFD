"""Verify the record renderer's texture reads against the cartridge and SDK32 C."""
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
from tools.tests import game_record_display_list_renderer_151582c8_guest as guest
from tools.tests import game_record_display_list_renderer_151582c8_native as native
from tools.check_record_display_list_renderer_151582c8_pool import verify as verify_pool

UNIT = 'src/game/generated_185560.c'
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
    start = source.index('typedef struct {\n    f32 x, y, z;\n} RecordPosition151582C8;')
    body = source[start:source.index('\n}', source.index('Gfx *func_151582C8(', start)) + 2]
    assert body.startswith(native.DECL.replace('D_800A4AC8[]', 'D_800A4AC8[][2]'))
    assert body.count('0x2800') == 1
    runtime = native.RUNTIME + native.COLOR + native.HELPERS + native.SUFFIX
    runtime = runtime.replace('D_800A4AC8[512]', 'D_800A4AC8[256][2]')
    runtime = runtime.replace('D_800A4AC8[object.textureIndex*2+1]', 'D_800A4AC8[object.textureIndex][1]')
    runtime += native.START.replace('void _start(void)',
                                    '__attribute__((force_align_arg_pointer)) void _start(void)')
    for opt, mask in [('-O0', '0x2800'), ('-O2', '0x2800'), ('-O3', '0x2800'), ('-O2', '0x2000')]:
        src, exe = tmp / 'renderer.c', tmp / 'renderer'
        src.write_text('#include <ultra64.h>\n' + body.replace('0x2800', mask) +
                       f'\n#define ROW_COUNT {len(cases)}\n' + runtime)
        subprocess.run(native.native_command(opt, True) + [
            '-Wno-unused-variable', '-fstrict-aliasing', '-fno-inline', src, asm, '-o', exe],
            cwd=GAME.parent, check=True)
        result = subprocess.run([exe], capture_output=True)
        assert not (result.stdout or result.stderr)
        assert result.returncode == 0 if mask == '0x2800' else result.returncode > 0
    print(len(cases) * 3, 'SDK32 executions and wrong-mask control passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    verify_pool(obj)
    name = 'func_151582C8'
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / TARGET, name)
    assert len(raw) == len(fitted) == 708 and refs == bindings and len(refs) == 18
    assert SYMS[name] == guest.ENTRY
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = [r for r in csv.DictReader(stream) if r['function'] == name]
    assert not guards and raw == fitted
    for addr, size in [(guest.ENTRY, 708), (0x151441A4, 344), (0x151442FC, 480)]:
        (tmp / f'original-func_{addr:08X}.bin').write_bytes(linked(addr, size))
    with patch.object(guest.r, 'O', tmp):
        assert tuple(bound_blob(fitted, refs, SYMS)) == guest.truth()
        images = [('retail', guest.truth()), ('raw', tuple(bound_blob(raw, refs, SYMS)))]
        cases = list(guest.corpus())
        assert len(cases) == 512
        for case in cases:
            guest.compare(case, images)
        for seed, (mode, callback) in enumerate(itertools.product(range(16), (-1, 0, 1, 2))):
            guest.compare(guest.Case(env=mode, prim=mode, callback=callback, seed=seed,
                                 flags=6, page=mode & 1), images, True)
        assert guest.caller_screen(images)['cases'] == 24
        print('512 guest cases, 64 connected cases and 24 dispatcher cases passed')
        sdk32(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
