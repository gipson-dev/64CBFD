"""Verify the nine remaining owner/motion register substitutions in game_EF410."""
import csv
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.check_motion_effect_150c2c00_pool import verify as check_pool
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_motion_effect_150c2c00_qualification as suite
from tools.tests.game_motion_effect_150c2c00_guards import gpr_fields

UNIT = 'src/game_EF410.c'
source = suite.s


def swap_saved(word):
    for shift in gpr_fields(word):
        if (word >> shift) & 31 in (18, 19):
            word ^= 1 << shift
    return word


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    raw = tmp / 'raw.o'
    check_pool(raw, motion_xz=True)
    code, refs = payload(raw, source.NAME)
    fitted, bindings = payload(GAME / obj, source.NAME)
    assert len(code) == len(fitted) == 972 and len(refs) == len(bindings) == 58
    assert {at: [(kind, 'D_800A02C0' if n == '.rodata' else n) for kind, n in pairs]
            for at, pairs in refs.items()} == bindings
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    symbols['.rodata'] = symbols['D_800A02C0']
    pool = sections(raw)['.rodata'][1]
    assert pool == rom[0x244D80:0x244DD0]
    assert symbols['.rodata'] == 0x800A02C0
    truth = list(struct.unpack_from('>243I', rom, source.ROM))
    actual = list(bound_blob(code, refs, symbols))
    linked = list(bound_blob(fitted, bindings, symbols))
    offset = elf_slot_offset(elf, source.ENTRY, 972)
    assert truth == linked == list(struct.unpack_from('>243I', elf, offset))
    # Only the live pointers trade registers. Saves keep their ABI homes.
    normalized = actual.copy()
    assert actual[1] == 0xAFB20054 and actual[8] == 0xAFB30058
    normalized[1], normalized[8] = actual[8], actual[1]
    for i in range(2, 227):
        if i != 8:
            normalized[i] = swap_saved(actual[i])
    assert normalized == truth
    changes = {4*i: (x, y) for i, (x, y) in enumerate(zip(actual, truth)) if x != y}
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    assert len(rows) == len(changes) == 9
    assert {int(r['offset'], 16): (int(r['expected'], 16), int(r['replacement'], 16))
            for r in rows} == changes
    assert changes.keys().isdisjoint(refs)

    # Check that a changed body or literal pool cannot pass the production check.
    data = raw.read_bytes()
    for part in (code, pool):
        assert data.count(part) == 1
        bad = tmp / 'invalid.o'
        pos = data.index(part)
        bad.write_bytes(data[:pos] + bytes([data[pos] ^ 1]) + data[pos+1:])
        try:
            check_pool(bad, motion_xz=True)
        except ValueError:
            continue
        raise AssertionError('changed compiler output accepted')

    # Move a relocation to the adjacent instruction without changing the body.
    from tools.pad_generated_object import parse_object
    start = parse_object(raw)[1][source.NAME]['value']
    records = sections(raw)['.rel.text'][1]
    index = next(i for i in range(0, len(records), 8)
                 if struct.unpack_from('>I', records, i)[0] == start + min(refs))
    pos = data.index(records) + index
    bad.write_bytes(data[:pos] + struct.pack('>I', start + min(refs) + 4) + data[pos+4:])
    try:
        check_pool(bad, motion_xz=True)
    except ValueError as error:
        assert 'relocation' in str(error)
    else:
        raise AssertionError('changed relocation accepted')

    # Run the existing guest, dispatcher and native suite on this exact owner.
    baseline = tmp / 'production-baseline' / source.SOURCE
    baseline.parent.mkdir(parents=True)
    baseline.write_text(owner)
    (tmp / 'recovered.c').write_text(owner)
    run_native = suite.native.main

    def native(controls_override, **options):
        controls_override.update(
            motion=('motionX * motion[0] + motionZ', 'motionX * motion[0] - motionZ'),
            cached=('5.86594248f + 0.957203984f', '5.86594248f - 0.957203984f'))
        run_native(controls_override=controls_override, **options)

    def current(snapshot):
        assert snapshot == (tmp / 'recovered.c').read_text()
        return snapshot

    with patch.multiple(source, OUT=tmp, programs=lambda: (truth, actual, linked),
                        proposed=current), patch.object(suite.native, 'main', native):
        suite.main()
    assert json.loads((tmp / 'native-report.json').read_text())['source_installed']


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
