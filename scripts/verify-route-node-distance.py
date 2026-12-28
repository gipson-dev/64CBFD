"""Check the route distance slot, both sentinel paths and the route-search addition."""
import csv
import itertools
import math
from pathlib import Path
import re
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_15086BD0'
ENTRY = 0x15086BD0
POINTS = [(0, 0, 0), (3, 4, 0), (0, 0, -12), (-32768, 32767, -32768),
          (32767, -32768, 32767), (-1, -1, -1), (128, 257, -4097)]
INDICES = [0, 1, 2, 3, 4, 5, 254]


def compile_owner(tmp):
    obj = 'build/src/game/generated_B3020.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {obj}.compact ' in line]
    assert not any('--function-object ' + NAME + '=' in line for line in plan)
    prep, = [line for line in plan if line.endswith(' > ' + cmd[-1])]
    with (tmp / 'owner.c').open('wb') as out:
        subprocess.run(shlex.split(prep.split(' > ')[0]), cwd=GAME, stdout=out, check=True)
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', tmp / 'owner.c'], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == 152 and len(refs) == 2 and refs == bindings
    assert fitted == raw + bytes.fromhex('03e00008')
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        row, = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert int(row['offset'], 0) == 148 and int(row['insert_after'], 0) == 0x03E00008


def bits(x):
    return struct.unpack('>I', struct.pack('>f', x))[0]


def single(x):
    return struct.unpack('>f', struct.pack('>f', x))[0]


def cases():
    table = dict(zip(INDICES, POINTS))
    for a, b in itertools.product(INDICES + [255], repeat=2):
        if 255 in (a, b):
            yield a, b, 0.0
        else:
            x, y, z = [single((i - j)**2) for i, j in zip(table[a], table[b])]
            yield a, b, single(math.sqrt(single(single(x + y) + z)))


def exercise(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    table, stack, path = 0x120000, 0x180000, 0x140000
    for i, point in zip(INDICES, POINTS):
        cpu.mem_write(table + i * 16, struct.pack('>hhh', *point))
    op = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert [m.start() for m in re.finditer(re.escape(op), text) if m.start() % 4 == 0] == [0x86B54]
    for a, b, expected in cases():
        cpu.mem_write(0xD2350, struct.pack('>I', 0x400000 if 255 in (a, b) else table))
        cpu.mem_write(path, bytes([b]))
        for caller in (False, True):
            for key, value in [(reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, 0x15001000),
                               (reg.UC_MIPS_REG_A0, a), (reg.UC_MIPS_REG_A1, 99 if caller else b),
                               (reg.UC_MIPS_REG_FP, path), (reg.UC_MIPS_REG_S0, 0),
                               (reg.UC_MIPS_REG_S4, 1), (reg.UC_MIPS_REG_F2, bits(7.25))]:
                cpu.reg_write(key, value)
            stop = 0x15086B80 if caller else 0x15001000
            cpu.emu_start(0x15086B4C if caller else ENTRY, stop, count=100)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert cpu.reg_read(reg.UC_MIPS_REG_F0) & 0xFFFFFFFF == bits(expected)
            if caller:
                assert cpu.reg_read(reg.UC_MIPS_REG_F2) & 0xFFFFFFFF == bits(expected + 7.25)


def native(tmp):
    src = (GAME / 'src/game/generated_B3020.c').read_text()
    body = re.search(r'^f32 func_15086BD0\([^;]+?\) \{.*?^}', src, re.M | re.S)[0]
    program = """#include <ultra64.h>
#include "cbfd_function_names.h"
#define sqrtf __builtin_sqrtf
static s16 nodes[255][8];
u8 *D_800D2350;
""" + body + """
static int run(void) {
    union { f32 f; u32 u; } result;
"""
    for i, point in zip(INDICES, POINTS):
        for j, n in enumerate(point):
            program += f'    nodes[{i}][{j}] = {n};\n'
    for a, b, expected in cases():
        program += '    D_800D2350 = ' + ('0' if 255 in (a, b) else '(u8 *)&nodes') + ';\n'
        program += f'    result.f = measureRouteNodeDistance({a}, {b});\n'
        program += f'    if (result.u != {bits(expected)}u) return 1;\n'
    program += '    return 0;\n}\n' + START
    source, exe = tmp / 'native.c', tmp / 'native'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new, status in [('', '', 0), ('secondIndex * 16', 'secondIndex * 8', 1),
                                 ('(z * z)', '(y * z)', 1), ('return 0.0f;', 'return 1.0f;', 1)]:
            source.write_text(program.replace(old, new))
            subprocess.run(native_command(opt) + ['-fno-math-errno', source, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        compile_owner(Path(directory))
        native(Path(directory))
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    text = (GAME / 'conker.us.bin').read_bytes()[0x2D4B0:0x2275E0]
    assert sections['.game'][1] == text
    assert text[0x86C60:0x86C70] == bytes.fromhex('03e0000800000000') * 2
    exercise(text)
    print('38 direct words, one duplicate return, 64 direct calls, 64 caller windows, 3 native profiles')
