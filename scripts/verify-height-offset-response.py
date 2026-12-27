"""Check the height response before and after stack and FP register guards."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from types import SimpleNamespace
from unittest.mock import patch

from verify_ido_slots import GAME
from tools.experiments import game_height_offset_response_match as core
from tools.tests import game_height_offset_response_oracle as oracle

OWNER = 'src/game/generated_142560.c'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        guards = [(int(r['offset'], 0), int(r['expected'], 0), int(r['replacement'], 0))
                  for r in csv.DictReader(stream) if r['function'] == core.FUNCTION]
    assert len(guards) == 20
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = core.payload(raw)
    target, bindings = core.payload(GAME / obj)
    assert len(code) == len(target) == 344 and refs == bindings == core.BINDINGS
    assert guards == [(i * 4, a, b) for i, (a, b) in enumerate(zip(
        struct.unpack('>86I', code), struct.unpack('>86I', target))) if a != b]
    text = source.read_text()
    start = text.index('void ' + core.FUNCTION + '(')
    # The native fixture exposes element zero of the type table as a scalar.
    selected = text[start:text.index('\n}', start)+2].replace('D_800CC354[0]', 'D_800CC354')
    config = SimpleNamespace(FUNCTION=core.FUNCTION, HEADERS=core.HEADERS, SELECTED=selected,
                             elf_slot_offset=core.elf_slot_offset)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    (tmp / 'before-conker_build_conker.us.elf').write_bytes(elf)
    pos = core.elf_slot_offset(elf, oracle.ENTRY, 344)
    retail = struct.unpack_from('>86I', rom, 0x14362C)
    assert retail == struct.unpack_from('>86I', elf, pos)

    def programs(i, alias=0):
        symbols = oracle.symbols(i, alias)
        entry = (oracle.ENTRY, 0x17038000, 0x1F00FFFC)[i]
        padded = oracle.link(GAME / obj, 'installed', entry, symbols)
        direct = oracle.link(raw, 'direct', entry, symbols)
        if not i and not alias:
            assert tuple(padded) == retail
        normalized = direct.copy()
        for offset, old, new in guards:
            mask = 0xFFFF0000 if offset in refs else 0xFFFFFFFF
            word = direct[offset // 4]
            assert word & mask == old
            normalized[offset // 4] = (word & ~mask) | new
        assert normalized == padded
        # The existing oracle reserves four slots for exact forms and slot five for raw IDO.
        return symbols, entry, [padded, normalized, padded, normalized, direct]

    with patch.multiple(oracle, r=GAME.parent, o=tmp, source=config, programs=programs):
        print(oracle.installer())
        results, base = oracle.guest()
        print('guest cases', results['cases'], flush=True)
        for test in (oracle.faults, oracle.connected, oracle.callers):
            print(test.__name__, test(base)['prefixes' if test is oracle.faults else 'cases'], flush=True)
        print(oracle.native())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
