"""Exercise the current owner attachment preset and its retail caller."""
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_owner_descriptor_preset as preset

UNIT = 'src/game/generated_1D0840.c'


def exercise(tmp, source, obj):
    spec = preset.source
    test = preset.OwnerDescriptorPresetTests()
    test.out = tmp
    test.receipt = {}
    test.rom = (GAME / 'conker.us.bin').read_bytes()
    test.truth = list(struct.unpack_from('>42I', test.rom, spec.ROM))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    test.values = {'conker/build/conker.us.elf': elf}
    target = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if '/cc -c ' in line and ' -o ' + target + '.compact ' in line]
    raw = tmp / 'preset.o'
    subprocess.run([*args[:-2], raw, source], cwd=GAME, check=True)
    test.raw, test.words = [list(bound_blob(*payload(path, spec.FUNCTION), preset.SYMBOLS))
                            for path in (raw, obj)]
    assert test.truth == test.words
    assert [i for i, pair in enumerate(zip(test.raw, test.words))
            if pair[0] != pair[1]] == [12, 13, 14, 27, 28, 29, 30, 31, 34]
    seen = set()
    for v, null, phase in itertools.product(range(256), (False, True), (0, 8)):
        case = preset.Case(variant=v, null=null, byte=v ^ 0xA5, effects=v % 4, bits=preset.BITS[v % 8])
        retail, _ = test.compare(case, phase)
        seen.update(retail.visits)
        actual = preset.PresetOracle(test.raw, preset.fixture(case, phase), case, phase).run()
        assert (actual.packets, actual.calls, preset.public(actual.memory)) == (
            retail.packets, retail.calls, preset.public(retail.memory))
    assert len(seen) == 42
    # The dispatcher was still a stub when the historical fixture was written.
    at = spec.elf_slot_offset(elf, 0x151A3390, 0xCC)
    assert elf[at:at+0xCC] == test.rom[0x1D0840:0x1D090C]
    test.test_07_original_constructor_allocation_copy_and_owner_gate()
    text = source.read_text()
    start = text.index('void func_151A4590(u8 * volatile owner')
    body = text[start:text.index('\n}', start)+2]
    decl = text[text.index('typedef struct {\n    u32 zero0, zero4;'):text.index('void func_151A4E9C(')]
    with patch.object(spec, 'SELECTED', body), patch.object(spec, 'DECLARATIONS', decl):
        test.test_03_native32_and_effective_defined_wrong_C()
    print('1024 guest cases, 42 words, caller through delay slot,', test.receipt)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        exercise(Path(directory), GAME / UNIT, GAME / ('build/' + UNIT + '.o'))
