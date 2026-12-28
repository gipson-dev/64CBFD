"""Check the live matrix phase owner against retail and the 32-bit harness."""
import csv
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools.tests import game_matrix_phase_150f1a00_guest as guest
from tools.tests import game_matrix_phase_150f1a00_native as native
from tools.tests.test_game_matrix_phase_150f1a00_screen import MatrixPhaseScreen


def verify(folder):
    game = ROOT / 'conker'
    owner = 'src/game/generated_11C2B0.c'
    obj = 'build/' + owner + '.o'
    with (game / 'retail_word_patches.us.csv').open() as ledger:
        assert all(row['function'] != 'func_150F1A00' for row in csv.DictReader(ledger))
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=game, text=True)
    recipe, = [line for line in plan.splitlines() if line.endswith(' ' + owner)
               and obj + '.compact ' in line and '/cc -c ' in line]
    raw = folder / 'matrix.o'
    subprocess.run(shlex.split(recipe.replace(obj + '.compact', str(raw))), cwd=game, check=True)
    assert guest.candidate_words(raw) == guest.retail == guest.candidate_words(game / obj)
    assert guest.verify(guest.candidate_words(raw)) == 480
    caller = MatrixPhaseScreen('test_original_caller_window')
    caller.obj = raw
    caller.test_original_direct_call()
    caller.test_original_caller_window()

    text = (game / owner).read_text()
    start = text.index('typedef struct { u16 values[3]; } PhaseRates;')
    body = text[start:text.index('\n}', text.index('void func_150F1A00(', start)) + 2]
    body = '#include "cbfd_function_names.h"\n' + body
    matrix = next(line for line in body.splitlines() if line.startswith('    matrix ='))
    scale = next(line for line in body.splitlines() if line.startswith('    scale ='))
    controls = {
        'priority': body.replace('(flags & 12) == 12', '(flags & 12) == 8'),
        'rate': body.replace('rates.values[kind];', 'rates.values[kind] + 1u;'),
        'early': body.replace(matrix, '').replace(scale, matrix + '\n' + scale),
        'width': body.replace('col < 3', 'col < 4'),
    }
    native.source.OUT = folder
    for opt in ('-O0', '-O2', '-O3'):
        for alias in ('strict', 'no-strict'):
            assert native.run_variant('current', body, opt, alias) == 0
            symbols = subprocess.check_output(['nm', str(folder / ('current-' + opt[1:] + '-' + alias))],
                                              text=True)
            assert ' T scaleActorMatrixByPhase\n' in symbols and ' T func_150F1A00\n' not in symbols
            for name, variant in controls.items():
                assert variant != body and native.run_variant(name, variant, opt, alias) != 0
    print('82 direct words, 480 guest cases, 144 caller cases, 6 x 480 native cases, 4 controls')


if __name__ == '__main__':
    if not __debug__ or Path.cwd() != ROOT:
        raise RuntimeError('Run with assertions enabled from the repository root')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
