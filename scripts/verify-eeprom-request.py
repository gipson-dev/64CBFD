"""Verify the EEPROM request dispatcher, both switch tables and fallback handlers."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_eeprom_request_1501c57c_match import normalized_pools

NAME = 'func_1501C57C'
OBJ = 'build/src/game/generated_48FD0.c.o'
BASE = 'jtbl_80096964'


def check_tables(raw):
    cleared, targets = normalized_pools(raw)['.rodata']
    assert cleared == bytes(64) and len(targets) == 14
    for i, (offset, name, delta) in enumerate(targets):
        assert offset == i * 4 and name == NAME and 0 <= delta < 424 and delta % 4 == 0
    table = struct.pack('>14I', *(0x1501C57C + delta for _, _, delta in targets))
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(0x23B424)
        assert rom.read(56) == table


def native(tmp, source):
    from tools.tests.game_eeprom_request_1501c57c_native import HEADER, HARNESS
    (tmp / 'native-dispatch.h').write_text(HEADER)
    fixture = tmp / 'fixture.c'
    fixture.write_text('#include "native-dispatch.h"\n' + HARNESS)
    path, exe = tmp / 'request.c', tmp / 'request'
    start = source.index('void func_1501C57C(void) {')
    body = source[start:source.index('\n}', start)+2]
    for opt, variant, expected in [
            ('-O0', body, 0), ('-O2', body, 0), ('-O3', body, 0),
            ('-O2', body.replace('func_15007168();', 'func_150064E0();'), 42),
            ('-O2', body.replace('D_800BE3F0 - 8', 'D_800BE3F0 - 7'), 42)]:
        path.write_text('#include "native-dispatch.h"\n__attribute__((noipa))\n' + variant)
        subprocess.run(['cc', '-m32', opt, '-std=gnu99', '-ffreestanding', '-fno-builtin',
                        '-nostdlib', '-static', '-fno-pie', '-no-pie', '-fno-stack-protector',
                        '-fstrict-aliasing', '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error',
                        '-flto', '-Werror=lto-type-mismatch', path, fixture, '-o', exe], check=True)
        run = subprocess.run([exe], capture_output=True, timeout=60)
        assert run.returncode == expected and len(run.stdout) == 16
        if not expected:
            assert struct.unpack('<4I', run.stdout) == (557056, 0, 0, 0)
    print('Native EEPROM dispatch passed at O0, O2 and O3 with two negative controls')


def replay(fitted, source, linked, tmp):
    from tools.tests import game_eeprom_request_1501c57c_guest as guest
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = linked.read_bytes()
    for entry, offset, length in [(guest.ENTRY, 0x49A2C, 436), (guest.TABLE, 0x23B424, 56),
                                  (0x1501BC10, 0x490C0, 20)]:
        pos = elf_slot_offset(elf, entry, length)
        assert elf[pos:pos+length] == rom[offset:offset+length]
    assert struct.unpack_from('>I', rom, 0x490C0)[0] == 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF)
    words = guest.bound_blob(*payload(fitted, NAME))
    assert words == list(struct.unpack_from('>106I', rom, 0x49A2C))
    native(tmp, source.read_text())
    cases = guest.corpus()
    for case in cases:
        memory = guest.fixture(case)
        expected = guest.reference(memory, case)
        model = guest.Oracle(words, case, memory)
        model.run()
        assert (guest.public(model.memory), model.calls) == expected, case
        assert all(model.r[i] == model.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        assert model.f[20:] == model.before_f[20:]
    print('Guest cases', len(cases))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    if len(sys.argv) == 2:
        check_tables(Path(sys.argv[1]))
    else:
        check_compiler({OBJ: [(NAME, 424, 42)]}, literal_bases={OBJ: BASE})
        with tempfile.TemporaryDirectory(dir='/tmp') as folder:
            replay(GAME / OBJ, GAME / 'src/game/generated_48FD0.c',
                   GAME / 'build/conker.us.elf', Path(folder))
