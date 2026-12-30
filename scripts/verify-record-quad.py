"""Recompile and replay the US quad-effect callback without historical build files."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_record_quad_effect_1501474c_native as native
from tools.tests import game_record_quad_effect_1501474c_reference as model

GAME = ROOT / 'conker'
NAME = 'func_1501474C'
SOURCE = 'src/game_40490.c'
OWNER = 'build/' + SOURCE + '.o'


def verify_object(obj, ledger):
    with ledger.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    code, refs = model.payload(obj, NAME)
    assert len(code) == 1044 and len(refs) == 8
    assert (code, refs) == model.payload(GAME / OWNER, NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == model.ENTRY
    words = model.bound_blob(code, refs, symbols, elf_order=True)
    start = elf_slot_offset(elf, model.ENTRY, len(code))
    assert struct.pack('>261I', *words) == elf[start:start+1044] == rom[0x41BFC:0x42010]
    constants = {}
    for name in ('D_80096690', 'D_80096694'):
        address = symbols[name]
        assert address == int(name[2:], 16)
        offset = elf_slot_offset(elf, address, 4)
        pos = 0x2275E0 + address - 0x80082B20
        assert elf[offset:offset+4] == rom[pos:pos+4]
        constants[name] = struct.unpack_from('>I', rom, pos)[0]
    return words, constants


def replay(words, constants):
    visited = set()
    count = faults = 0
    for case in model.cases(constants):
        expected = model.Semantics(case)
        try:
            expected.run()
            fault = None
        except model.MemoryBoundary as error:
            fault = error.args
        cpu = model.Oracle(words, case)
        actual = model.finish(cpu)
        assert (model.public(cpu.memory), cpu.calls, cpu.observed, actual) == (
            model.public(expected.m), expected.calls, expected.observed, fault), case
        if actual is None:
            assert cpu.r[2] == 1 and cpu.f[20:] == cpu.initial_fpr[20:]
            assert all(cpu.r[i] == cpu.initial_gpr[i] for i in (*range(16, 24), 26, 27, 28, 29, 30, 31))
        visited.update((pc-model.ENTRY)//4 for pc in cpu.visits
                       if model.ENTRY <= pc < model.ENTRY + 1044)
        count += 1
        faults += fault is not None
    assert visited == set(range(261)) - model.unreachable(words)
    print(count, 'guest cases,', faults, 'expected faults,', len(visited), 'reachable words', flush=True)


def main():
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    assert cmd[-1] == SOURCE
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        obj = tmp / 'quad.o'
        subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
        words, constants = verify_object(obj, GAME / 'retail_word_patches.us.csv')
        replay(words, constants)
        native.replay_source(GAME / SOURCE, tmp, True, constants)
        report = json.loads((tmp / 'replay-native.json').read_text())
        assert report['executions'] == 2478 and len(report['controls']) == 6


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    main()
