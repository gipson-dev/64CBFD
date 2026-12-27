"""Verify signed ring submission, including the real descriptor dispatch window."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_ring_render_submit_oracle as ring


UNIT = 'src/game/generated_193430.c'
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
    helpers = ring.helpers()
    for pc, word in helpers.items():
        assert linked(pc, 4) == struct.pack('>I', word)
    visits = set()
    cases = list(ring.corpus())
    for i, case in enumerate(cases):
        connected = helpers if i % 7 == 0 else None
        machine = ring.Oracle(words, ring.fixture(case), case, connected=connected).run()
        ring.check(machine, case, connected=bool(connected))
        visits.update(machine.visits)
    assert len(cases) == 2688 and set(range(ring.ENTRY, ring.ENTRY+224, 4)) <= visits
    print(len(cases), 'guest cases passed', flush=True)

    entry, stop, descriptor = 0x1516774C, 0x151677A8, 0x8008B578
    window = list(struct.unpack('>23I', linked(entry, stop-entry))) + [0]
    record = ROM[0x230038:0x23006C]
    assert int.from_bytes(record[20:24], 'big') == ring.ENTRY
    code = dict(helpers)
    code.update(zip(range(ring.ENTRY, ring.ENTRY+224, 4), words))
    count = 0
    for old, packed, cache, mutation, callback, display, phase in itertools.product(
            (-32768, 0, 1152, 32767), (0, 0x7FFFFFFF, 0x80000000, 0xFFFF0001),
            range(3), (0, 3), (0, 1), (0, 1), (0, 8)):
        case = ring.Case(old, packed & 3, mutation, cache, 1, phase, packed)
        mem = ring.fixture(case)
        mem.update({descriptor+i: v for i, v in enumerate(record)})
        address = int.from_bytes(record[16:20], 'big') if display else 0
        ring.put(mem, descriptor+16, address)
        ring.put(mem, descriptor+20, ring.ENTRY if callback else 0)
        ring.put(mem, ring.home(case)+0x8C, 4)
        ring.put(mem, ring.home(case)+0x9C, packed)
        cursor = ring.CURSOR + 8*display
        m = ring.Oracle(window, mem, case, entry=entry, connected=code)
        m.r[19], m.r[20], m.r[7] = ring.CURSOR, descriptor, packed
        m.root_cursor, m.window_stop = cursor, stop
        try:
            m.run()
        except ring.WindowBoundary:
            pass
        else:
            raise AssertionError('Missed dispatcher boundary')
        args = (cursor, 4, packed, ring.u32(ring.signed(packed) >> 16))
        assert [a for t, a in m.calls if t == ring.ENTRY] == ([args] if callback else [])
        if callback:
            want, end = ring.reference(case, connected=True, cursor=cursor)
        else:
            want, end = ring.fixture(case), cursor
        expected = ring.public(want)
        expected.update({i: mem[i] for i in range(descriptor, descriptor+52)})
        if display:
            ring.put(expected, ring.CURSOR, 0xDE000000)
            ring.put(expected, ring.CURSOR+4, address)
        ring.put(expected, end, 0xD9FDFFFF)
        ring.put(expected, end+4, 0)
        assert ring.public(m.memory) == expected and m.r[19] == end+8
        assert m.r[29] == ring.home(case) and m.r[20] == descriptor
        count += 1
    print(count, 'dispatcher cases passed', flush=True)


def native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('Gfx *func_151668B8(')
    body = text[start:text.index('\n}', start)+2]
    path, exe = tmp / 'ring.c', tmp / 'ring'
    tests = [(body, opt) for opt in ('-O0', '-O2', '-O3')]
    for old, new in [('0x20 | 0x80', '0x80'), ('[6] | D_800A4AC8[7]', '[6] & D_800A4AC8[7]'),
                     ('>= 0x500', '> 0x500'), ('+= 0x80', '+= 0x40')]:
        assert body.count(old) == 1
        tests.append((body.replace(old, new), '-O2'))
    for variant, opt in tests:
        path.write_text(ring.native_harness(variant))
        subprocess.run(ring.native_command(opt) + ['-fno-strict-aliasing',
                       '-Wl,-Ttext-segment=0x20000000', path, '-o', exe],
                       cwd=GAME.parent, check=True)
        result = subprocess.run([exe], capture_output=True)
        assert not (result.stdout or result.stderr)
        assert result.returncode == 0 if variant == body else 1 <= result.returncode <= 10
    print('SDK32 signed offset sweep and four negative controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    name = 'func_151668B8'
    raw, refs = payload(obj, name)
    assert len(raw) == 224 and len(refs) == 18
    assert (raw, refs) == payload(GAME / TARGET, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    assert SYMS[name] == 0x151668B8
    words = tuple(bound_blob(raw, refs, SYMS))
    assert struct.pack('>56I', *words) == linked(SYMS[name], 224)
    assert all(SYMS[n] == address for n, address in ring.SYMS.items())
    guest(words)
    native(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
