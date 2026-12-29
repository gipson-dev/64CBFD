"""Check sliding-object scheduling, the eight-way table binding and linked behavior."""
import csv
from pathlib import Path
import shlex
import subprocess
import tempfile
import unittest

from verify_ido_slots import GAME
from tools.pad_generated_object import parse_object
from tools.tests.test_game_sliding_object_match import SlidingObjectTests

NAME = 'func_1511B07C'
OBJECT = 'build/src/game/generated_142560.c.o'


def slot(path):
    text, symbols, relocations = parse_object(path)
    start = symbols[NAME]['value']
    end = start + symbols[NAME]['size']
    return text[start:end], {i-start: refs for i, refs in relocations.items() if start <= i < end}


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if '/cc -c ' in line and ' -o ' + OBJECT + '.compact ' in line]
    raw = tmp / 'slide.o'
    subprocess.run(command[:-2] + [raw, command[-1]], cwd=GAME, check=True)
    code, refs = slot(raw)
    fitted, bound = slot(GAME / OBJECT)
    assert len(code) == len(fitted) == 1184
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [int(r['offset'], 0) for r in rows] == [0x12C, 0x134]
    for offset, kind in [(0x12C, 'R_MIPS_HI16'), (0x134, 'R_MIPS_LO16')]:
        assert refs.pop(offset) == [(kind, '.rodata')]
        assert bound.pop(offset) == [(kind, 'jtbl_800A3198_game')]
    assert refs == bound
    assert code[0x134:0x138] == bytes.fromhex('8C2D0104')
    assert code[:0x136] + bytes(2) + code[0x138:] == fitted


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
    result = unittest.TextTestRunner().run(SlidingObjectTests('test_motion'))
    if result.skipped or not result.wasSuccessful():
        raise SystemExit(1)
