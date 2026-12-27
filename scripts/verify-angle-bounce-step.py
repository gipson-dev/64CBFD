"""Compare direct IDO angle bounce step with the installed and retail code."""
import csv
import itertools
from pathlib import Path
import shlex
import subprocess
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_angle_bounce_step_15117518_guest as guest
from tools.tests import game_angle_bounce_step_15117518_native as native

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_15117518'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == FUNCTION for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    assert len(code) == 600 and len(refs) == 9
    assert (code, refs) == payload(GAME / obj, FUNCTION)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def original(address, count):
        pos = elf_slot_offset(elf, address, count * 4)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset + count * 4]
        assert data == elf[pos:pos + count * 4]
        return data

    symbols = {name: row[1] for _, name, row, _ in guest.r.symbol_rows(elf) if name}
    direct = tuple(guest.r.bound_blob(code, refs, symbols))
    retail = struct.unpack('>150I', original(guest.ENTRY, 150))
    linked = tuple(guest.r.bound_blob(*payload(GAME / obj, FUNCTION), symbols))
    assert direct == retail == linked and direct[0] == 0x27BDFFC0
    helpers = {}
    for address, count in [(guest.ANGLE, 24), (guest.SOUND, 120)]:
        data = original(address, count)
        helpers.update(zip(range(address, address+len(data), 4), struct.unpack(f'>{count}I', data)))
    for address in (0x15117770, 0x15117798):
        (tmp / f'original-func_{address:X}.bin').write_bytes(original(address, 10))

    with patch.object(guest.r, 'O', tmp):
        verify_guest((retail, linked, direct), helpers)
    verify_native(tmp, source.read_text())


def verify_guest(images, helpers):
    visits = set()
    cases = list(guest.cases())
    for case in cases:
        visits.update(guest.compare(case, images, helpers).visits)
    reachable = set()
    pending = [0]
    while pending:
        index = pending.pop()
        if index in reachable:
            continue
        assert 0 <= index < 150
        word = images[0][index]
        op = word >> 26
        reachable.add(index)
        if word == 0x03E00008:  # jr ra
            reachable.add(index + 1)
        elif op in (4, 5, 20, 21) or (op == 17 and (word >> 21) & 31 == 8):
            reachable.add(index + 1)
            delta = struct.unpack('>h', struct.pack('>H', word & 0xFFFF))[0]
            pending.append(index + 1 + delta)
            if op != 4 or word >> 16 & 1023:  # exclude unconditional b
                pending.append(index + 2)
        else:
            pending.append(index + 1)
    assert len(reachable) == 146
    assert {guest.ENTRY + i*4 for i in reachable} == visits & set(range(guest.ENTRY, guest.ENTRY+600, 4))
    count = 0
    for axis, handle, mutation, velocity, phase in itertools.product(
            (0, 8), (0, 65535), range(4), (0, guest.bits(-2.)), (0, 8)):
        case = guest.Case(axis=axis, handle=handle, mutation=mutation, velocity=velocity, phase=phase)
        guest.compare(case, images, helpers)
        count += 1
    controls = [
        (14, 0x00027DC0, guest.Case(target=511, group=0)),
        (10, 0x460A3100, guest.Case()),
        (5, 0xC4840080, guest.Case(angle=guest.bits(10.), velocity=guest.bits(10.), target=17)),
        (111, 0x44800000, guest.Case(angle=guest.bits(14.), target=17, velocity=0,
                                     acceleration=0, timestep=0, group=0)),
    ]
    for index, word, case in controls:
        guest.compare(case, images, helpers)
        bad = list(images[0])
        bad[index] = word
        try:
            guest.compare(case, (tuple(bad),)*3, helpers)
        except (AssertionError, KeyError):
            continue
        raise AssertionError(('Ineffective guest mutation', index))
    print('guest', len(cases), 'reachable', len(reachable), 'axis callers', count,
          'controls', len(controls), flush=True)


def native_row(case):
    g = guest
    memory, calls, result = g.reference(g.fixture(case), case)
    values = [case.target, case.group, case.sound, case.angle, case.velocity, case.damping,
              case.acceleration, case.timestep, case.epsilon, case.handle, case.mutation, case.seed, result]
    inputs = [str(v) if i in (0, 1, 2, 7) else f'0x{g.u32(v):X}u' for i, v in enumerate(values)]
    outputs = [g.get(memory, g.ACTOR + off, 2 if off == 0x74 else 4)
               for off in (0, 4, 8, 0x3C, 0x74, 0x7C, 0x80, 0x84)]
    globals_out = [g.get(memory, g.EPS), g.get(memory, g.TIME), g.get(memory, g.TABLE+case.group*12, 2)]
    assert len(calls) <= 5

    def words(items):
        return ','.join(f'0x{v:X}u' for v in items)

    log = ['{0x%Xu,%d,{%s}}' % (t, len(args), words(args)) for t, args in calls]
    return '{%s,{%s},%s,%d,{%s}}' % (','.join(inputs), words(outputs), words(globals_out), len(log), ','.join(log))


def verify_native(tmp, text):
    rows = [native_row(c) for c in guest.cases() if 0 <= c.group < 8]
    table = 'static const Row rows[]={\n' + ',\n'.join(rows) + '\n};\n'
    body = native.function(text, FUNCTION)
    helper = native.function((GAME / 'src/game_75E60.c').read_text(), 'func_15048A70')
    angle = helper.replace('func_15048A70', 'actual_angle_helper') + """
f32 func_15048A70(f32 x, f32 y) {
    u32 args[] = {word(x), word(y)};
    observe(0x15048A70u, args, 2);
    return actual_angle_helper(x, y);
}
"""
    end = text.index('} AngleSpringSound151172D8;') + len('} AngleSpringSound151172D8;')
    record = text[text.rindex('typedef struct {', 0, end):end]
    header = native.HEADER.replace('typedef struct {s16 soundId;u8 retained02[10];} AngleSpringSound151172D8;', record)
    header = header.replace('.soundId', '.soundIds[0]')
    harness = native.HARNESS.replace('.soundId', '.soundIds[0]')

    def run(candidate, opt, valid):
        path = tmp / 'bounce.c'
        exe = tmp / 'bounce'
        path.write_text('\n'.join([header, angle, candidate, table, harness, native.START]))
        cmd = native.native_command(opt) + ['-mstackrealign', '-fstrict-aliasing', '-fno-inline',
                                            '-fno-builtin', '-o', str(exe), str(path)]
        subprocess.run(cmd, check=True)
        status = subprocess.run([str(exe)]).returncode
        assert status in ((0,) if valid else (1, 2, 3)), (opt, status)

    for opt in ('-O0', '-O2', '-O3'):
        run(body, opt, True)
    edits = [
        ('<< 22) >> 22', '<< 21) >> 21'), ('>> 10;', '>> 11;'),
        ('sound, 24000', 'sound, 23999'), ('after <= 0.0f', 'after >= 0.0f'),
        ('-damping * velocity', 'damping * velocity'),
        ('fabsf(after) < 2.0f', 'fabsf(after) < 1.0f'),
        ('fabsf(velocity) < 1.0f', 'fabsf(velocity) < 2.0f'),
        ('angle >= 360.0f', 'angle > 360.0f'),
        ('0x80) * (f32)D_800BE9E4', '0x80) + (f32)D_800BE9E4'),
        ('velocity += acceleration', 'velocity += *(f32 *)(actor + 0x80) * (f32)D_800BE9E4'),
    ]
    for old, new in edits:
        assert old in body
        run(body.replace(old, new), '-O2', False)
    print('native cases per profile', len(rows), 'controls', len(edits))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
