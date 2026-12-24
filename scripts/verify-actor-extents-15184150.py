"""Check the unpatched actor extent query, its distance gate and native outputs."""
from contextlib import redirect_stdout
import csv
import io
import itertools
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_actor_matrix_extents_15184150_sequenced_guest as guest
from tools.tests import game_actor_matrix_extents_15184150_sequenced_callers as callers
from tools.tests import game_actor_matrix_extents_15184150_sequenced_native as native

GAME = ROOT / 'conker'
OWNER = GAME / 'src/game/generated_1B1600.c'


def verify_native(tmp, source):
    # Supply the live translation unit to the historical harness in a fresh directory.
    class LivePacket:
        MANIFEST = {'selected_source': source}

        @staticmethod
        def installed():
            return OWNER.read_text() == source

        @staticmethod
        def prepare():
            assert LivePacket.installed()
            assert tmp.is_dir()

    with patch.object(native, 'target_packet', LivePacket), patch.object(native, 'O', tmp):
        with redirect_stdout(io.StringIO()):
            report = native.main()
    assert report['source_installed'] and len(report['profiles']) == 3
    assert report['return_value_always_discarded'] and report['warning_records']
    print(report['cases_per_profile'], 'native cases per profile,',
          len(report['effective_controls']), 'negative controls',
          'with the existing partial-return warning', flush=True)


def verify_guest(words, retail):
    rows = guest.corpus()
    seen = set()
    for case in rows:
        initial = guest.fixture(case)
        model = guest.Oracle(words, case, initial).run()
        truth = guest.Oracle(retail, case, initial).run()
        assert guest.state(model) == guest.state(truth)
        assert model.r[16:24] == model.before[16:24] and model.r[28:] == model.before[28:]
        assert model.f[20:] == model.before_f[20:]
        if case.alias < 12:
            wanted, calls = guest.reference(initial, case)
            assert guest.public(model.memory) == guest.public(wanted) and model.calls == calls
        seen.update(model.visits)
    assert {(pc-guest.ENTRY)//4 for pc in seen} == guest.CFG(words)
    print(len(rows), 'guest cases,', len(seen), 'reachable words', flush=True)


def verify_parent(rom, words):
    jal = struct.pack('>I', 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF))
    assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == [0x1B239C]
    parent = list(struct.unpack_from('>109I', rom, 0x1B22A0))
    visits = set()
    rows = itertools.product((0, 2, 8), (0, 1, 2, 6), range(12),
                             (0x80000000, 0xFFFFFFFF, 0, 1, 2000, 2001, 0x7FFFFFFF),
                             (0, 1), (0, 8))
    for i, (count, pattern, alias, distance, mutation, phase) in enumerate(rows):
        case = guest.cases.Case((0, 1, 25)[i%3], (0, 59, 117, 186)[i%4], 1, 0,
                                count, alias, mutation, pattern, phase, i%3)
        visits.update(callers.machine(parent, words, case, (i//3)%3, distance).visits)
    case = guest.cases.Case(1, 59, 1, 0, 2, 0, 0, 1, 0, 0)
    baseline = callers.machine(parent, words, case, 1, 1)
    for poison in (0, 0xFFFFFFFF, 0x7FC00000):
        assert guest.state(callers.machine(parent, words, case, 1, 1, poison)) == guest.state(baseline)
    assert {(pc-callers.PARENT)//4 for pc in visits if callers.PARENT <= pc < callers.PARENT+436} == guest.CFG(parent)
    print(i+1, 'caller cases and three unused-return checks passed', flush=True)


def verify(tmp):
    source = OWNER.read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != 'func_15184150' for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'owner')
    words = list(guest.objects.bound(obj))
    rom = (GAME / 'conker.us.bin').read_bytes()
    retail = list(struct.unpack_from('>134I', rom, 0x1B1600))
    assert words == retail
    verify_native(tmp, source)
    verify_guest(words, retail)
    verify_parent(rom, words)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
