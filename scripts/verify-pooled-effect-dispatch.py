"""Verify the live four-slot effect dispatcher against the US image."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests import game_effect_dispatch_15183290_native as native
from tools.tests import game_effect_dispatch_15183290_oracle as guest

GAME = ROOT / 'conker'
UNIT = 'src/game/generated_1B0740.c'
NAME = 'func_15183290'
TARGET = 'build/' + UNIT + '.o'


def verify_caller(tmp, signature):
    from tools.tests import game_record_state_dispatch_150a24c0_native as caller

    text = (GAME / 'src/game/generated_CDE80.c').read_text()
    assert signature + ';' in text
    start = text.rindex('void func_150A24C0(')
    body = text[start:text.index('\n}', start)+2]
    # Use the production prototype and widen the historical service double.
    with patch.object(caller.c, 'SUPPORT', signature + ';\n'):
        harness = caller.harness(body)
    old = 's32 func_15183290(s32 a,s32 b,s32 d,u8 e,'
    assert harness.count(old) == 1
    harness = harness.replace(old, old.replace('u8 e', 's32 e'))
    src, exe = tmp / 'caller.c', tmp / 'caller'
    src.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native.native_command(opt), '-o', exe, src], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print(len(list(caller.cases())), 'native caller cases per profile')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {TARGET}.compact ' in line]
    raw = tmp / 'selected.o'
    subprocess.run([*cmd[:-2], raw.relative_to(GAME), UNIT], cwd=GAME, check=True)
    fitted = tmp / 'guarded.o'
    fitted.write_bytes((GAME / TARGET).read_bytes())
    asm = (GAME / 'asm/1B0740.s').read_text().split('glabel ' + NAME + '\n')[1]
    asm = asm.split('endlabel ' + NAME)[0]
    original = tmp / 'retail.o'
    subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-I', GAME / 'include',
                    '-o', original, '-'], check=True, text=True,
                   input='.include "macro.inc"\n.set noat\n.set noreorder\n.section .text\n'
                         f'glabel {NAME}\n{asm}.size {NAME}, . - {NAME}\n')
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    body, refs = guest.payload(raw, NAME)
    assert len(body) == 1568 and len(refs) == 51
    translated = {i: [(k, 'jtbl_800A72F0' if s == '.rodata' else s)
                      for k, s in rows] for i, rows in refs.items()}
    assert (body, translated) == guest.payload(fitted, NAME) == guest.payload(original, NAME)
    words = guest.bound(raw)
    assert words == guest.bound(original) == guest.bound(fitted)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    start = elf_slot_offset(elf, guest.ENTRY, 1568)
    assert struct.pack('>392I', *words) == elf[start:start+1568] == rom[0x1B0740:0x1B0D60]
    pool = sections(raw)
    base = parse_object(raw)[1][NAME]['value']
    rel = list(struct.iter_unpack('>II', pool['.rel.rodata'][1][:96]))
    assert rel == [(i, 0x102) for i in range(0, 48, 4)]
    table = elf_slot_offset(elf, guest.TABLE, 48)
    for i, expected in enumerate(guest.TABLE_WORDS):
        dest = struct.unpack_from('>I', pool['.rodata'][1], i*4)[0] - base
        assert dest % 4 == 0 and 0 <= dest < 1568
        assert guest.ENTRY + dest == expected == struct.unpack_from('>I', elf, table+i*4)[0]
    text = (GAME / UNIT).read_text()
    start = text.index('s32 ' + NAME + '(')
    verify_caller(tmp, text[start:text.index('{', start)].rstrip())
    (tmp / 'extra.c').write_text(text[text.index('extern u8 D_800DDF5C'):start])
    (tmp / 'selected-body.c').write_text(text[start:text.index('\n}', start)+2])
    with patch.object(guest.source, 'OUT', tmp):
        guest.main()
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder))
