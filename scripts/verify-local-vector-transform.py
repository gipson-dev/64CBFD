"""Compare direct IDO local-vector transformation with the installed and retail code."""
import csv
from pathlib import Path
import shlex
import subprocess
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_local_vector_transform_15117da4_guest as guest
from tools.tests import game_local_vector_transform_15117da4_callers as callers
from tools.tests import game_local_vector_transform_15117da4_native as native

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_15117DA4'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == FUNCTION for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    assert len(code) == 408 and len(refs) == 14
    assert (code, refs) == payload(GAME / obj, FUNCTION)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    start = elf_slot_offset(elf, guest.ENTRY, 408)
    retail = list(struct.unpack_from('>102I', rom, 0x145254))
    assert elf[start:start+408] == rom[0x145254:0x1453EC]
    parent = elf_slot_offset(elf, 0x15117F3C, 652 * 4)
    assert elf[parent:parent+652*4] == rom[0x1453EC:0x145E1C]
    direct = guest.bound_blob(code, refs, guest.symbols())
    assert list(direct) == retail

    seen = set()
    cases = guest.cases()
    for case in cases:
        model = guest.check(direct, case)
        seen.update(model.visits)
    assert seen == set(range(guest.ENTRY, guest.ENTRY + 408, 4))
    prefixes = 0
    for case in (guest.Case(), guest.Case(mode=7), guest.Case(kind=0x8005, alias=3),
                 guest.Case(home_mutation=True, mode=7)):
        for cut in range(guest.Machine(retail, case).run().all_accesses):
            states = []
            for words in (retail, direct):
                machine = guest.Machine(words, case)
                machine.cut = cut
                try:
                    machine.run()
                except guest.AccessBoundary:
                    states.append(guest.state(machine))
                else:
                    raise AssertionError('Expected an access boundary')
            assert states[0] == states[1]
            prefixes += 1
    print('guest cases', len(cases), 'fault prefixes', prefixes, flush=True)

    # Feed the historical caller harness the retail-verified installed object and fresh IDO.
    (tmp / 'baseline/conker/asm').mkdir(parents=True)
    (tmp / 'baseline/conker/asm/142560.s').symlink_to(GAME / 'asm/142560.s')
    (tmp / 'original-target.o').symlink_to(GAME / obj)
    (tmp / 'selected-final').mkdir()
    (tmp / 'selected-final/owner-candidate.o').symlink_to(raw)
    with patch.object(callers, 'o', tmp), patch.object(native.p, 'OUT', tmp), \
            patch.dict(native.p.MANIFEST, selected_source=source.read_text()):
        assert callers.main()['bounded_parent_words_visited'] == 127
        assert len(native.main()['effective_controls']) == 7


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
