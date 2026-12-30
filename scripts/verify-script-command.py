"""Check raw IDO dispatch, the linked script callback and native command behavior."""
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_script_command_dispatch_match as guest
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_random_curve_record import START

UNIT = 'src/game/generated_CB3D0.c'
TARGET = 'build/' + UNIT + '.o'
NAME = 'func_1509DFC4'


def replay(source, obj, linked, tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = linked.read_bytes()

    def check(address, offset, size):
        start = elf_slot_offset(elf, address, size)
        data = elf[start:start+size]
        assert data == rom[offset:offset+size]
        return data

    assert check(0x8008850C, 0x22CFCC, 4) == struct.pack('>I', guest.ENTRY)
    table = check(guest.TABLE, 0x243DC4, 108)
    checker = runpy.run_path(str(Path(__file__).with_name('verify-script-query-table.py')))
    assert struct.unpack('>27I', table) == tuple(guest.ENTRY+i for i in checker['COMMAND_OFFSETS'])
    words = bound_blob(*payload(obj, NAME))
    assert struct.pack('>262I', *words) == check(guest.ENTRY, 0xCB474, 1048)
    cases = list(guest.fixtures())
    seen = set()
    for case in cases:
        seen.update(guest.simulate(words, table, *case).visits)
    assert seen == set(range(guest.ENTRY, guest.ENTRY+1048, 4))

    text = source.read_text()
    prefix = text[:text.index('void func_1509DF20(')] + text[text.index('extern struct108 *D_800DBFF0;'):text.index('\n}', text.index('s32 ' + NAME + '('))+2]
    harness = Path(__file__).with_name('script_command_fixture.c.in').read_text()
    rows = ',\n'.join(f'    {{{cmd},{value},{int(missing)}}}' for cmd, value, missing in cases)
    harness = harness.replace('VECTORS', rows) + START
    path, exe = tmp / 'dispatch.c', tmp / 'dispatch'
    for opt, body, status in [
            ('-O0', prefix, 0), ('-O2', prefix, 0), ('-O3', prefix, 0),
            ('-O2', prefix.replace('1.0f / 65536.0f', '1.0f / 32768.0f', 1), 1),
            ('-O2', prefix.replace('func_15049688(&', 'func_150495B0(&'), 1)]:
        path.write_text(body + '\n' + harness)
        subprocess.run([*native_command(opt), path, '-o', exe], cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=10).returncode == status
    print(len(cases), 'cases per profile, all 262 dispatcher instructions covered')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    check_compiler({TARGET: [(NAME, 1048, 54)]}, literal_bases={TARGET: 'jtbl_8009F304'})
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        replay(GAME / UNIT, GAME / TARGET, GAME / 'build/conker.us.elf', Path(folder))
