"""Compare direct IDO angle spring step with the installed and retail code."""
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
from tools.tests import game_angle_spring_step_151172d8_guest as guest
from tools.tests import game_angle_spring_step_151172d8_native as native

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_151172D8'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == FUNCTION for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    assert len(code) == 456 and len(refs) == 8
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
    retail = struct.unpack('>114I', original(guest.ENTRY, 114))
    linked = tuple(guest.r.bound_blob(*payload(GAME / obj, FUNCTION), symbols))
    assert direct == retail == linked and direct[0] == 0x27BDFFC8
    helpers = {}
    for address, count in [(guest.ANGLE, 24), (guest.SOUND, 120)]:
        data = original(address, count)
        helpers.update(zip(range(address, address+len(data), 4), struct.unpack(f'>{count}I', data)))
    for address in (0x151174A0, 0x151174C8, 0x151174F0):
        (tmp / f'original-func_{address:X}.bin').write_bytes(original(address, 10))

    with patch.object(guest.r, 'O', tmp):
        verify_guest((retail, linked, direct), helpers)
    verify_native(tmp, source.read_text())


def verify_guest(images, helpers):
    visits = set()
    cases = list(guest.cases())
    for case in cases:
        visits.update(guest.compare(case, images, helpers).visits)
    reachable = {guest.ENTRY + 4*i for path in guest.proof.paths(images[0]) for i in path}
    assert set(range(guest.ENTRY, guest.ENTRY+456, 4)) - visits == {0x1511744C, 0x1511746C}
    assert reachable <= visits
    count = 0
    for axis, handle, mutation, velocity, phase in itertools.product(
            (0, 4, 8), (0, 65535), range(4), (0, guest.bits(-2.)), (0, 8)):
        case = guest.Case(axis=axis, handle=handle, mutation=mutation, velocity=velocity, phase=phase)
        guest.compare(case, images, helpers)
        count += 1
    controls = [
        (3, 0xC4840080, guest.Case(velocity=guest.bits(2.))),
        (8, 0x000275C0, guest.Case(target=511, group=0)),
        (52, 0x25080000, guest.Case(velocity=guest.bits(2.))),
        (74, 0x46081081, guest.Case(angle=guest.bits(1.), target=17)),
        (104, 0x460C003C, guest.Case(angle=guest.bits(360.), velocity=guest.bits(1.),
                                    timestep=0, acceleration=0)),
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
    assert len(calls) <= 4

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
        path = tmp / 'spring.c'
        exe = tmp / 'spring'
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
        ('sound, 24000', 'sound, 23999'), ('difference > 0.0f', 'difference < 0.0f'),
        ('velocity *= damping', 'velocity *= damping + 1.0f'),
        ('angle >= 360.0f', 'angle > 360.0f'),
        ('fabsf(difference) < acceleration', 'fabsf(difference) <= acceleration'),
        ('(f32)D_800BE9E4', '1.0f'), ('magnitude * acceleration', 'magnitude * *(f32 *)(actor + 0x80)'),
        ('D_80089260[selector].soundIds[0]', '*(s16 *)((u8 *)D_80089260 + selector * 10)'),
    ]
    for old, new in edits:
        assert old in body
        run(body.replace(old, new), '-O2', False)
    print('native cases per profile', len(rows), 'controls', len(edits))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
