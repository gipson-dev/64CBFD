"""Verify the position jitter callback against fresh IDO output and US code."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_1A89B0.c'
NAME = 'func_1517B500'
ENTRY = 0x1517B500


def compile_slot(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '-O2' in cmd and '--function-object '+NAME+'=' not in plan
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp/'raw.o', NAME)
    assert len(raw) == 488 and len(refs) == 7 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    return raw, refs


RNG = 0x151EF610
BASE, OUTPUT, COUNTER, TABLE = 0x60000, 0x62000, 0x64000, 0x95CE1


def rem(n, d):
    return abs(n) % d * (-1 if n < 0 else 1)


def cases():
    for byte in range(-128, 128):
        idx = byte+128
        limit = (idx*37) % 256
        edge = (limit*512+2)//3
        for counter, first, second in zip(
                (-2147483648, -1, edge-1, edge, edge+1, 2147483647),
                (-9, 0, 15, 7, -6, -2147483648), (3, -7, 0, 21, -17, 2147483647)):
            product = (3*counter+2**31) % 2**32-2**31
            value = int(product/2)
            if value >= limit*256:
                value -= limit*256
            distance = 41-byte
            delta = rem(first, 8)-4
            if distance:
                delta += rem(second, abs(distance))//2
            count = 1+int(bool(distance))
            # Each RNG call overwrites the byte and the first coordinate.
            result = (10+count+(delta if distance > 0 else -delta)) % 256
            yield byte, idx, limit, counter, first, second, value, count, result


def guest(code):
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    m.mem_map(0, 0x200000)
    m.mem_map(0x15000000, 0x200000)
    m.mem_write(ENTRY, code)
    m.mem_write(RNG, bytes.fromhex('03e0000800000000'))

    def random(cpu, pc, size, data):
        nonlocal calls
        if not calls:
            assert cpu.mem_read(out, 6) == coords
        cpu.reg_write(reg.UC_MIPS_REG_V0, (first, second)[calls] & 0xffffffff)
        calls += 1
        cpu.mem_write(BASE+13, bytes([10+calls]))
        cpu.mem_write(BASE, struct.pack('>h', calls))

    m.hook_add(UC_HOOK_CODE, random, begin=RNG, end=RNG)
    coords = struct.pack('>3h', -7, 32767, -32768)
    for byte, idx, limit, counter, first, second, value, count, result in cases():
        for out in (OUTPUT, BASE):
            calls = 0
            m.mem_write(OUTPUT, bytes(6))
            m.mem_write(BASE, coords+bytes(2)+bytes([idx])+bytes(4)+bytes([byte % 256]))
            m.mem_write(COUNTER, struct.pack('>i', counter))
            m.mem_write(TABLE+10*idx, bytes([limit]))
            for i, arg in enumerate((BASE, out, COUNTER, 0)):
                m.reg_write(reg.UC_MIPS_REG_A0+i, arg)
            m.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
            m.reg_write(reg.UC_MIPS_REG_RA, 0x15000000)
            m.emu_start(ENTRY, 0x15000000, count=160)
            assert m.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
            assert m.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
            assert calls == count and m.reg_read(reg.UC_MIPS_REG_V0) == 0
            assert m.mem_read(BASE+13, 1)[0] == result
            assert m.mem_read(out, 6) == struct.pack('>h', count)+coords[2:]
            assert m.mem_read(COUNTER, 4) == struct.pack('>i', value)


DRIVER = r"""
#include <ultra64.h>
@view
u8 D_80095CE1[2560];
static PositionRecord1A89B0 record;
static s32 calls, first, second;
s32 func_151EF610(void) {
    record.position[0] = ++calls;
    record.unkD = 10+calls;
    return calls == 1 ? first : second;
}
@body
static const s32 rows[][9] = {@rows};
static int run(void) {
    for (u32 i = 0; i < sizeof(rows)/sizeof(rows[0]); ++i) {
        const s32 *r = rows[i];
        s16 output[3] = {0};
        s32 counter = r[3];
        record.unkD = r[0];
        record.tableIndex = r[1];
        record.position[0] = -7;
        record.position[1] = 32767;
        record.position[2] = -32768;
        D_80095CE1[10*r[1]] = r[2];
        calls = 0;
        first = r[4];
        second = r[5];
        if (func_1517B500(&record, output, &counter, 0) || counter != r[6] ||
            calls != r[7] || (u8)record.unkD != r[8] || output[0] != calls ||
            output[1] != 32767 || output[2] != -32768) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME/UNIT).read_text()
    start = text.index('s32 '+NAME+'(')
    body = text[start:text.index('\n}', start)+2]
    view = text[text.rindex('typedef struct {', 0, start):text.index('extern u8 D_80095CE1')]
    rows = ',\n'.join('{'+str(row)[1:-1]+'}' for row in cases())
    driver = DRIVER.replace('@view', view).replace('@rows', rows)+START
    path, exe = tmp/'test.c', tmp/'test'
    for variant, status in [(body, 0), (body.replace('>=', '>'), 1),
                            (body.replace('<< 8', '<< 7'), 1), (body.replace('% 8', '% 7'), 1)]:
        path.write_text(driver.replace('@body', variant))
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


def verify(tmp):
    raw, refs = compile_slot(tmp)
    rom = (GAME/'conker.us.bin').read_bytes()
    elf = (GAME/'build/conker.us.elf').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    code = struct.pack('>122I', *bound_blob(raw, refs, syms, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 488)
    retail = rom[0x1A89B0:0x1A89B0+488]
    assert code == elf[at:at+488] == retail
    table = elf_slot_offset(elf, 0x8008CEBC, 68)
    entries = rom[0x23197C:0x2319C0]
    assert elf[table:table+68] == entries and entries[12:16] == struct.pack('>I', ENTRY)
    guest(retail)
    guest(code)
    native(tmp)
    print(NAME, '3072 cases per MIPS stream, 1536 per SDK32 profile, three controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
