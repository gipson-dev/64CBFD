"""Check the current cached-target callback against the original US slot and its callers."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_target_terminal_150b963c_screen as screen
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob


def previous_layout(words):
    """Translate only the frame and local offsets to replay Note 2549's proof."""
    result = list(words)
    moved = 0
    for i, word in enumerate(words):
        op, base, dest = word >> 26, word >> 21 & 31, word >> 16 & 31
        if base != 29:
            continue
        offset = word & 65535
        if op == 9 and dest == 29:
            assert (i, offset) in ((0, (-384 & 65535)), (431, 384))
            result[i] += -8 if i == 0 else 8
        elif offset >= 108:
            # Descriptor addresses, field accesses and private floating spills.
            # Outgoing arguments and saved registers keep their offsets.
            assert op in (9, 32, 33, 35, 36, 37, 40, 41, 42, 43, 46, 49, 53, 57, 61)
            assert offset <= 364
            result[i] += 16
            moved += 1
        else:
            assert offset <= 84
    assert moved == 87
    return result


def check_rows(raw, refs, rows, expected):
    """Validate each surviving guard against the independent instruction schedule."""
    by_offset = {int(row['offset'], 0): row for row in rows}
    assert len(by_offset) == len(rows)
    result, bindings = [], {}
    for offset in range(0, len(raw), 4):
        word = int.from_bytes(raw[offset:offset + 4], 'big')
        row = by_offset.pop(offset, None)
        relocs = refs.get(offset, [])
        if row:
            assert row['omit'] == 'false' and int(row['expected'], 0) == word
            assert row['expected_relocations'] == (','.join(':'.join(r) for r in relocs) or '-')
            word = int(row['replacement'], 0)
            target = row['replacement_relocations']
            relocs = [] if target == '-' else [tuple(target.split(':'))]
        if relocs:
            bindings[4 * len(result)] = relocs
        result.append(word)
        if row and row['insert_after']:
            assert row['insert_after_relocations'] in ('', '-')
            result.append(int(row['insert_after'], 0))
    assert not by_offset and (result, bindings) == expected


def verify(owner, ledger, image, out):
    from tools.experiments import game_target_terminal_150b963c_match as match
    from tools.tests import game_target_terminal_150b963c_oracle as guest
    from tools.tests import game_target_terminal_150b963c_callers as caller
    from tools.tests import game_target_terminal_150b963c_factory as factory
    from tools.tests import game_target_terminal_150b963c_fitting_native as native

    c = ROOT / 'conker'
    plan = subprocess.check_output(['make', '--no-print-directory', '-Bn',
                                    'build/src/game/generated_E5E90.c.o'], cwd=c, text=True)
    cmd, = [shlex.split(x) for x in plan.splitlines()
            if '/cc -c' in x and x.endswith('src/game/generated_E5E90.c')]
    obj = out / 'owner.o'
    subprocess.run(cmd[:-2] + [obj.relative_to(c), owner.relative_to(c)], cwd=c, check=True)
    raw, refs = payload(obj, screen.NAME)
    assert hashlib.sha256(raw).hexdigest() == 'cd06d00bfbcdc3f73f4a2803bb3a873ca33ede538fcc1caa7473fecc62e1fd1e'
    old = previous_layout(struct.unpack('>434I', raw))
    match.normalizer.verify(old, refs)
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == screen.NAME]
    assert len(rows) == 167 and sum(bool(r['insert_after']) for r in rows) == 4
    check_rows(raw, refs, rows, match.normalizer.derive(old, refs))
    rom = (c / 'conker.us.bin').read_bytes()
    gold = rom[screen.ROM:screen.ROM + screen.SIZE]
    elf = image.read_bytes()
    at = elf_slot_offset(elf, screen.ENTRY, screen.SIZE)
    assert elf[at:at + screen.SIZE] == gold
    words = bound_blob(raw, refs, screen.symbols())
    state = dict(raw_words=words, retail_words=list(struct.unpack('>438I', gold)), rom=rom)
    derive = match.normalizer.derive

    def normalize(current):
        return derive(previous_layout(current))

    assert normalize(words) == state['retail_words']
    source = owner.read_text()
    start = source.index('s32 func_150B963C(u8 *actor) {')
    body = source[start:source.index('\n}', start) + 2]
    layout = guest.layout
    # The current raw and retail programs now expose identical descriptor addresses.
    with patch.object(guest, 'layout', lambda home, kind: layout(home, 'retail')), \
         patch.object(match.normalizer, 'derive', normalize), \
         patch.object(match, 'FROZEN', ROOT), patch.object(match, 'OUT', out), \
         patch.object(native.s, 'OUT', out), patch.dict(native.s.PIN, body=body):
        assert guest.run(state)['cases'] == 1920
        assert caller.run(state)['cases'] == 1920
        row = factory.run(state)
        assert row['cases'] == 256 and row['production_wrapper_is_retail']
        assert row['memcpy_words_visited'] == 11
        row = native.run(state)
        assert (row['cases_per_positive_run'], row['positive_runs'], row['effective_negatives']) == (384, 3, 10)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as tmp, \
         patch.object(screen, 'FROZEN', ROOT), patch.object(screen, 'OUT', Path(tmp)):
        verify(ROOT / screen.SOURCE, ROOT / 'conker/retail_word_patches.us.csv',
               ROOT / 'conker/build/conker.us.elf', Path(tmp))
