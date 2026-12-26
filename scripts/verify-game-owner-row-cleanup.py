"""Check the owner row cleanup against retail and exercise nested releases."""
import csv
from tools.tests import game_owner_row_cleanup_native as native
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_owner_row_cleanup_oracle as model

OBJ = 'build/src/game/generated_1B8F40.c.o'
NAME = 'func_1518BBF4'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    line = next(line for line in plan.splitlines() if '/cc -c ' in line and f' -o {OBJ}.compact ' in line)
    args = shlex.split(line)
    raw = tmp / 'raw.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert list(refs.items()) == list(bindings.items()) and len(refs) == 9
    with (GAME / 'retail_word_patches.us.csv').open() as f:
        guards = [row for row in csv.DictReader(f) if row['function'] == NAME]
    words = list(struct.unpack('>54I', code))
    assert [int(row['offset'], 0) for row in guards] == [32, 176, 180]
    for row in reversed(guards):
        i = int(row['offset'], 0) // 4
        assert words[i] == int(row['expected'], 0)
        if row['omit'] == 'true':
            del words[i]
        else:
            words[i] = int(row['replacement'], 0)
            if row['insert_after']:
                words.insert(i+1, int(row['insert_after'], 0))
    assert struct.pack('>55I', *words) == fitted
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, model.ENTRY, 220)
    rom = (GAME / 'conker.us.bin').read_bytes()[0x1B90A4:0x1B9180]
    assert elf[pos:pos+220] == rom

    def assemble(text, path):
        subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-mtune=vr4300',
                        '-mabi=32', '-I', GAME / 'include', '-o', path, '-'],
                       input=text, text=True, check=True)

    # Isolate the compiler's body without sorting HI16/LO16 pairs by PC.
    assembly = ['.text', '.globl ' + NAME, '.type ' + NAME + ', @function', NAME + ':']
    for pc, pairs in refs.items():
        for kind, symbol in pairs:
            assembly.append(f'.reloc .+{pc}, {kind}, {symbol}')
    assembly.extend(f'.word 0x{value:08x}' for value, in struct.iter_unpack('>I', code))
    assembly.append(f'.size {NAME}, .-{NAME}')
    isolated = tmp / 'selected-final.o'
    assemble('\n'.join(assembly) + '\n', isolated)
    asm = (GAME / 'asm/1B8F40.s').read_text()
    end = 'endlabel ' + NAME
    retail = asm.split('glabel ', 1)[0] + asm[asm.index('glabel ' + NAME):asm.index(end)+len(end)] + '\n'
    assemble(retail, tmp / ('original-' + NAME + '.o'))
    (tmp / 'isolated-retail.s').write_text(retail)
    manifest = tmp / 'proposed-guards.csv'
    with manifest.open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=list(guards[0]))
        writer.writeheader()
        writer.writerows(guards)
    normalized = tmp / 'normalized-isolated.o'
    assemble(model.emit_padded_assembly(isolated, tmp / 'isolated-retail.s',
             filename='generated_1B8F40', word_patches_path=manifest,
             preserve_relocation_order=[NAME]), normalized)
    body, sites = payload(normalized, NAME)
    assert body == fitted and list(sites.items()) == list(bindings.items())
    (tmp / 'before-conker_build_conker.us.elf').write_bytes(elf)
    src = (GAME / args[-1]).read_text()
    function = src[src.index('void func_1518BBF4(u8 *owner) {'):].split('\n}', 1)[0] + '\n}'
    root = GAME.parent
    for report in native.qualify(root, tmp, function):
        print(report['profile'], report['cases'], flush=True)
    guest = model.qualify(root, tmp, preserve_relocation_order=[NAME])
    print('Guest', guest['cases'], guest['cyclic_cases'], flush=True)
    print('Callers', model.callers(root, tmp)['cases'], flush=True)
    print('Helper', model.helper(root, tmp)['cases'], flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
