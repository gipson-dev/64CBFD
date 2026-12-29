"""Verify the jittered particle constructor against the original assembly and US image."""
import csv
import inspect
import runpy
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_particle_constructor_15174bf0_oracle as guest
from tools.tests import game_particle_constructor_15174bf0_native as native
from tools.tests import game_particle_constructor_15174bf0_padder as padder

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_1A20A0.c.o'
source = guest.source


def link(tmp, obj, symbols, delta, data_delta):
    _, functions, refs = padder.pg.parse_object(obj)
    base = source.ENTRY + delta - functions[source.NAME]['value']
    calls = {n for rows in refs.values() for kind, n in rows if kind == 'R_MIPS_26'}
    script = tmp / 'test.ld'
    script.write_text('SECTIONS { .text 0x%X : SUBALIGN(4) { *(.text) } }' % base)
    names = subprocess.check_output(['mips-linux-gnu-nm', '-u', obj], text=True)
    args = ['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', script, '-e', source.NAME]
    for line in names.splitlines():
        name = line.split()[-1]
        addr = symbols[name] + (delta if name in calls else data_delta)
        args.append(f'--defsym={name}=0x{addr & 0xffffffff:X}')
    dest = tmp / 'rebase.elf'
    subprocess.run([*args, '-o', dest, obj], check=True)
    data = dest.read_bytes()
    at = elf_slot_offset(data, source.ENTRY + delta, 948)
    return data[at:at+948]


def verify(tmp):
    ledger = GAME / 'retail_word_patches.us.csv'
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    assert len(rows) == 30
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {OWNER}.compact ' in s]
    raw = tmp / 'selected.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    shutil.copyfile(GAME / cmd[-1], tmp / 'selected.c')
    shutil.copyfile(GAME / OWNER, tmp / 'guarded.o')
    assembly = (GAME / 'asm/1A20A0.s').read_text().split('endlabel ' + source.NAME)[0]
    assembly += 'endlabel ' + source.NAME + '\n'
    assembly += f'.type {source.NAME}, @function\n.size {source.NAME}, .-{source.NAME}\n'
    (tmp / 'original.s').write_text(assembly)
    subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300',
                    '-mabi=32', '-I', 'include', '-o', tmp / 'retail.o', tmp / 'original.s'],
                   cwd=GAME, check=True)
    pools = runpy.run_path(str(ROOT / 'scripts/verify-game-math-pools.py'))
    pools['check_particle_pool'](raw)
    constants = pools['read_pool'](raw)
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert constants == rom[0x24BC34:0x24BC38] + rom[0x24BC4C:0x24BC58]
    code, refs = payload(raw, source.NAME)
    refs = {i: [(kind, 'D_800A7174' if n == '.rodata' else n) for kind, n in entries]
            for i, entries in refs.items()}
    fit, bindings = payload(GAME / OWNER, source.NAME)
    assert len(code) == len(fit) == 948
    assert len(refs) == len(bindings) == 24
    changed = {i for i in range(0, 948, 4)
               if code[i:i+4] != fit[i:i+4] or refs.get(i) != bindings.get(i)}
    assert changed == {int(r['offset'], 0) for r in rows}
    expected = struct.pack('>237I', *bound_blob(fit, bindings))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, source.ENTRY, len(expected))
    assert expected == elf[pos:pos+948]
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    unit = 'generated_1A20A0'
    outputs = [
        padder.pg.emit_padded_assembly(raw, GAME / 'asm/1A20A0.s', filename=unit,
                                       word_patches_path=ledger, rodata_symbol='D_800A7174'),
        padder.pc.emit_padded_assembly(raw, GAME / 'retail_layout.us.txt', unit,
                                      word_patches_path=ledger, rodata_symbol='D_800A7174'),
    ]
    objects = []
    for i, text in enumerate(outputs):
        asm = tmp / f'owner{i}.s'
        asm.write_text(text)
        obj = asm.with_suffix('.o')
        subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300',
                        '-mabi=32', '-I', 'include', '-o', obj, asm], cwd=GAME, check=True)
        assert padder.same_functions(GAME / OWNER, obj) == 9
        assert padder.normalized_pools(GAME / OWNER) == padder.normalized_pools(obj)
        objects.append(obj)
    for delta, data in ((0, 0), (0x10000000, 0x12348000), (0x50000000, 0x23457ffc),
                        (0x80000000, 0x34567ffe)):
        ref = link(tmp, tmp / 'retail.o', symbols, delta, data)
        if not delta:
            assert ref == expected
        for obj in objects:
            assert link(tmp, obj, symbols, delta, data) == ref
    with patch.multiple(source, ROOT=ROOT, OUT=tmp):
        print(len(rows), 'guards, two padders, four GNU link layouts')
        # Bind the raw IDO pool to the same address used in both GNU links.
        def bind_particle(words, relocations):
            return bound_blob(words, relocations, {**symbols, '.rodata': 0x800A7174})

        with patch.object(guest, 'bound_blob', bind_particle):
            guest.main()
        # The historical fixture predates the signed RNG declaration. Adapt only
        # its provider definition, preserving the production body and all controls.
        harness = inspect.getsource(native.main)
        old = 'u32 func_150ADA20(void){'
        assert harness.count(old) == 1
        namespace = vars(native).copy()
        exec(compile(harness.replace(old, 's32 func_150ADA20(void){'),
                     native.__file__, 'exec'), namespace)
        namespace['main']()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
