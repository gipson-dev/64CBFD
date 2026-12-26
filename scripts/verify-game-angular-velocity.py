"""Check the three-axis update against the Note 1957 floating-point model."""
import itertools
import struct
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_angular_velocity_approach_oracle as model

OBJ = 'build/src/game/generated_142560.c.o'
NAME = 'func_15116D7C'


def guest(out):
    check_compiler({OBJ: [(NAME, 296, 2)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols['D_800BE9E4'] == model.symbols()['D_800BE9E4']
    for va, size in ((model.ENTRY, 296), (0x15113EE0, 28), (0x15113FB8, 36), (0x1509EBBC, 88)):
        at = elf_slot_offset(elf, va, size)
        pos = va - 0x14FD2B50
        assert elf[at:at+size] == rom[pos:pos+size], hex(va)

    model.r, model.o = GAME.parent, out
    model.source = SimpleNamespace(FUNCTION=NAME)
    slot = payload(GAME / OBJ, NAME)
    seen = set()
    count = 0
    for i, entry in enumerate((model.ENTRY, 0x17038000, 0x1F00FFFC)):
        bindings = model.symbols(i)
        words = list(bound_blob(*slot, bindings))
        linked = model.link(GAME / OBJ, f'angle-{i}', entry, bindings)
        assert words == linked
        programs = bindings, entry, [linked]
        if i == 0:
            retail = list(struct.unpack_from('>74I', rom, entry - 0x14FD2B50))
            assert retail == words
            installed = bindings, entry, [retail, linked]
        for args in itertools.product(range(512 if i == 0 else 128), range(3), (0, 8)):
            result = model.compare(model.Case(*args), programs)
            seen.update(result.visits)
            count += 1
    assert set(range(model.ENTRY, model.ENTRY + 296, 4)) - seen == {
        model.ENTRY + 0xA0, model.ENTRY + 0x100}
    model.census()
    model.installer()
    print('Guest', count, 'access prefixes', model.faults(installed)['prefixes'],
          'caller cases', model.callers(installed)['cases'], flush=True)


def native(out):
    src = (GAME / 'src/game/generated_142560.c').read_text()
    start = src.index('void func_15116D7C(u8 *state) {')
    body = src[start:src.index('\n}', start) + 2]
    edits = [
        ('(s32 *)(state + 0x3C)', '(u32 *)(state + 0x3C)'),
        ('    for (axis', '    maxStep *= ticks;\n    for (axis'),
        ('1.0f / 256.0f', '1.0f / 128.0f'),
        ('if (velocity[axis] < desired[axis])', 'if (0)'),
        ('if (velocity[axis] > desired[axis]) {\n                    velocity', 'if (0) {\n                    velocity'),
        ('axis < 3', 'axis < 2'),
        ('>= 360.0f', '> 360.0f'),
        ('angle[axis] += velocity', 'angle[axis] -= velocity'),
    ]
    variants = [body] + [body.replace(a, b) for a, b in edits]
    assert len(set(variants)) == 9
    code = '#include <ultra64.h>\ns32 D_800BE9E4;\n'
    for i, variant in enumerate(variants):
        code += variant.replace(NAME, f'candidate{i}') + '\n'
    code += 'static void (*const tests[])(u8 *) = {' + ','.join(f'candidate{i}' for i in range(9)) + '};\n'

    # Initialize every word, including four guard words on either side of state.
    def image(memory):
        return '{' + ','.join(f'0x{model.read(memory, model.STATE + j):08X}u'
                              for j in range(-16, 176, 4)) + '}'

    rows = []
    bindings = model.symbols()
    for index in range(2048):
        case = model.Case(index)
        initial = model.fixture(case, bindings)
        expected = model.reference(initial, case, bindings)
        ticks = model.read(initial, bindings['D_800BE9E4'])
        rows.append(f'{{0x{ticks:X}u,{image(initial)},{image(expected)}}}')
    code += 'static const struct {u32 ticks, input[48], expected[48];} rows[] = {\n'
    code += ',\n'.join(rows) + '\n};\n'
    code += """
static int run(void) {
    u32 buffer[48];
    for (int t = 0; t < 9; t++) {
        int failed = 0;
        for (int i = 0; i < 2048 && !failed; i++) {
            for (int j = 0; j < 48; j++) buffer[j] = rows[i].input[j];
            D_800BE9E4 = (s32)rows[i].ticks;
            tests[t]((u8 *)&buffer[4]);
            for (int j = 0; j < 48; j++)
                if (buffer[j] != rows[i].expected[j]) failed = 1;
        }
        if (failed != (t != 0)) return t + 1;
    }
    return 0;
}
""" + model.START
    path, exe = out / 'angle.c', out / 'angle'
    path.write_text(code)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*model.native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        path, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('Native cases 6144, eight controls per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        guest(Path(tmp))
        native(Path(tmp))
