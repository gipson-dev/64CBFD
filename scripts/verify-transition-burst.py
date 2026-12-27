"""Verify the direct transition burst, caller and retained six-float pool."""
import itertools
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path


from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_classifier_candidates import sections
from tools.tests import game_transition_completion_oracle as model
from tools.tests import game_transition_frame_native as fixture
from tools.tests.test_game_projected_packet_draw import native_command

UNIT = 'src/game/generated_FC5F0.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def guest(words):
    child_counts = set()
    count = 0
    for memory, seed, pattern, mode, phase in model.cases():
        expected, calls, children = model.reference(memory, seed, pattern, mode)
        machine = model.CompletionOracle(words, memory, ROM, seed, pattern, mode, phase).run()
        assert machine.calls == calls and machine.r[2] == 1
        assert model.public(machine.memory, pattern, mode, children) == expected
        child_counts.add(children)
        count += 1
    assert count == 2304 and child_counts == {0, 2, 3, 4, 5}
    entry, join = 0x15154CE8, 0x15154D14
    caller = list(struct.unpack('>11I', linked(entry, 44)))
    connected = {0x150CF800 + 4*i: w for i, w in enumerate(words)}
    connected[join] = 0xFFFFFFFF
    assert struct.unpack_from('>I', ROM, 0x22F7B8)[0] == 0x150CF800
    for flags, progress, seed, pattern, mode, phase in itertools.product(
            (0, 1), (0., 1.), range(4), (0, 2), (0, 1), (0, 8)):
        memory = model.fixture(flags, progress, 1., seed)
        model.put(memory, 0x8008ACF8, 0x150CF800)
        model.put(memory, model.STACK + phase + 0x20, model.RECORD)
        model.put(memory, model.STACK + phase + 0x1B, 0, 1)
        expected, calls, children = model.reference(memory, seed, pattern, mode)
        m = model.CompletionOracle(caller, memory, ROM, seed, pattern, mode, phase, entry, connected)
        m.r[11], m.r[5] = 48, 0
        try:
            m.run()
        except model.CallerJoin:
            assert (m.current_pc, m.forwarded, m.r[2], m.r[4], m.r[5]) == (
                join, model.RECORD, 1, model.RECORD, 0)
        else:
            raise AssertionError('Missed callback return')
        assert m.calls == calls and model.public(m.memory, pattern, mode, children) == expected
    print('2304 guest cases and 128 caller windows passed', flush=True)


def native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('s32 func_150CF800(u8 *record) {')
    body = text[start:text.index('\n}', start)+2]
    caller, driver = tmp / 'caller.c', tmp / 'driver.c'
    caller.write_text(fixture.CALLER)
    driver.write_text(fixture.DRIVER)
    path, exe = tmp / 'burst.c', tmp / 'burst'
    control = body.replace(' | 0x10 | 0x20;', ' | 0x20;')
    assert body != control
    for opt in ('-O0', '-O2', '-O3'):
        for variant, wanted in [(body, 0), (control, 22)]:
            path.write_text(fixture.HEADER + variant + '\n')
            subprocess.run(native_command(opt) + ['-mstackrealign', '-malign-double', path,
                           caller, driver, '-o', exe], cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == wanted
    print('5184 native cases and three missing-bit controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_150CF800'
    code, refs = payload(obj, name)
    assert len(code) == 1004 and len(refs) == 31
    pool = sections(obj)['.rodata'][1]
    pos = elf_slot_offset(ELF, 0x800A0860, 24)
    assert len(pool) == 32 and pool[:24] == ELF[pos:pos+24] == ROM[0x245320:0x245338]
    assert SYMS['D_800A0860'] == 0x800A0860
    assert sum(n == '.rodata' for row in refs.values() for _, n in row) == 12
    bindings = {i: [(kind, 'D_800A0860' if n == '.rodata' else n) for kind, n in row]
                for i, row in refs.items()}
    assert (code, bindings) == payload(GAME / TARGET, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    words = bound_blob(code, bindings, SYMS, elf_order=True)
    assert struct.pack('>251I', *words) == linked(0x150CF800, 1004)
    guest(words)
    native(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
