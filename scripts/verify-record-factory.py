"""Verify the packed 49-argument Game record factory directly from C."""
from pathlib import Path
import csv
import json
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_record_factory as spec
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests.test_game_record_factory import (
    AccessFault, FactoryOracle, RECORD, RecordFactoryTests, STACK, state,
)

GAME = ROOT / 'conker'


def check_faults(raw, truth):
    args = tuple((0x87654321 + i * 0x1020304) & 0xFFFFFFFF for i in range(49))
    count = 0
    for phase in (0, 8):
        for result in (0, RECORD, STACK + phase, STACK + phase + 0x70):
            baseline = FactoryOracle(truth, args, result, phase, 1).run()
            for fault in range(baseline.accesses):
                models = [FactoryOracle(words, args, result, phase, 1, fault) for words in (raw, truth)]
                for model in models:
                    try:
                        model.run()
                    except AccessFault:
                        continue
                    raise AssertionError(f'expected fault at access {fault}')
                assert state(models[0]) == state(models[1])
                count += 1
    print(count, 'fault prefixes matched')


def verify(tmp):
    source = (GAME / 'src/game/generated_19A8B0.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == spec.FUNCTION for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[spec.FUNCTION]['value'], symbols[spec.FUNCTION]['size']
    assert size == 500
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert relocs == spec.RELOCATIONS
    raw = list(bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, spec.ENTRY, size)
    linked = list(struct.unpack_from('>125I', elf, offset))
    truth = list(struct.unpack_from('>125I', rom, spec.ROM))
    assert raw == linked == truth
    jal = struct.pack('>I', 0x0C000000 | ((spec.ENTRY >> 2) & 0x3FFFFFF))
    callers = [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal]
    with (GAME / 'progress.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['section'] == 'game']
    owners, functions = {}, set()
    for site in callers:
        pc = 0x15000000 + site - 0x2D4B0
        row, = [r for r in rows if int(r['offset']) <= pc < int(r['offset']) + int(r['length'])]
        key = row['filename']
        if key not in owners:
            path, = (GAME / 'build/src').rglob(key+'.c.o')
            owners[key] = parse_object(path)
        _, symbols, refs = owners[key]
        functions.add(row['function'])
        at = symbols[row['function']]['value'] + pc - int(row['offset'])
        assert refs[at] == [('R_MIPS_26', spec.FUNCTION)]
        linked_at = elf_slot_offset(elf, pc, 8)
        assert elf[linked_at:linked_at+8] == rom[site:site+8]
    assert (len(callers), len(functions), len(owners)) == (15, 13, 5)
    print('Verified all 15 direct Game calls and delay slots')

    # Use the current compiler output with the original behavioral fixtures.
    # The historical setup and raw-vs-guarded inequality apply only to Note 1392.
    case = RecordFactoryTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.raw, case.words, case.truth = raw, linked, truth
    (tmp / 'before-elf').write_bytes(elf)
    case.test_02_all_fields_null_high_bits_live_provider_and_guest_aliases()
    check_faults(raw, truth)
    case.test_07_actual_wrapper_factory_and_current_allocator_chain()
    with patch.object(spec, 'SELECTED', body(source, spec.FUNCTION)):
        case.test_05_native32_selected_body_with_endianness_invariant_flag_words()
    for report in ('fields', 'chain', 'native'):
        print(report, json.loads((tmp / (report+'.json')).read_text()))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
