"""Rebuild and replay the current US record-to-actor callback on Linux."""
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.tests import game_record_actor_spawn_150130b4_native as native
from tools.tests import game_record_actor_spawn_150130b4_pool as pool
from tools.tests import game_record_actor_spawn_150130b4_reference as g

GAME = ROOT / 'conker'
TARGET = 'build/src/game_40490.c.o'


def rebuild(folder):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line]
    raw = folder / 'live-owner.o'
    asm = folder / 'live.s'
    fitted = folder / 'live.o'
    assert cmd[-1] == 'src/game_40490.c'
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    subprocess.run([sys.executable, '../tools/pad_c_object.py', raw, 'retail_layout.us.txt',
                    'game_40490', asm, '--word-patches', 'retail_word_patches.us.csv',
                    '--rodata-symbol', 'jtbl_800965E4_game'], cwd=GAME, check=True)
    subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300',
                    '-mabi=32', '-I', 'include', '-o', fitted, asm], cwd=GAME, check=True)
    assert fitted.read_bytes() == (GAME / TARGET).read_bytes()
    data, refs = g.payload(fitted, 'func_150130B4')
    symbols = {n: g.COPY if n == 'memcpy' else int(n.removesuffix('_game').rsplit('_', 1)[1], 16)
               for rows in refs.values() for _, n in rows}
    words = g.bound_blob(data, refs, symbols)
    address, code = sections(GAME / 'build/conker.us.elf')['.game']
    start = g.ENTRY - address
    assert struct.pack('>406I', *words) == code[start:start+1624] == g.rom_bytes()[0x40564:0x40BBC]
    return words, pool.load_object(raw)


def replay(retail, compact):
    raw, table = compact
    cases = g.cases()
    for case in cases:
        model = g.Contract(case)
        model.m.update(table)
        model.run()
        for words in (raw, retail):
            machine = g.Oracle(words, case)
            machine.memory.update(table)
            before, floats = machine.r[:], machine.f[:]
            machine.run()
            assert all(machine.r[j] == before[j] for j in (*range(16, 24), 26, 27, 28, 29, 30, 31))
            assert machine.f[20:] == floats[20:]
            assert (machine.r[2], machine.calls, machine.observed, g.public(machine.memory)) == (
                1, model.calls, model.observed, g.public(model.m)), case
    assert len(cases) == 1433
    print(len(cases), 'cases passed on both raw IDO and linked retail code', flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        folder = Path(tmp)
        replay(*rebuild(folder))
        native.replay_source(GAME / 'src/game_40490.c', folder, True)
        result = json.loads((folder / 'replay-native.json').read_text())
        assert result['executions'] == 8022 and len(result['controls']) == 7
