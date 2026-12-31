"""Verify the timed map emitter with the current shared trail packet."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_map_particle_emitter_15104c44_match as match
from tools.experiments.alternative_source_draft_word_screen import emit_function
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_map_particle_emitter_15104c44_native as native
from tools.tests import game_map_particle_emitter_15104c44_oracle as guest
from tools.tests import game_map_particle_emitter_15104c44_relation as relation

UNIT = 'src/game_131F30.c'
TARGET = 'build/' + UNIT + '.o'
NAME = 'func_15104C44'
# Each independent group maps output word indices to raw compiler indices.
ORDER = {64: 67, 65: 68, 67: 65, 68: 69, 69: 71, 71: 72, 72: 64}


def ordered(words):
    return [words[ORDER.get(i, i)] for i in range(237)]


def rebase(tmp, raw, refs, symbols):
    asm, missing = emit_function(raw, dict(value=0, size=948), refs, NAME, symbols)
    assert not missing
    with patch.object(match, 'OUT', tmp):
        obj = match.assemble('isolated', asm)
    assert payload(obj, NAME) == (raw, refs)
    for index in range(6):
        entry = guest.ENTRY + index * 0x10000
        shifted = {n: v + (index + 1) * 0x28004 for n, v in symbols.items()}
        script = tmp / 'rebase.ld'
        script.write_text('SECTIONS { .text 0x%X : SUBALIGN(4) { *(.text) } }\n' % entry)
        dest = tmp / 'rebase.elf'
        args = ['mips-linux-gnu-ld', '--no-warn-mismatch', '-T', script, '-o', dest]
        args += [f'--defsym={key}=0x{value:X}' for key, value in shifted.items()]
        subprocess.run(args + [obj], check=True, capture_output=True)
        data = dest.read_bytes()
        at = elf_slot_offset(data, entry, 948)
        linked = list(struct.unpack_from('>237I', data, at))
        assert linked == list(bound_blob(raw, refs, shifted))
        assert ordered(linked) == list(bound_blob(*payload(GAME / TARGET, NAME), shifted))


def verify(tmp, source, ledger):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj.relative_to(GAME), source.relative_to(GAME)],
                   cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / TARGET, NAME)
    assert len(raw) == len(fitted) == 948 and refs == bindings and len(refs) == 27
    assert not any(4 * i in refs for i in ORDER)
    before = struct.unpack('>237I', raw)
    after = struct.unpack('>237I', fitted)
    assert ordered(before) == list(after)
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [int(r['offset'], 0) for r in rows] == [4 * i for i in ORDER]
    for row, i in zip(rows, ORDER):
        assert int(row['expected'], 0) == before[i] != after[i]
        assert int(row['replacement'], 0) == after[i]
        assert row['expected_relocations'] == row['replacement_relocations'] == '-'
        assert not row['insert_after'] and row['omit'] == 'false'
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert syms[NAME] == guest.ENTRY
    symbols = {n: syms[n] for entries in refs.values() for _, n in entries}
    at = elf_slot_offset(elf, guest.ENTRY, 948)
    rom = (GAME / 'conker.us.bin').read_bytes()
    truth = list(struct.unpack_from('>237I', rom, guest.ENTRY - 0x15000000 + 0x2D4B0))
    words = list(bound_blob(raw, refs, symbols))
    assert ordered(words) == truth == list(struct.unpack_from('>237I', elf, at))
    rebase(tmp, raw, refs, symbols)
    # The relation checker compares external reads in order. These adjacent
    # lwc1 instructions read ordinary position.y and height from the same
    # valid emitter, write distinct FP registers and leave s1 unchanged.
    # Exclude a delay slot or an edge into the middle of the pair.
    assert words[64:67] == [0xA3A9008E, 0xC630001C, 0xC62A0010]
    assert truth[66:68] == words[65:67][::-1]
    for pc, word in enumerate(words):
        opcode = word >> 26
        if opcode in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (opcode == 17 and (word >> 21) & 31 == 8):
            delta = struct.unpack('>h', struct.pack('>H', word & 0xffff))[0]
            assert pc + 1 + delta != 66
        assert opcode != 2 and not (opcode == 0 and word & 63 == 8 and word != 0x03E00008)
    comparable = words.copy()
    comparable[65:67] = reversed(words[65:67])
    proof = relation.qualify(truth, comparable)
    assert proof['complete_loop_fixed_point'] and proof['all_private_data_compared_before_helpers']
    assert len(proof['effective_instruction_controls']) == 31
    assert len(guest.instruction_controls(truth)['effective_instruction_controls']) == 8
    print(guest.guest_checks(truth, words), flush=True)
    print(guest.caller_checks(truth, words, GAME.parent), flush=True)
    text = source.read_text()
    start = text.index('typedef MapTrailPoint MapParticlePoint131F30;')
    end = text.index('\n}', text.index('void func_15104C44(')) + 2
    fragment = '#include "game/map_trail.h"\n' + text[start:end]
    print(native.native_checks(tmp, fragment)['profiles'], flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / UNIT, GAME / 'retail_word_patches.us.csv')
