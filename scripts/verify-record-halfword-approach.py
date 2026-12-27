"""Check the unpatched signed halfword approach callback and its two caller windows."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_record_halfword_approach_oracle as oracle

OWNER = 'src/game/generated_142560.c'


def controls(source):
    edits = {
        'unsigned_current': ('s16 value;', 'u16 value;'),
        'unsigned_origin': ('origin = (s16)', 'origin = (u16)'),
        'wrong_rate': ('>> 16) & 0xFFFF', '>> 8) & 0xFFFF'),
        'unsigned_product': ('(s32)((u32)rate * (u32)scale)', '((u32)rate * (u32)scale)'),
        'floor_division': ('(s32)((u32)rate * (u32)scale) / 256', '((s32)((u32)rate * (u32)scale) >> 8)'),
        'wrong_direction': ('APPROACH->value + (u32)step', 'APPROACH->value - (u32)step'),
        'wrong_flags': ('flags &= ~3;', 'flags &= ~7;'),
        'missing_arrived': ('flags |= 3;', 'flags |= 0;'),
        'missing_origin_tag': ('value | 0x80000000', 'value'),
    }
    assert all(source.count(old) == 1 for old, _ in edits.values())
    return {name: source.replace(old, new) for name, (old, new) in edits.items()}


def caller_windows(rom, images):
    def run(machine, end):
        machine.window_end = end
        machine.code = oracle.WindowCode(dict(machine.code), machine)
        try:
            machine.run()
        except oracle.WindowBoundary:
            return
        raise AssertionError('window did not reach its expected exit')

    slot = rom[0x22D918:0x22D924]
    assert slot == struct.pack('>III', oracle.ENTRY, 0, 0)
    memory = oracle.fixture(oracle.Case())
    oracle.put(memory, oracle.COMMAND + 8, 38)
    for i, byte in enumerate(slot):
        memory[oracle.TABLE + 38 * 12 + i] = byte
    installer = list(struct.unpack_from('>22I', rom, 0xCC06C))
    m = oracle.Oracle(installer, memory, entry=0x1509EBBC)
    m.r[2], m.r[16] = oracle.RECORD, oracle.COMMAND
    run(m, 0x1509ED5C)
    assert oracle.read(m.memory, oracle.RECORD + 0x38) == oracle.ENTRY
    assert oracle.read(m.memory, oracle.RECORD + 0x78) == m.memory[oracle.RECORD + 0x92] == 0

    dispatcher = list(struct.unpack_from('>5I', rom, 0x141390))
    count = 0
    for case in itertools.islice(oracle.corpus(), 0, None, 47):
        memory = oracle.fixture(case)
        oracle.put(memory, case.base + 0x38, oracle.ENTRY)
        expected = oracle.reference(memory, case)
        for image in images.values():
            connected = {oracle.ENTRY + i * 4: w for i, w in enumerate(struct.unpack('>56I', image))}
            m = oracle.Oracle(dispatcher, memory, case, entry=0x15113EE0, connected=connected)
            m.r[16], m.r[30] = case.base, 10
            run(m, 0x15113EF4)
            assert m.memory == expected and m.calls == [(oracle.ENTRY, (case.base,))]
            assert m.r[30] == 11
        count += 1
    assert count == 64
    print('Slot 38 installed, 64 dispatch cases per stream')


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(row['function'] == oracle.F for row in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, oracle.F)
    assert len(code) == 224 and not refs
    assert (code, refs) == payload(GAME / obj, oracle.F)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    for va, start, size in ((oracle.ENTRY, 0x1468A4, 224), (0x1509EBBC, 0xCC06C, 88),
                            (0x15113EE0, 0x141390, 20), (0x80088E58, 0x22D918, 12)):
        pos = elf_slot_offset(elf, va, size)
        assert elf[pos:pos+size] == rom[start:start+size], hex(va)
    assert code == rom[0x1468A4:0x146984]
    images = {'original-' + oracle.F + '.o': rom[0x1468A4:0x146984],
              raw.name: code, 'qualified-padded.o': payload(GAME / obj, oracle.F)[0]}

    caller_windows(rom, images)
    text = source.read_text()
    start = text.index('void ' + oracle.F + '(')
    (tmp / 'selected-semantic-input.c').write_text(text[start:text.index('\n}', start)+2])
    with patch.object(oracle, 'o', tmp), patch.object(oracle, 'controls', controls), \
            patch.object(oracle, 'words', lambda name: list(struct.unpack('>56I', images[name]))):
        print(oracle.guest_suite(), flush=True)
        print(oracle.native_suite(), flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
