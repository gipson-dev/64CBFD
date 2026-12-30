"""Rebuild the dialogue renderer and check its schedule, linked slot and behavior."""
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_window_1516b6bc_schedule import normalize, guard_rows

GAME = ROOT / 'conker'
NAME = 'func_1516B6BC'
SOURCE = 'src/game/generated_197C20.c'
OWNER = 'build/' + SOURCE + '.o'


def main():
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    assert cmd[-1] == SOURCE
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        obj = Path(folder) / 'dialogue.o'
        subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
        raw = payload(obj, NAME)
        assert len(list(guard_rows(*raw))) == 357
        code, refs = payload(GAME / OWNER, NAME)
        # The padder promotes the local constant pool to a named symbol.
        refs = {i: [(kind, '.rodata' if name == 'D_800A6DBC' else name)
                    for kind, name in items] for i, items in refs.items()}
        assert normalize(*raw) == (code, refs)
        elf = (GAME / 'build/conker.us.elf').read_bytes()
        address, = [row[1] for _, name, row, _ in symbol_rows(elf) if name == NAME]
        start = elf_slot_offset(elf, address, len(code))
        slot = (GAME / 'conker.us.bin').read_bytes()[0x198B6C:0x199D28]
        assert elf[start:start + len(code)] == slot
        for test, args in [('guest', [obj, '--ledger']), ('native', [GAME / SOURCE])]:
            module = 'tools.experiments.game_window_1516b6bc_' + test
            subprocess.run([sys.executable, '-B', '-m', module, *args], cwd=ROOT, check=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    main()
