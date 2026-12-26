"""Exercise the settings loop and its signed HI16 carries in a temporary tree."""
import csv
import os
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

OBJ = 'build/src/game/generated_20AE20.c.o'
NAME = 'func_151DD9E4'


def verify(tmp):
    game = tmp / 'conker'
    out = game / 'build/game-settings-validator-151dd9e4-durable'
    out.mkdir(parents=True)
    for item in ('asm', 'include', 'conker.us.bin', 'build/conker.us.elf'):
        (game / item).symlink_to(GAME / item)
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines()
                            if '/cc -c ' in line and f' -o {OBJ}.compact ' in line))
    raw = out / 'return-00.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    (out / 'formatted.c').write_bytes((GAME / args[-1]).read_bytes())
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert list(refs.items()) == list(bindings.items()) and len(refs) == 38
    with (GAME / 'retail_word_patches.us.csv').open() as f:
        guard, = [r for r in csv.DictReader(f) if r['function'] == NAME]
    assert guard['omit'] == 'true' and int(guard['offset'], 0) == 424
    assert len(code) == 436 and code[424:428] == bytes.fromhex('24020017')
    assert code[:424] + code[428:] == fitted
    elf = (game / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, 0x151DD9E4, 432)
    assert elf[pos:pos+432] == (game / 'conker.us.bin').read_bytes()[0x20AE94:0x20B044]

    # The historical linker fixture expects a standalone object. Emit its
    # relocations in ELF order, including the cursor at settings base + 3.
    asm = ['.text', '.globl ' + NAME, '.type ' + NAME + ', @function', NAME + ':']
    for pc, pairs in bindings.items():
        for kind, symbol in pairs:
            asm.append(f'.reloc .+{pc}, {kind}, {symbol}')
    asm.extend(f'.word 0x{word:08x}' for word, in struct.iter_unpack('>I', fitted))
    asm.append(f'.size {NAME}, .-{NAME}')
    standalone = out / 'generated-guarded.o'
    subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-o', standalone, '-'],
                   input='\n'.join(asm)+'\n', text=True, check=True)
    # Use the production owner for the fourth stream in the guest model.
    (out / 'c-guarded.o').symlink_to(GAME / OBJ)
    env = dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp))
    for test in ('rebase', 'native', 'caller', 'fault', 'guest'):
        subprocess.run([sys.executable, '-B', '-m', 'tools.tests.game_settings_validator_151dd9e4_'+test],
                       cwd=GAME.parent, env=env, check=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
