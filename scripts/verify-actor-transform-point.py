"""Verify both local point callbacks and the float and fixed matrix paths."""
import csv
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_151D10E4'
ENTRY, BASE = 0x151D10E4, 0x15000000
ROWS = [(100, 8, -20), (-100, 8, -20)]


def compile_owner(tmp, game):
    obj = 'build/src/game/generated_1FA770.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {obj}.compact ' in line]
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 84 and refs == bindings and len(refs) == 3
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [int(row['offset'], 0) for row in rows] == [32, 52, 60]
    words = list(struct.unpack('>21I', raw))
    assert [words[i] for i in (8, 13, 15)] == [0x00403025, 0x000e7080, 0x01cf2021]
    words[8], words[13], words[15] = words[13], words[15], words[8]
    assert struct.pack('>21I', *words) == fitted
    symbols = {'D_800AAF9C': 0x800AAF9C, 'func_15143134': 0x15143134}
    linked = [struct.pack('>21I', *bound_blob(code, refs, symbols)) for code in (raw, fitted)]
    assert linked[1] == game[ENTRY-BASE:ENTRY-BASE+84]
    calls = [BASE+4*i for i, (word,) in enumerate(struct.iter_unpack('>I', game))
             if word == 0x0c000000 | ((ENTRY >> 2) & 0x3ffffff)]
    assert calls == [ENTRY-56, ENTRY-24]
    return linked


def guest(game, data, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, game)
    cpu.mem_write(0x82b20, data)
    cpu.mem_write(ENTRY, code)
    assert cpu.mem_read(0xaaf9c, 24) == struct.pack('>6f', *ROWS[0], *ROWS[1])
    actor, output, matrix, stack = 0x100000, 0x110004, 0x120000, 0x180000
    cases = 0
    for mode, point in enumerate(ROWS):
        for start in (ENTRY, ENTRY-64+32*mode):
            for fixed in (0, 1):
                cpu.mem_write(0xc3e90, bytes([fixed]))
                for seed in range(32):
                    values = [(((i+3)*(seed+5) % 67)-33) / 4 for i in range(16)]
                    halves = [int(value * 65536) for value in values]
                    packed = struct.pack('>16h16H', *(v >> 16 for v in halves), *(v & 65535 for v in halves))
                    cpu.mem_write(matrix, packed if fixed else struct.pack('>16f', *values))
                    expected = [sum(values[4*i+j]*x for i, x in enumerate((*point, 1))) for j in range(3)]
                    for ptr in (0, matrix):
                        cpu.mem_write(actor+0x1d4, struct.pack('>I', ptr))
                        cpu.mem_write(output-4, b'Z'*20)
                        cpu.reg_write(reg.UC_MIPS_REG_RA, BASE)
                        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
                        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
                        cpu.reg_write(reg.UC_MIPS_REG_A1, output)
                        cpu.reg_write(reg.UC_MIPS_REG_A2, 0xabc00000 | mode if start == ENTRY else 0xff)
                        cpu.emu_start(start, BASE, count=3000)
                        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == BASE
                        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
                        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == int(bool(ptr))
                        assert cpu.mem_read(output-4, 4) == cpu.mem_read(output+12, 4) == b'ZZZZ'
                        got = struct.unpack('>3f', cpu.mem_read(output, 12))
                        if ptr:
                            assert list(got) == expected, (fixed, mode, seed, got, expected)
                        else:
                            assert cpu.mem_read(output, 12) == b'Z'*12
                        cases += 1
    return cases


def native(tmp):
    text = (GAME / 'src/game/generated_1FA770.c').read_text()
    body = text[text.index('s32 func_151D10A4('):text.index('\n}', text.index('s32 '+NAME+'(u8 *owner'))+2]
    program = """#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
typedef struct { f32 x, y, z; } PositionVector151D0F60;
s32 func_151D10E4(u8 *, void *, u8);
static f32 D_800AAF9C[][3] = {{100, 8, -20}, {-100, 8, -20}};
static struct127 actor;
static struct255 matrix;
static PositionVector151D0F60 point;
static int calls, failed, row;
void func_15143134(f32 *input, f32 *output, u8 *target) {
    if (input != D_800AAF9C[row] || output != &point.x || target != (u8 *)&matrix) failed = 1;
    calls++;
}
""" + body + """
static int run(void) {
    int live, direct, result;
    if (__builtin_offsetof(struct127, unk1D4) != 0x1D4) return 2;
    for (row = 0; row < 2; row++) {
        for (live = 0; live < 2; live++) {
            actor.unk1D4 = live ? &matrix : NULL;
            for (direct = 0; direct < 2; direct++) {
                calls = 0;
                if (direct) result = queryActorTransformPoint((u8 *)&actor, &point, row);
                else if (row) result = func_151D10C4((u8 *)&actor, &point);
                else result = func_151D10A4((u8 *)&actor, &point);
                if (failed || result != live || calls != live) return 1;
            }
        }
    }
    return 0;
}
""" + START
    source, exe = tmp / 'native.c', tmp / 'native'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new, status in [('', '', 0), ('[mode]', '[mode ^ 1]', 1),
                                 ('return 0;', 'return 1;', 1), ('return 1;', 'return 0;', 1)]:
            source.write_text(program.replace(body, body.replace(old, new)))
            subprocess.run(native_command(opt) + [source, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    game, data = sections['.game'][1], sections['.game_data'][1]
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert game == rom[0x2d4b0:0x2275e0] and data == rom[0x2275e0:0x2275e0+len(data)]
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        native(Path(directory))
        for code in compile_owner(Path(directory), game):
            print(guest(game, data, code), 'guest cases')
