"""Verify the projected-position callback using the Note 2903 model and its local baseline."""
from collections import Counter
import contextlib
import io
import csv
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_projected_position_15108e10_match as p
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_projected_position_15108e10_models as model
from tools.tests import game_projected_position_15108e10_native as native
from tools.tests import game_projected_position_15108e10_caller as caller


def guest(tmp, source, guards):
    obj, _ = compile_owner(ROOT, tmp, source, p.FN)
    text, refs = p.payload(obj, p.FN)
    assert len(text) == 492
    raw = tuple(p.bound_blob(text, refs, p.SYMBOLS))
    with guards.open() as stream:
        rows = [r for r in csv.reader(stream) if r[1] == p.FN]
    assert len(rows) == 15
    scheduled = list(raw)
    for row in rows:
        at = int(row[2], 0)
        assert at not in refs and at % 4 == 0 and row[5:7] == ['-', '-']
        assert raw[at//4] == int(row[3], 0)
        scheduled[at//4] = int(row[4], 0)
    groups = [(0xEC, 0xF8), (0xFC, 0x110), (0x120, 0x144)]
    assert {j*4 for j in range(123) if raw[j] != scheduled[j]} == {int(r[2], 0) for r in rows}
    assert all(any(lo <= int(r[2], 0) < hi for lo, hi in groups) for r in rows)
    for lo, hi in groups:
        assert Counter(raw[lo//4:hi//4]) == Counter(scheduled[lo//4:hi//4])
    assert Counter(raw) == Counter(scheduled)
    rom = (p.C / 'conker.us.bin').read_bytes()
    elf = (p.C / 'build/conker.us.elf').read_bytes()
    for entry, offset, length in [(p.ENTRY, 0x1362C0, 492), (caller.DISPATCH, 0x18D8AC, 164),
                                  (caller.REGISTRY, 0x22FBD0, 4)]:
        at = p.elf_slot_offset(elf, entry, length)
        assert elf[at:at+length] == rom[offset:offset+length]
    retail = struct.unpack_from('>123I', rom, 0x1362C0)
    assert tuple(scheduled) == retail
    assert rom.count(struct.pack('>I', p.ENTRY)) == 1
    assert struct.unpack_from('>I', rom, 0x22FBD0)[0] == p.ENTRY
    for opcode in (0x08000000, 0x0C000000):
        assert struct.pack('>I', opcode | ((p.ENTRY >> 2) & 0x3FFFFFF)) not in rom
    seen = set()
    for count, case in enumerate(model.corpus(), 1):
        original = model.Machine(retail, case).run()
        compiled = model.Machine(raw, case, raw=True).run()
        for machine in (original, compiled):
            machine.verify()
        assert caller.observable(original) == caller.observable(compiled)
        assert original.r == compiled.r and original.f == compiled.f
        seen.update(pc for pc in compiled.visits if p.ENTRY <= pc < p.ENTRY+492)
    assert len(seen) == 122
    print(count, 'guest cases passed', flush=True)
    (tmp / 'original-dispatcher-func_151603FC.bin').write_bytes(rom[0x18D8AC:0x18D8AC+164])
    with patch.object(model, 'streams', return_value=(retail, raw, tuple(scheduled))):
        # The archived runner also prints metadata from its original checkpoint.
        with contextlib.redirect_stdout(io.StringIO()):
            caller.main()
    print('128 dispatcher cases passed', flush=True)


def check_native(tmp, source):
    inputs, expected, _ = native.wire()
    (tmp / 'cases.bin').write_bytes(inputs)
    for suffix in ('runtime.c', 'runtime.h'):
        shutil.copyfile(p.TOOLROOT / 'tests/fixtures' / ('game_actor_corner_quad_1506e2cc_'+suffix),
                        tmp / ('native_'+suffix))
    (tmp / 'contract.h').write_text(native.HEADER)
    for name, content in [('providers', native.PROVIDERS), ('caller', native.CALLER), ('harness', native.HARNESS)]:
        (tmp / (name+'.c')).write_text('#include "contract.h"\n' + content)
    start, end = p.function_span(source, p.FN)
    typedef = source.index('typedef u8 OwnerBytes135D00')
    body = source[typedef:source.index(';', typedef)+1] + '\n' + source[start:end]
    flags = """-m32 -msse2 -mfpmath=sse -std=gnu11 -ffreestanding -nostdlib -static
        -fno-pie -no-pie -fno-stack-protector -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2
        -D_MIPS_SZLONG=32 -fstrict-aliasing -fno-builtin -fsanitize=undefined
        -fsanitize-undefined-trap-on-error -frounding-math -fno-fast-math -ffp-contract=off
        -Werror=lto-type-mismatch -Iconker/include -Iconker/include/2.0L""".split()
    for profile in ('-O0', '-O2', '-O3', '-O2 -flto'):
        (tmp / 'target.c').write_text('#include "contract.h"\n'+body)
        exe = tmp / 'project'
        subprocess.run(['gcc', *flags, *profile.split(), *sorted(tmp.glob('*.c')), '-o', exe],
                       check=True, cwd=ROOT)
        result = subprocess.run([exe, tmp / 'cases.bin'], check=True, stdout=subprocess.PIPE)
        assert result.stdout == expected, profile
        print(profile, '512 native cases through both caller routes passed', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    source = (ROOT / p.SRC).read_text()
    with tempfile.TemporaryDirectory(dir=p.C / 'build') as folder, tempfile.TemporaryDirectory() as work:
        with patch.object(p, 'O', Path(folder)):
            guest(Path(folder), source, p.C / 'retail_word_patches.us.csv')
            check_native(Path(work), source)
