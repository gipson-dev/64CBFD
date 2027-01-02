"""Replay the original triangle tests against the direct IDO object and current C."""
import shlex
import subprocess
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.tests.test_game_triangle_facing_1510e670_match import (
    TriangleFacingTests, guest, source, native_command,
)


def verify(owner, compact, elf):
    name = 'func_1510E670'
    text, functions, refs = parse_object(compact)
    start = functions[name]['value']
    assert functions[name]['size'] == 308
    bindings = {i-start: r for i, r in refs.items() if start <= i < start+308}
    assert len(bindings) == 3
    suite = TriangleFacingTests()
    suite.root = ROOT
    suite.receipts = {}
    suite.rom = (ROOT/'conker/conker.us.bin').read_bytes()
    suite.elf = elf.read_bytes()
    suite.truth = list(struct.unpack_from('>77I', suite.rom, source.ROM))
    suite.raw = source.bound_blob(text[start:start+308], bindings,
                                  dict(D_800D3300=guest.TABLE, func_150AD8B0=guest.CROSS))
    assert suite.raw == suite.truth
    suite.normal = suite.raw
    suite.test_02_ordered_geometry_original_cross_and_private_aliases()
    suite.test_03_original_three_caller_windows_and_literal_owner()
    suite.test_04_access_cut_normalized_state()
    code = owner.read_text()
    i = code.index('s32 '+name+'(')
    body = code[i:code.index('\n}', i)+2]
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'triangle.c'
        exe = path.with_suffix('.elf')

        def run(candidate, opt):
            path.write_text(guest.native_harness(candidate))
            subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                            str(path), '-o', str(exe)], check=True)
            return subprocess.run([str(exe)], timeout=20).returncode

        for opt in ('-O0', '-O2', '-O3'):
            assert run(body, opt) == 0
        for before, after in [('normal[1]', 'normal[2]'), ('normalY <', 'normalY <='),
                              ('normalY < 0.0f', '!(normalY >= 0.0f)'),
                              ('edgeA, edgeB, normal', 'edgeB, edgeA, normal'),
                              ('offsets[1]', 'offsets[0]')]:
            assert before in body and run(body.replace(before, after), '-O2') == 1
    print(suite.receipts)


if __name__ == '__main__':
    base = ROOT/'conker'
    unit = 'src/game/generated_13BB20.c'
    obj = 'build/' + unit + '.o'
    assert ',func_1510E670,' not in (base/'retail_word_patches.us.csv').read_text()
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=base, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and line.endswith(' -o '+obj+'.compact '+unit)]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        raw = Path(tmp)/'triangle.o'
        subprocess.run([*cmd[:-2], str(raw), unit], cwd=base, check=True)
        verify(base/unit, raw, base/'build/conker.us.elf')
