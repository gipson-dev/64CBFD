"""Verify direct event-pair branches and their dispatcher and helper paths."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests import test_game_descriptor_pair_command as descriptor
from tools.tests import test_game_alternate_pair_command as alternate
from tools.tests import test_game_linked_descriptor_command as linked
from tools.tests import test_game_inline_pair_command as inline
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / 'conker'
UNITS = [
    ('11C2B0', descriptor, descriptor.DescriptorPairCommandTests, 'game/generated_1D4E00.c', 22),
    ('1D4E00', alternate, alternate.AlternatePairCommandTests, 'game/generated_1D4E00.c', 22),
    ('1D0840', linked, linked.LinkedDescriptorCommandTests, 'game/generated_174BF0.c', 18),
    ('1E73B0', inline, inline.InlinePairCommandTests, 'game_161520.c', 15),
]


def function(source, entry):
    start = source.index(f'void func_{entry:X}(')
    return source[start:source.index('\n}', start)+2]


def native(tmp, module, body, parent):
    name = f'func_{module.ENTRY:X}'
    # Swapping the reverse companion byte must fail on a second-word match.
    for variant, expected in [(body, 0), (body.replace('event[8]', 'event[9]'), 23)]:
        assert expected == 0 or variant != body
        harness = module.native_harness(variant, parent)
        runner = 'static int run(void) { return runVariant(' + name + '); }'
        unit, exe = tmp / 'native.c', tmp / 'native'
        unit.write_text(harness.replace('BATCH_RUNNER', runner))
        for opt in (('-O2',) if expected else ('-O0', '-O2', '-O3')):
            subprocess.run([*native_command(opt), '-mstackrealign', unit, '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=60).returncode == expected


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}

    def linked_words(entry, count):
        at = elf_slot_offset(elf, entry, count*4)
        start = entry - 0x15000000 + 0x2D4B0
        assert elf[at:at+count*4] == rom[start:start+count*4]
        return list(struct.unpack_from(f'>{count}I', rom, start))

    for key, module, test, parent_path, length in UNITS:
        name = f'func_{module.ENTRY:X}'
        assert name not in guards
        source = (GAME / f'src/game/generated_{key}.c').read_text()
        obj, _ = compile_owner(ROOT, tmp, source, name)
        text, symbols, refs = parse_object(obj)
        i, size = symbols[name]['value'], symbols[name]['size']
        assert size == 168
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
        assert len(relocs) == 1
        words = list(bound_blob(text[i:i+size], relocs))
        case = test()
        case.rom, case.receipt = rom, {}
        case.values = {'conker/build/conker.us.elf': elf}
        case.truth = linked_words(module.ENTRY, 42)
        assert words == case.truth
        case.raw = case.fitted = words
        case.parent = linked_words(module.PARENT, length)
        case.helper = linked_words(module.HELPER, 12 if module is linked else 28)
        parent = function((GAME / 'src' / parent_path).read_text(), module.PARENT)
        native(tmp, module, function(source, module.ENTRY), parent)
        print(name, 'native profiles and reverse-byte control passed', flush=True)
        if module is inline:
            case.test_04_complete_original_current_caller_and_reference_scan()
        else:
            case.test_04_complete_original_current_dispatcher_and_table_registration()
        if module is linked:
            case.test_05_original_current_flag_transfer_helper()
        else:
            case.test_05_original_release_helper_and_provider_limits()
        visits = set()
        for cmd, relation in itertools.product(range(256), range(4)):
            c = module.Case(cmd, relation, cmd % 6, 0, relation)
            visits.update(case.compare(c, (cmd & 1)*8)[0].visits)
        assert visits == set(range(module.ENTRY, module.ENTRY+168, 4)) - {module.ENTRY+128}
        print(name, '1024 guest cases', case.receipt, flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
