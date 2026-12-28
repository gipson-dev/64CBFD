"""Verify the current animation record loop and its two outgoing call layouts."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_animation_constructor_match as checks

NAME = 'func_15083568'
OWNER = 'src/game/generated_AEB40.c'


class CurrentLoop(checks.GameActorAnimationConstructorMatchTests):
    # Reuse the behavioral oracles without the original placeholder installation.
    def receipt(self, name, **values):
        print(name, values, flush=True)

    def link(self, name, entry, symbols):
        assert entry == checks.screen.ENTRY
        if name == 'original':
            # Independently relocate the descriptor base in the retail words.
            words = self.original.copy()
            base = symbols['D_80086CC4']
            words[15] = (words[15] & 0xffff0000) | (((base + 0x8000) >> 16) & 0xffff)
            words[16] = (words[16] & 0xffff0000) | (base & 0xffff)
            return words
        return list(bound_blob(*self.streams[name], symbols))


def verify(tmp):
    obj = 'build/' + OWNER + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    assert f'--function-object {NAME}={obj}.paired.compact' in plan
    assert '--preserve-relocation-order func_15084558' in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {obj}.paired.compact ' in line]
    assert '-Wo,-nordstore' in cmd
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', OWNER], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 356 and refs == bindings and len(refs) == 4
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    offsets = [int(r['offset'], 0) for r in rows]
    assert offsets == [i * 4 for i in (21, 24, 27, 47, 57, 62)]
    fixed = bytearray(raw)
    for row, offset in zip(rows, offsets):
        assert offset not in refs
        assert struct.unpack_from('>I', raw, offset)[0] == int(row['expected'], 0)
        struct.pack_into('>I', fixed, offset, int(row['replacement'], 0))
    assert fixed == fitted

    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()

    def linked(address, size, pos):
        off = checks.elf_slot_offset(elf, address, size)
        blob = elf[off:off + size]
        assert blob == rom[pos:pos + size] and len(blob) == size
        return blob

    case = CurrentLoop()
    case.out = tmp
    case.original = list(struct.unpack('>89I', linked(0x15083568, 356, 0xB0A18)))
    case.streams = {'selected': (raw, refs), 'fitted': (fitted, bindings)}
    case.raw = list(bound_blob(raw, refs))
    case.fitted = list(bound_blob(fitted, bindings))
    assert case.original == case.fitted
    request = checks.request
    case.helpers = {}
    for address, words in ((request.screen.ENTRY, 30), (request.LIST, 19),
                           (request.CLASSIFIER, 11), (request.lookup.screen.ENTRY, 24),
                           (request.CALLER, 60)):
        blob = linked(address, words * 4, address - 0x15000000 + 0x2D4B0)
        case.helpers[address] = list(struct.unpack(f'>{words}I', blob))

    start, vram, end, _ = checks.load_game_data_layout(GAME)
    case.assets = {}
    for animation in (5, 6, 7, 10, 11, 0x17, 0x23, 0x44):
        address = checks.descriptor_address(animation)
        descriptor = linked(address, 8, start + address - vram)
        records = struct.unpack_from('>I', descriptor)[0]
        size = descriptor[4] * 16
        assert vram <= records and start + records - vram + size <= end
        case.assets[animation] = descriptor, records, linked(records, size, start + records - vram)

    source = (GAME / OWNER).read_text()
    pos = source.index('u8 *func_15083568(u8 *actor')
    body = source[pos:source.index('\n}', pos) + 2]
    with patch.object(checks.screen, 'SELECTED', body):
        case.test_07_native32_complete_C_both_typed_stack_packets_and_live_callbacks()
    case.test_03_private_aliases_strict_fault_prefixes_and_null_record_boundary()
    case.test_08_actual_record_caller_request_lookup_list_classifier_constructor_chain()
    case.test_02_all_record_types_widths_live_count_pointer_and_float_bits()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
