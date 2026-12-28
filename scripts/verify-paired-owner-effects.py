"""Check the paired owner effect callback against the US image and packet model."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_owner_packet_pair_1514d64c_guest as guest
from tools.tests import game_owner_packet_pair_1514d64c_native as native

NAME = 'func_1514D64C'
OBJ = 'build/src/game/generated_179F30.c.o'


def check_image(tmp):
    raw, refs = compile_literal_slot(tmp, OBJ, 'paired_owner_effects', 'D_800A5DF8',
                                     (0.8, 0.6), guest.ENTRY, 800)
    assert (raw, refs) == payload(GAME / OBJ, NAME) and len(refs) == 13
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert all(symbols[n] == address for n, address in guest.S.items())
    for address, offset, expected in [
        (0x8008AAA0, 0x22F560, struct.pack('>I', guest.ENTRY)),
        (0x800A5DF8, 0x24A8B8, struct.pack('>ff', 0.8, 0.6)),
        (guest.ENTRY, 0x17AAFC, struct.pack('>200I', *bound_blob(raw, refs, symbols))),
    ]:
        pos = elf_slot_offset(elf, address, len(expected))
        assert elf[pos:pos+len(expected)] == rom[offset:offset+len(expected)] == expected
    return bound_blob(raw, refs, symbols)


def check_guest(words):
    guest.B = ROOT
    guest.helper_code.cache_clear()
    seen = set()
    cases = itertools.product((0, 1, 127, 128, 255), range(4), range(16), (0, 1, 11, 12), (0, 8))
    for count, args in enumerate(cases, 1):
        case = guest.Case(*args)
        for connected in (False, True):
            machine = guest.Oracle(words, case, 296, connected)
            machine.run()
            assert (guest.public(machine.memory), machine.calls, machine.snaps) == guest.reference(case, 296, connected)
            assert machine.r[2] == 0x76543210 and machine.r[16:24] == machine.before[16:24]
            assert machine.r[28:] == machine.before[28:] and machine.f[20:] == machine.before_f[20:]
            seen.update(machine.visits)
    assert count == 2560
    for start, size in [(guest.ENTRY, 200), (guest.ALLOC, 41), (guest.COPY, 11)]:
        assert set(range(start, start + 4 * size, 4)) <= seen
    print(count, 'cases in each helper mode, 200 callback words and 52 helper words covered')


def check_native(tmp):
    source = (GAME / 'src/game/paired_owner_effects.c').read_text()
    body = source[source.index('void func_1514D64C('):]
    header = (GAME / 'include/game/owner_packet.h').read_text()
    types = header[header.index('typedef struct'):header.index('#endif')]
    types += source[source.index('extern f32'):source.index('/* Create two owner packets')]
    (tmp / 'packet.h').write_text(native.HEADER.replace('TYPES', types))
    fixture = tmp / 'fixture.c'
    fixture.write_text('#include "packet.h"\n' + native.HARNESS)
    target = tmp / 'target.c'
    exe = tmp / 'check'
    flags = ('cc -m32 -std=gnu99 -ffreestanding -fno-builtin -nostdlib -static -fno-pie -no-pie '
             '-fno-stack-protector -msse2 -mfpmath=sse -ffp-contract=off -fexcess-precision=standard '
             '-frounding-math -ftrapping-math -fno-fast-math -fstrict-aliasing -fsanitize=undefined '
             '-fno-sanitize-recover=all -fsanitize-undefined-trap-on-error -flto -Werror=lto-type-mismatch '
             '-Wall -Wextra -Werror -Wno-misleading-indentation').split()

    def run(text, opt, expected):
        target.write_text('#include "packet.h"\n' + text)
        subprocess.run([*flags, opt, target, fixture, '-o', exe], check=True)
        result = subprocess.run([exe], capture_output=True, timeout=60)
        assert result.returncode == expected and len(result.stdout) == 16, result
        if not expected:
            assert struct.unpack('<4I', result.stdout) == (229376, 0, 0, 0)

    for opt in ('-O0', '-O2', '-O3'):
        run(body, opt, 0)
    alloc = 'func_15189FF0((u8 *)&desc, (u8 *)&source, &runtime, 2, 0, 0, 0)'
    attach = f'func_1514EC1C((s32){alloc}, (s32)owner, 10);'
    prefix = '    PacketSource1514 source;'
    controls = [
        body.replace('28.0f', '29.0f', 1),
        body.replace('0x12012', '0x12013', 1),
        body.replace('owner[0x3B]', 'who').replace(prefix, prefix + '\n    u8 who = owner[0x3B];'),
        body.replace('D_800A5DF8', 'coeff').replace(prefix, prefix + '\n    f32 coeff = D_800A5DF8;'),
        body.replace('(s32)owner, 10)', '(s32)owner, 9)'),
        body.replace(attach, f'u8 *effect = {alloc}; if (effect) func_1514EC1C((s32)effect, (s32)owner, 10);'),
        body.replace('(s32)owner, 9);', '(s32)owner, 9);\n    source.pad24[0] = 0;'),
        body.replace('owner, 5, runtime.v,', 'owner, 5, runtime.v + 1,'),
    ]
    for mutant in controls:
        assert mutant != body
        run(mutant, '-O2', 42)
    print('229376 native cases per profile, eight negative controls')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        path = Path(folder)
        code = check_image(path)
        check_native(path)
        check_guest(code)
