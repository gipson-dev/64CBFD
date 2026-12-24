"""Verify the paired phase-effect constructor using the local n345 baseline models."""
import csv
from collections import Counter
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_phase_effect_pair_15108850_match_model as model
from tools.tests import game_phase_effect_pair_15108850_match_native as native
from tools.tests.game_phase_effect_pair_15108850_match_callers import Caller, PARENT

GAME = ROOT / 'conker'


def verify(tmp, source, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    obj, _ = compile_owner(ROOT, tmp, source, model.FN)
    raw = tuple(model.bound_blob(*model.payload(obj, model.FN), model.SYMBOLS))
    retail = struct.unpack_from('>153I', rom, 0x135D00)
    parent = struct.unpack_from('>9I', rom, 0x36D20)
    for entry, start, length in [(model.ENTRY, 0x135D00, 612), (PARENT, 0x36D20, 36)]:
        at = model.elf_slot_offset(elf, entry, length)
        assert elf[at:at+length] == rom[start:start+length]
    assert parent[3] == 0x0C000000 | ((model.ENTRY >> 2) & 0x3FFFFFF)
    assert rom.count(struct.pack('>I', parent[3])) == 1
    scheduled = list(raw)
    with guards.open() as stream:
        rows = [row for row in csv.reader(stream) if row[1] == model.FN]
    assert len(rows) == 10
    for row in rows:
        offset = int(row[2], 0)
        assert 0x11C <= offset <= 0x144 and offset % 4 == 0 and row[5:7] == ['-', '-']
        assert raw[offset//4] == int(row[3], 0)
        scheduled[offset//4] = int(row[4], 0)
    assert tuple(scheduled) == retail
    assert Counter(raw) == Counter(retail)
    assert sum(a != b for a, b in zip(raw, retail)) == 10
    seen = set()
    for count, c in enumerate(model.corpus(), 1):
        compiled = Caller(parent, raw, c)
        original = Caller(parent, retail, c)
        for machine in (compiled, original):
            machine.run()
            assert model.preserved(machine)
            assert machine.root_calls == [model.SOURCE_WORDS[c.seed % 4]]
        assert model.public_state(original) == model.public_state(compiled), c
        seen.update(compiled.visits)
    assert all(model.ENTRY+4*i in seen for i in range(153))
    print(count, 'guest caller cases passed', flush=True)
    with patch.object(native, 'original_words', return_value=retail):
        vectors, cases, _ = native.vectors()
    return vectors, cases


def check_native(tmp, source, vectors, cases):
    head = native.preamble(source)
    body = native.definition(source, model.FN)
    parent = native.definition((GAME / 'src/game_36680.c').read_text(), 'func_15009870')
    (tmp / 'native-v16-vectors.inc').write_text(vectors)
    runtime = tmp / 'runtime.c'
    runtime.write_text(head + '\n' + native.RUNTIME.replace('ACTUAL_PARENT',
                       '__attribute__((noinline,noclone))\n' + parent))
    target = tmp / 'target.c'
    target.write_text(head + '\n' + body)
    exe = tmp / 'constructor'
    for opt in ('-O0', '-O2', '-O3'):
        flags = native.native_command(opt) + ['-fno-builtin', '-fstrict-aliasing',
                '-fno-tree-loop-distribute-patterns', '-fsanitize=float-cast-overflow',
                '-Wno-unused-local-typedefs', '-Werror=lto-type-mismatch']
        if opt != '-O0':
            flags.append('-flto')
        subprocess.run([*flags, target, runtime, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, cases, 'native cases passed', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    source = (GAME / model.SOURCE).read_text()
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        vectors, cases = verify(Path(folder), source, GAME / 'retail_word_patches.us.csv')
    with tempfile.TemporaryDirectory() as work:
        check_native(Path(work), source, vectors, cases)
