"""Check actor slot refill code, live input reloads and the caller skip branch."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_slot_refill_match as refill

OWNER = 'src/game/generated_157840.c'
FUNCTION = 'func_1512B53C'


def caller_window(rom, program):
    window = list(struct.unpack_from('>11I', rom, 0x158204))
    body = {refill.ENTRY + 4*i: word for i, word in enumerate(program)}
    for counter, count in itertools.product((0, 1, -1, -32768, 32767), (0, 0x40200000, 0x7FC12345)):
        initial = refill.fixture(counter, count, 3)
        expected, result = refill.reference(initial)
        machine = refill.Oracle(window, initial, 0x1512AD54, body)
        machine.end_fallthrough = 0x1512AD7C
        machine.end_skip = 0x1512B0EC
        machine.code = refill.Code(dict(machine.code), machine)
        try:
            machine.run()
        except refill.WindowEnd as end:
            assert end.args[0] == (machine.end_skip if result else machine.end_fallthrough)
        else:
            raise AssertionError('caller did not leave window')
        assert refill.public(machine.memory) == refill.public(expected)
        assert machine.r[2] == result and machine.r[16] == refill.ACTOR
        assert machine.r[29] == refill.STACK - 0x70
        assert machine.calls == [(refill.ENTRY, (refill.ACTOR,))]


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == FUNCTION]
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(GAME / obj, FUNCTION)
    assert len(code) == len(target) == 192
    assert refs == {20: [('R_MIPS_HI16', 'D_800BE628')], 32: [('R_MIPS_LO16', 'D_800BE628')]}
    assert bindings == {4: refs[20], 8: refs[32]}
    for row in rows:
        offset = int(row['offset'], 0)
        for field, relocations in [('expected_relocations', refs), ('replacement_relocations', bindings)]:
            assert row[field] == (':'.join(relocations[offset][0]) if offset in relocations else '-')
    guards = [(int(r['offset'], 0), int(r['expected'], 0), int(r['replacement'], 0)) for r in rows]
    assert len(guards) == 10 and guards == [(i*4, x, y) for i, (x, y) in enumerate(zip(
        struct.unpack('>48I', code), struct.unpack('>48I', target))) if x != y]
    assert code[48:] == target[48:]
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    pos = elf_slot_offset(elf, refill.ENTRY, 192)
    truth = list(struct.unpack_from('>48I', rom, 0x1589EC))
    assert truth == bound_blob(target, bindings, symbols) == list(struct.unpack_from('>48I', elf, pos))
    cases = refill.ActorSlotRefillTests()
    cases.truth, cases.raw = truth, bound_blob(code, refs, symbols)
    cases.receipt = {}
    cases.test_02_raw_C_guest_cases_aliases_and_fired_access_prefixes()
    caller_window(rom, cases.raw)
    print(cases.receipt['guest'], '15 caller windows passed', flush=True)

    # Reuse the original fixture with a stride mutation on the new typed record.
    text = source.read_text()
    start = text.index('/* Reset each active slot marker')
    selected = text[start:text.index('\n}', start) + 2]
    with patch.object(refill.source, 'SELECTED', selected):
        variants = refill.controls()
        variants['wrong_stride'] = variants['wrong_stride'].replace('tail[0x178]', 'tail[0x174]')
        assert all(selected not in variant for variant in variants.values())
        with patch.object(refill, 'controls', return_value=variants):
            harness = refill.native_harness()
    exe = tmp / 'native'
    for opt in ['-O0', '-O2', '-O3']:
        command = refill.native_command(opt) + ['-mstackrealign', '-fno-strict-aliasing',
                                                '-x', 'c', '-', '-o', exe]
        subprocess.run(command, cwd=GAME.parent, input=harness.encode(), check=True)
        subprocess.run([exe], timeout=90, check=True)
        print(opt, '67584 native cases and seven controls passed', flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
