"""Verify the unpatched and linked Init double-buffer clear against a pixel oracle."""
import csv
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
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_10003ACC'
ENTRY = 0x10003ACC


def compile_owner(tmp):
    obj = 'build/src/init_39C0.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {obj}.compact ' in line]
    assert '-Wo,-loopunroll,0' not in cmd
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 256 and len(refs) == 6 and refs == bindings
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    delta = {i for i in range(0, 256, 4) if raw[i:i+4] != fitted[i:i+4]}
    assert len(rows) == len(delta) == 7 and delta == {int(r['offset'], 0) for r in rows}
    assert delta == {0x18, 0x2C, 0x30, 0x34, 0x38, 0x6C, 0x74}
    return [struct.pack('>64I', *bound_blob(code, refs)) for code in (raw, fitted)]


def cases():
    for w, h in [(i, 1) for i in range(-1, 10)] + [(292, 216), (1 << 30, 2)]:
        for rgb in [(0, 0, 0), (255, 255, 255), (-1, 128, 7), (256, 17, 63)]:
            count = max(0, struct.unpack('>i', struct.pack('>I', w*h*2 & 0xffffffff))[0] >> 1)
            r, g, b = [(x & 255) // 8 for x in rgb]
            yield w, h, rgb, count, ((r*32 + g)*32 + b)*2 + 1


def guest(code, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    for w, h, rgb, count, pixel in cases():
        for mode in ('normal', 'null', 'shared', 'snapshot'):
            first = 0 if mode == 'null' else 0x80100002
            second = dict(shared=first, snapshot=0x8002AAEC).get(mode, 0x80140002)
            for addr in (0x100000, 0x140000):
                cpu.mem_write(addr, b'Z' * (4 + count*2))
            cpu.mem_write(0x2aae8, struct.pack('>II', first, second) + b'Z' * (2 + count*2))
            cpu.mem_write(0xbe620, struct.pack('>ii', w, h))
            for i, x in enumerate(rgb):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + i, x)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x10001000)
            cpu.emu_start(ENTRY, 0x10001000, count=100 + 12*count)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x10001000
            fill = struct.pack('>H', pixel) * count
            for addr in (0x100000, 0x140000):
                written = first and addr + 0x80000002 in (first, second)
                expected = fill if written else b'Z' * (2*count)
                assert cpu.mem_read(addr, len(expected)+4) == b'ZZ' + expected + b'ZZ'
            if mode == 'snapshot' and count >= 2:
                # Even a remainder store over the pointer must not redirect the bulk loop.
                assert cpu.mem_read(0x2aaec, 2*count+2) == fill + b'ZZ'


    # The first two pixels straddle the pointer slots. The second store
    # redirects the next fill from 0x80100002 to 0x80110002.
    cpu.mem_write(0x2aae8, struct.pack('>II', 0x8002AAEA, 0x80100002))
    cpu.mem_write(0xbe620, struct.pack('>ii', 2, 1))
    for addr in (0x100000, 0x110000):
        cpu.mem_write(addr, b'Z' * 8)
    for i, x in enumerate((128, 0, 64)):
        cpu.reg_write(reg.UC_MIPS_REG_A0 + i, x)
    cpu.reg_write(reg.UC_MIPS_REG_RA, 0x10001000)
    cpu.emu_start(ENTRY, 0x10001000, count=124)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x10001000
    assert cpu.mem_read(0x2aaec, 4) == struct.pack('>I', 0x80110002)
    assert cpu.mem_read(0x100000, 8) == b'Z' * 8
    assert cpu.mem_read(0x110000, 8) == b'ZZ' + struct.pack('>HH', 0x8011, 0x8011) + b'ZZ'

    # Replay the video setup call, including its blue-channel delay slot.
    cpu.mem_write(0x10003a4c, init[0x2a4c:0x2a5c])
    cpu.mem_write(0x2aae8, struct.pack('>II', 0x80100002, 0x80140002))
    cpu.mem_write(0xbe620, struct.pack('>ii', 292, 216))
    for i in range(3):
        cpu.reg_write(reg.UC_MIPS_REG_A0 + i, 255)
    cpu.emu_start(0x10003a4c, 0x10003a5c, count=800000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x10003a5c
    for address in (0x100002, 0x140002):
        assert cpu.mem_read(address, 292*216*2) == b'\0\1' * (292*216)


def native(tmp):
    source_text = (GAME / 'src/init_39C0.c').read_text()
    body, = re.findall(r'^void func_10003ACC\([^;]*?\) \{.*?^\}', source_text, re.M | re.S)
    program = """#include <ultra64.h>
#include "cbfd_function_names.h"
s32 D_8002AAE8[2], D_800BE620, D_800BE624;
static s16 a[63074], b[63074];
""" + body + """
static int check(int w, int h, int r, int g, int blue, int n, int pixel) {
    int i;
    D_800BE620 = w;
    D_800BE624 = h;
    for (i = 0; i < n + 2; i++) a[i] = b[i] = 0;
    D_8002AAE8[0] = 0;
    D_8002AAE8[1] = (s32)&b[1];
    clearBothFramebuffers(r, g, blue);
    if (b[1]) return 1;
    D_8002AAE8[0] = (s32)&a[1];
    clearBothFramebuffers(r, g, blue);
    for (i = 1; i <= n; i++)
        if ((u16)a[i] != pixel || (u16)b[i] != pixel) return 1;
    return !!(a[0] || b[0] || a[n+1] || b[n+1]);
}
static int run(void) {
"""
    for w, h, rgb, count, pixel in cases():
        args = ', '.join(map(str, (w, h, *rgb, count, pixel)))
        program += f'    if (check({args})) return 1;\n'
    program += '    return 0;\n}\n' + START
    source, exe = tmp / 'native.c', tmp / 'native'
    for opt in ('-O0', '-O2', '-O3'):
        for variant, status in [(body, 0), (body.replace('| 1;', '| 0;'), 1),
                                (body.replace('D_8002AAE8[1]', 'D_8002AAE8[0]'), 1)]:
            source.write_text(program.replace(body, variant))
            subprocess.run(native_command(opt) + [source, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        raw, fitted = compile_owner(Path(directory))
        native(Path(directory))
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    init = sections['.init'][1]
    assert init == (GAME / 'conker.us.bin').read_bytes()[0x1000:0x1000 + len(init)]
    assert init[0x2acc:0x2bd0] == fitted + bytes(4)
    for code in (raw, fitted):
        guest(code, init)
    print('64 words, 7 guards, 210 cases per guest image, 52 native pairs per profile')
