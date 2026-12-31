"""Rebuild the ring trail and check its schedule, linked slot and behavior."""
from pathlib import Path
import csv
import struct
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_ring_trail_1515c6f4_guest as guest
from tools.tests import game_ring_trail_1515c6f4_native as native

GAME = ROOT / 'conker'
NAME = 'func_1515C6F4'
SOURCE = 'src/game_1897A0.c'
OWNER = 'build/' + SOURCE + '.o'


def main():
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    assert cmd[-1] == SOURCE
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        obj = Path(folder) / 'ring.o'
        subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
        raw = payload(obj, NAME)
        code, refs = raw
        padded, bindings = payload(GAME / OWNER, NAME)
        assert refs == bindings and native.direct_words(code) == 392
        with (GAME / 'retail_word_patches.us.csv').open() as stream:
            rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
        offsets = [i for i in range(0, len(code), 4) if code[i:i+4] != padded[i:i+4]]
        assert len(offsets) == len(rows) == 162
        for i, row in zip(offsets, rows):
            assert int(row['offset'], 0) == i and row['omit'] == 'false'
            assert not row['insert_after'] and not row['insert_after_relocations']
            assert int(row['expected'], 0) == int.from_bytes(code[i:i+4], 'big')
            assert int(row['replacement'], 0) == int.from_bytes(padded[i:i+4], 'big')
            rel = ';'.join(':'.join(pair) for pair in refs.get(i, [])) or '-'
            assert row['expected_relocations'] == row['replacement_relocations'] == rel

        elf = (GAME / 'build/conker.us.elf').read_bytes()
        symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
        assert symbols[NAME] == guest.ENTRY
        start = elf_slot_offset(elf, guest.ENTRY, len(code))
        rom = (GAME / 'conker.us.bin').read_bytes()
        linked = struct.pack('>554I', *bound_blob(padded, bindings, symbols, elf_order=True))
        assert linked == elf[start:start+len(code)] == rom[0x189BA4:0x18A44C]
        guest.compare(rom, struct.pack('>554I', *bound_blob(*raw, symbols, elf_order=True)))
        native.check(GAME / SOURCE, GAME)
        print('392 direct words, 162 guards, 1024 guest cases, texture mutation and native profiles passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    main()
