"""Verify the record value callback from fresh IDO output through its caller."""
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
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_record_value_restore_match as model

UNIT = 'src/game/generated_142560.c'
NAME = 'func_151152A8'
ENTRY = 0x151152A8


def compile_slot(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '-O2' in cmd and '--function-object '+NAME+'=' not in plan
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp/'raw.o', NAME)
    assert len(raw) == 192 and len(refs) == 6 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    return raw, refs


def check_windows(case, image):
    install = list(struct.unpack('>22I', image(0x1509EBBC, 0xCC06C, 88)))
    call = list(struct.unpack('>5I', image(0x15113EE0, 0x141390, 20)))
    table = model.source.TABLE+72
    row = image(table, 0x22D798, 12)
    memory, _, _ = model.fixture(model.Case())
    model.put(memory, model.COMMAND+8, 6)
    memory.update({table+i: b for i, b in enumerate(row)})
    m = model.RestoreOracle(install, memory, entry=0x1509EBBC)
    m.r[2], m.r[16] = model.RECORD, model.COMMAND
    m.window_end = 0x1509ED5C
    m.code = model.WindowCode(dict(m.code), m)
    with case.assertRaises(model.WindowBoundary):
        m.run()
    assert model.read(m.memory, model.RECORD+0x38) == ENTRY
    assert model.read(m.memory, model.RECORD+0x78) == m.memory[model.RECORD+0x92] == 0
    for c in (model.Case(), model.Case(baseline=0), model.Case(flags=4),
              model.Case(flags=4, current=-32768), model.Case(ticks=0x80000000)):
        initial, ticks, factor = model.fixture(c)
        model.put(initial, model.RECORD+0x38, ENTRY)
        expected = model.reference(initial, ticks, factor)
        m = model.RestoreOracle(call, initial, c, entry=0x15113EE0,
                                connected={ENTRY+i*4: w for i, w in enumerate(case.words)})
        m.r[16], m.r[30] = model.RECORD, 10
        m.window_end = 0x15113EF4
        m.code = model.WindowCode(dict(m.code), m)
        with case.assertRaises(model.WindowBoundary):
            m.run()
        assert m.memory == expected and m.calls == [(ENTRY, (model.RECORD,))] and m.r[30] == 11


def verify(tmp):
    raw, refs = compile_slot(tmp)
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()

    def image(address, offset, size):
        at = elf_slot_offset(elf, address, size)
        assert elf[at:at+size] == rom[offset:offset+size]
        return rom[offset:offset+size]

    case = model.RecordValueRestoreTests()
    case.truth = list(struct.unpack('>48I', image(ENTRY, 0x142758, 192)))
    case.words = list(bound_blob(raw, refs, elf_order=True))
    assert case.words == case.truth
    assert image(0x800A2F8C, 0x247A4C, 4) == bytes.fromhex('3d4ccccd')
    check_windows(case, image)
    seen = set()
    count = 0
    for args in itertools.product((0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF),
                                  (-32768, -1, 0, 1, 32767), (0, 4, 255),
                                  (0x80008000, 0x7FFF7FFF, 0x0003003C, 0xFFFF0000),
                                  (0, 1, 30, 0x80000000)):
        seen.update(case.compare(model.Case(*args)).visits)
        count += 1
    assert seen == set(range(ENTRY, ENTRY+192, 4))-{ENTRY+108}
    for flags in range(256):
        case.compare(model.Case(flags=flags, phase=(flags & 1)*8))
        count += 1
    for offset, mode, clock in itertools.product(range(0, 128, 4), (0, 4), (False, True)):
        c = model.Case(baseline=0, flags=mode, ticks=2, factor=0x3D4CCCCD,
                       tick_alias=offset if clock else -1, factor_alias=-1 if clock else offset)
        initial, ticks, factor = model.fixture(c)
        words = bound_blob(raw, refs, {'D_800BE9E4': ticks, 'D_800A2F8C': factor}, elf_order=True)
        expected = model.reference(initial, ticks, factor)
        assert model.RestoreOracle(words, initial, c).run().memory == expected
        count += 1
    text = (GAME/UNIT).read_text()
    i = text.index('void '+NAME+'(')
    body = text[i:text.index('\n}', i)+2]
    case.fresh, case.receipt = tmp, {}
    with patch.object(model.source, 'SELECTED', body):
        assert all(v != body for v in model.controls().values())
        case.test_04_native32_signed_values_aliases_and_effective_controls()
    print(count, 'MIPS cases, registry install and five indirect calls', case.receipt['native'])


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
