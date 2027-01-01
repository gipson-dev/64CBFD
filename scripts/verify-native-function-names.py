"""Check address aliases against the retail layout and the native SDK32 symbols."""
import csv
from pathlib import Path
import re
import subprocess
import tempfile

from verify_ido_slots import GAME
from tools.tests.test_game_projected_packet_draw import native_command


def aliases(text):
    rows = re.findall(r'^#define\s+(func_[0-9A-F]{8})\s+(\w+)$', text, re.M)
    names = {}
    for address, name in rows:
        if name in names:
            raise ValueError(f'{name} maps both {names[name]} and {address}')
        names[name] = address
    if not rows or len(dict(rows)) != len(rows):
        raise ValueError('Missing or duplicate address definitions')
    return dict(rows)


def verify(tmp):
    header = GAME/'include/cbfd_function_names.h'
    names = aliases(header.read_text())
    with (GAME/'retail_layout.us.txt').open() as stream:
        layout = {row['function'] for row in csv.DictReader(stream)}
    assert names.keys() <= layout and not layout.intersection(names.values())

    # A separate translation unit also catches macro chains and C keywords.
    probe = tmp/'aliases.c'
    probe.write_text(''.join(f'void {addr}(void) {{}}\n' for addr in names))
    flags = [*native_command('-O2'), '-include', str(header)]

    def compile_symbols(source, extra=()):
        obj = tmp/(source.stem+'.o')
        subprocess.run([*flags, *extra, '-c', source, '-o', obj], cwd=GAME.parent, check=True)
        result = subprocess.check_output(['nm', '-g', '--defined-only', obj], text=True)
        return {line.split()[-1] for line in result.splitlines() if ' T ' in line}

    assert compile_symbols(probe) == set(names.values())
    owners = {'generated_20AE20': ('151E1744',),
              'generated_1A89B0': ('1517D7B0',),
              'generated_126F60': ('150FA520',),
              'generated_1B8F40': ('1518BD60',),
              'generated_1A0E60': ('151739B0',),
              'generated_1A7260': ('15179DB0', '1517A1EC', '1517A3A0', '1517AB7C'),
              'generated_1C2C60': ('15199C34', '1519A9A4', '1519B4B8'),
              'generated_1CA420': ('1519D240', '1519D454'),
              'generated_197120': ('1516A3F4',), 'ground_contact_effect': ('15192358',)}
    for unit, keys in owners.items():
        # Unrelated legacy callbacks in 1CA420 lack declarations or explicit returns.
        extra = ('-Wno-error=implicit-function-declaration', '-Wno-error=return-type') if unit == 'generated_1CA420' else ()
        if unit == 'generated_1C2C60':
            # Check symbols for this mixed owner. Its legacy routines still
            # have implicit calls, unused padding and missing returns.
            # Trail misses preserve unwritten vectors (notes 3503 and 3504).
            extra = ('-Wno-error=implicit-function-declaration', '-Wno-error=return-type',
                     '-Wno-error=maybe-uninitialized',
                     '-Wno-error=unused-variable', '-fno-strict-aliasing')
        if unit == 'generated_1B8F40':
            # The adjacent owner lookup retains an unreachable case -1
            # for its nine-entry retail table. Supply the SDK memcpy prototype.
            extra = ('-include', 'string.h', '-Wno-error=switch-outside-range')
        if unit == 'generated_20AE20':
            # Other menus retain stack padding, legacy calls and retail comparisons.
            # The team setup fixture compiles the isolated routine with strict flags.
            extra = ('-Wno-error=implicit-function-declaration', '-Wno-error=unused-variable',
                     '-Wno-error=type-limits', '-Wno-error=sign-compare')
        if unit == 'generated_126F60':
            # Neighboring legacy effects call three undeclared helpers.
            # The point emitter has its own strict SDK32 harness.
            extra = ('-Wno-error=implicit-function-declaration',)
        symbols = compile_symbols(GAME/'src/game'/(unit+'.c'), extra)
        for key in keys:
            assert names['func_'+key] in symbols and 'func_'+key not in symbols
    print(len(names), 'distinct native symbols and', sum(map(len, owners.values())), 'owner definitions verified')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
