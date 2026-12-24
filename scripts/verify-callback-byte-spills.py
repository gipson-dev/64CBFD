"""Check both direct byte spills, their registered callbacks and native behavior."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests import test_game_linked_owner_retirement as owner
from tools.tests import test_game_timed_packet_callback_match as packet

GAME = ROOT / 'conker'


def check_owner(tmp, body, words, rom, elf):
    case = owner.LinkedOwnerRetirementTests()
    case.out, case.rom, case.receipt = tmp, rom, {}
    case.values = {'conker/build/conker.us.elf': elf}
    case.truth = list(struct.unpack_from('>44I', rom, 0x1D237C))
    case.fit = words
    case.parent = list(struct.unpack_from('>45I', rom, 0x176714))
    case.table = list(struct.unpack_from('>98I', rom, owner.TABLE_ROM))
    case.exit_table = list(struct.unpack_from('>10I', rom, owner.EXIT_ROM))
    case.test_04_registration_complete_original_parent_and_real_update_path()
    visited = set()
    for live, same, cap, state, mode, phase in itertools.product(
            (0, 1), (False, True), (0, 1), range(256), (0, 3), (0, 8)):
        model = case.compare(owner.Case(live, same, cap, state, state, mode), phase)
        visited.update(model.visits)
    assert set(range(0x151A4ECC, 0x151A4F7C, 4)) <= visited
    for alias, mode, phase in itertools.product(range(4), (0, 1, 2, 4, 8, 16), (0, 8)):
        case.compare(owner.Case(1, True, 1, 0, 255, mode, alias), phase)
    with patch.object(owner.source, 'SELECTED', body):
        case.test_03_native32_defined_typed_storage_and_eleven_controls()
    print('Owner link', case.receipt)


def check_packet(tmp, body):
    packet.match.registry_evidence(ROOT)
    packet.TimedPacketCallbackTest().test_guest_semantics_cover_every_word()
    # The original full-result negative dropped an explicit mask. With a byte
    # destination the equivalent mistake is widening the completion flag.
    widened = body.replace('u8 remove = 0;', 's32 remove = 0;')
    assert widened != body
    for opt, variant, expected in [('-O0', body, 0), ('-O2', body, 0),
                                   ('-O3', body, 0), ('-O2', widened, 1)]:
        source = tmp / 'packet.c'
        exe = tmp / 'packet'
        source.write_text(packet.native_source(variant))
        subprocess.run(['gcc', opt, '-std=c99', '-fno-strict-aliasing', '-Wall', '-Werror',
                        '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error',
                        source, '-o', exe], check=True)
        assert subprocess.run([exe]).returncode == expected
    print('Packet passed 264 guest cases and three native profiles')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    for unit, entry, count in [('188F90', 0x1515BAE0, 68), ('1D0840', 0x151A4ECC, 44)]:
        name = f'func_{entry:X}'
        assert name not in guards
        source = (GAME / f'src/game/generated_{unit}.c').read_text()
        start = source.index('void ' + name + '(')
        body = source[start:source.index('\n}', start)+2]
        obj, _ = compile_owner(ROOT, tmp, source, name)
        text, symbols, refs = parse_object(obj)
        i, size = symbols[name]['value'], symbols[name]['size']
        assert size == count * 4
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
        words = list(bound_blob(text[i:i+size], relocs))
        code = struct.pack(f'>{count}I', *words)
        offset = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        assert code == elf[offset:offset+size] == rom[start:start+size]
        print(name, count, 'exact words', len(relocs), 'relocations')
        if unit == '188F90':
            check_packet(tmp, body)
        else:
            check_owner(tmp, body, words, rom, elf)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
