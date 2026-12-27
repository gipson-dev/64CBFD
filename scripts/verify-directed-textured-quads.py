"""Check direct IDO output, guest execution and native textured quad construction."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_textured_quad_factory_150e1ab0_match_callers as guest
from tools.tests import game_textured_quad_factory_150e1ab0_match_native as native

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_10EF60.c')


def native_checks(tmp, text, retail):
    with patch.object(guest, 'O', tmp), patch.object(native, 'original_words', return_value=retail):
        vectors, count, _ = native.vectors()
    assert count == 640
    (tmp / 'native-v24-vectors.inc').write_text(vectors)
    prefix = native.preamble(text)
    body = native.definition(text, guest.FN).replace('void func_150E1AB0(', 'void selected(', 1)
    wrappers = (GAME / 'src/game/translation_units/10EF60_wrappers.c').read_text()
    parents = '\n'.join('__attribute__((noinline,noclone))\n' + native.definition(wrappers, name)
                        for name in guest.PARENTS)
    logger, invoke = native.glue()
    args = '(' + ','.join(native.ROOT_TYPES) + ');'
    runtime = native.RUNTIME.replace('SELECTED_DECL', 'void selected' + args)
    runtime = runtime.replace('ROOT_DECL', 'void func_150E1AB0' + args)
    runtime = runtime.replace('ROOT_LOG', logger).replace('ACTUAL_PARENTS', parents).replace('INVOKE', invoke)
    harness = tmp / 'harness.c'
    harness.write_text(prefix + '\n' + runtime)
    source = tmp / 'quad.c'
    exe = tmp / 'quad'
    for opt in ('-O0', '-O2', '-O3'):
        flags = native.native_command(opt) + [
            '-fno-builtin', '-fstrict-aliasing', '-fno-tree-loop-distribute-patterns',
            '-fsanitize=float-cast-overflow', '-Wno-unused-local-typedefs', '-Werror=lto-type-mismatch',
            '-mfpmath=sse', '-msse2', '-fno-math-errno', '-ffp-contract=off']
        if opt != '-O0':
            flags.append('-flto')
        obj = tmp / 'harness.o'
        subprocess.run(flags + ['-c', harness, '-o', obj], cwd=ROOT, check=True)
        variants = [body]
        if opt == '-O2':
            variants += [body.replace(old, new, 1) for old, new in (
                ('->width - 1U', '->width - 2U'), ('i != 2', 'i != 1'),
                ('-(targetX - x)', '(targetX - x)'), ('(targetZ - z) *', '(targetX - x) *'))]
        for i, variant in enumerate(variants):
            source.write_text(prefix + '\n__attribute__((noinline,noclone))\n' + variant + '\n')
            subprocess.run(flags + [source, obj, '-o', exe], cwd=ROOT, check=True)
            status = subprocess.run([exe], timeout=45).returncode
            assert (status == 0 if i == 0 else status > 0), (opt, i, status)
        print(opt, count, 'native cases, controls rejected', len(variants) - 1)


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == guest.FN for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, guest.FN)
    assert len(code) == 612 and len(refs) == 6
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), guest.FN)
    raw = tuple(bound_blob(code, refs, guest.SYMBOLS))
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()

    def slot(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset + size]
        assert elf[pos:pos + size] == data
        return data

    retail = struct.unpack('>153I', slot(guest.ENTRY, 612))
    assert raw == retail
    for name, address, size in zip(guest.PARENTS, guest.PARENT_ENTRIES, (240, 236)):
        (tmp / ('original-' + name + '-v4.bin')).write_bytes(slot(address, size))
    seen = set()
    for count, case in enumerate(guest.corpus(), 1):
        left, right = (guest.Machine(words, case) for words in (retail, raw))
        left.run()
        right.run()
        assert guest.preserved(right) and guest.full_state(left) == guest.full_state(right)
        seen.update((pc - guest.ENTRY) // 4 for pc in left.visits if guest.ENTRY <= pc < guest.ENTRY + 612)
    assert set(range(153)) - seen == {116}
    print(count, 'guest cases per stream, all 153 words identical', flush=True)
    native_checks(tmp, text, retail)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
