"""Verify the rotating effect constructor, its caller and the copied payload."""
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_effect_actor_constructor_integration as caller
from tools.tests import game_effect_actor_constructor_oracle as guest
from tools.tests.game_effect_actor_constructor_native import HARNESS
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_17CAF0.c'
OBJ = 'build/' + UNIT + '.o'
NAME = 'func_15154884'


def verify_guest(tmp):
    check_compiler({OBJ: [(NAME, guest.SIZE, 17)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    code = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    offset = elf_slot_offset(elf, guest.ENTRY, guest.SIZE)
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(guest.ROM)
        retail = rom.read(guest.SIZE)
    assert struct.pack('>129I', *code) == retail == elf[offset:offset+guest.SIZE]
    assert caller.qualify(GAME.parent, tmp)['original_callers'] == 1
    seen = set()
    cases = [guest.Case(seed, (seed & 1)*8, 1, allocated, mutate)
             for seed in range(256) for allocated in (0, 1) for mutate in (0, 1)]
    cases.extend(guest.Case(seed, phase, 0, 0, 0) for seed in (0, 1) for phase in (0, 8))
    for case in cases:
        initial = guest.fixture(case, symbols)
        m = guest.Machine(code, dict(initial), case, guest.ENTRY, symbols).run()
        expected, calls, snapshots, value = guest.reference(initial, case, symbols)
        assert guest.public(m.memory, case) == guest.public(expected, case)
        assert guest.norm_calls(m) == calls and m.r[2] == value
        if case.positive:
            assert m.snapshots == snapshots
        seen.update(m.visits)
    missing = set(range(guest.ENTRY, guest.ENTRY+guest.SIZE, 4)) - seen
    assert missing == {guest.ENTRY + 0x38}
    print(len(cases), 'guest cases, sole caller and 128 executable words verified')


def verify_native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('typedef struct { f32 x, y, z; } EffectVector15154884;')
    end = text.index('\n}', text.index('void *' + NAME + '(')) + 2
    body = text[start:end]
    path, exe = tmp / 'probe.c', tmp / 'probe'
    for old, new, status in [('', '', 0), ('360.0f', '359.0f', 20),
                             ('0x170', '0x174', 40), ('payload.phase = 0.0f', 'payload.phase = 1.0f', 40)]:
        assert old in body
        path.write_text('#include <ultra64.h>\n' + body.replace(old, new) + HARNESS + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-fno-builtin', '-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            result = subprocess.run([exe], timeout=5)
            assert result.returncode == status, (old, opt, result.returncode)
    print('SDK32 passed at O0/O2/O3 with three negative controls per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify_guest(Path(directory))
        verify_native(Path(directory))
