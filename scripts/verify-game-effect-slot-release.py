"""Check the effect slot iterator against retail and exercise nested releases."""
import csv
from unittest.mock import patch
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_effect_slot_release_oracle as model

OBJ = 'build/src/game/generated_1104D0.c.o'
NAME = 'func_150E35DC'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    line = next(line for line in plan.splitlines() if '/cc -c ' in line and f' -o {OBJ}.compact ' in line)
    args = shlex.split(line)
    raw = tmp / 'raw.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    expected = refs.copy()
    for offset, kind in [(36, 'R_MIPS_HI16'), (52, 'R_MIPS_LO16')]:
        assert refs[offset] == [(kind, 'D_800DCE50')]
        expected[offset] = [(kind, 'D_800DD190')]
    assert expected == bindings and len(refs) == 11
    with (GAME / 'retail_word_patches.us.csv').open() as f:
        guards = [row for row in csv.DictReader(f) if row['function'] == NAME]
    words = list(struct.unpack('>55I', code))
    assert [int(row['offset'], 0) for row in guards] == [36, 52, 180, 184]
    for row in reversed(guards):
        i = int(row['offset'], 0) // 4
        assert words[i] == int(row['expected'], 0)
        if row['omit'] == 'true':
            del words[i]
        else:
            words[i] = int(row['replacement'], 0)
            if row['insert_after']:
                words.insert(i+1, int(row['insert_after'], 0))
    assert struct.pack('>56I', *words) == fitted
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, model.ENTRY, 224)
    rom = (GAME / 'conker.us.bin').read_bytes()[model.ROM:model.ROM+224]
    assert elf[pos:pos+224] == rom
    owner = GAME / OBJ
    # Preserve ELF relocation order. Sorting by PC breaks IDO's HI/LO pairs
    # when the two row addresses straddle a signed low-half carry.
    def emit(text, info, relocations, name, anchors):
        start = info['value']
        end = start + info['size']
        lines = ['.text', '.globl ' + name, name + ':']
        for pc, pairs in relocations.items():
            if start <= pc < end:
                for kind, symbol in pairs:
                    assert symbol in anchors
                    lines.append(f'.reloc .+{pc-start}, {kind}, {symbol}')
        lines.extend(f'.word 0x{word:08x}' for word, in struct.iter_unpack('>I', text[start:end]))
        return '\n'.join(lines) + '\n', set()

    linked = model.linked
    with patch.object(model, 'o', tmp), patch.object(model, 'emit_function', emit):
        assert struct.pack('>56I', *linked(owner, 'check')) == rom
        src = (GAME / args[-1]).read_text()
        body = src[src.index('void func_150E35DC(s32 handle) {'):].split('\n}', 1)[0] + '\n}'
        header = """typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
#define NULL ((void *)0)
extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern void *D_800DD198[];
void func_150E3514(u8 *);
"""
        (tmp / 'selected-semantic-input.c').write_text(header + body + '\n')
        def controls(text):
            return {f'wrong{i}': text.replace(a, b) for i, (a, b) in enumerate([
                ('row < 2', 'row < 1'), ('+ 0x9C', '+ 0x98'),
                ('handle - 1u', 'handle + 1u'), ('node[0x48]', '(s8)node[0x48]'),
                ('node = D_800DD198[D_800DD190];', 'node = *(u8 **)(node + 8);')])}
        with patch.object(model, 'controls', controls):
            print(model.native_suite(), flush=True)
        def images(label='guest', entry=model.ENTRY, s=model.SYMS):
            final = linked(owner, label+'-final', entry, s)
            return [final, linked(raw, label+'-raw', entry, s), final]
        with patch.object(model, 'images', images):
            print(model.caller_suite(), flush=True)
            print(model.guest_suite(), flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
