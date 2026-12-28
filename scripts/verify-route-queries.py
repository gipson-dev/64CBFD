"""Verify script queries 11 and 12 through the route table and the original dispatcher."""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SLOTS = [('func_15088270', 64, 2), ('func_150882B0', 52, 2)]
RATES = (-2147483648., -8192.75, -1.75, -.875, -0., .875, 123.75, 2147483520.)


def exercise(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    table, args, stack, stop = 0x120000, 0x130000, 0x80180000, 0x15001000
    targets = {11: 0x15088270, 12: 0x150882B0}
    visits = []

    def enter(machine, pc, size, user):
        visits.append((pc, machine.reg_read(reg.UC_MIPS_REG_A0)))

    for query, target in targets.items():
        opcode = struct.pack('>I', 0x0C000000 | ((target >> 2) & 0x3FFFFFF))
        sites = [m.start() + 0x2D4B0 for m in re.finditer(re.escape(opcode), text) if m.start() % 4 == 0]
        assert sites == [0xCB9B0 if query == 11 else 0xCB9C0]
        cpu.hook_add(UC_HOOK_CODE, enter, begin=target, end=target)

    def check(query, index, expected):
        cpu.mem_write(args, struct.pack('>III', 17, 19, index))
        for entry in (targets[query], 0x1509E3DC):
            visits.clear()
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            cpu.reg_write(reg.UC_MIPS_REG_A0, index if entry == targets[query] else 0)
            cpu.reg_write(reg.UC_MIPS_REG_A1, query)
            cpu.reg_write(reg.UC_MIPS_REG_A2, args)
            cpu.emu_start(entry, stop, count=256)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert visits == [(targets[query], index)]
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == expected & 0xFFFFFFFF

    cpu.mem_write(0x872A0, bytes(4))
    for query in targets:
        check(query, 0xFFFFFFFF, 0)
    cpu.mem_write(0x872A0, struct.pack('>I', table))
    records = bytearray([0xA5] * (4 * 0x84))
    for index in range(4):
        for lap in range(-128, 128):
            rate = RATES[(index + lap) % len(RATES)]
            struct.pack_into('>f', records, index * 0x84 + 0x14, rate)
            struct.pack_into('b', records, index * 0x84 + 0x27, lap)
            cpu.mem_write(table, bytes(records))
            check(11, index, int(rate))
            check(12, index, lap)
            assert cpu.mem_read(table, len(records)) == records


def native(tmp):
    src = (GAME / 'src/game/generated_B3020.c').read_text()
    defs = '\n'.join(re.search(r'^s32 ' + key + r'\([^;]+?\) \{.*?^}', src, re.M | re.S)[0]
                     for key, _, _ in SLOTS)
    program = """#include <ultra64.h>
#include "cbfd_function_names.h"
u8 *D_800872A0;
""" + defs + """
typedef struct {
    u8 prefix[0x14];
    f32 rate;
    u8 middle[0xF];
    s8 lap;
    u8 suffix[0x5C];
} Route;
static Route records[4];
static const f32 rates[] = {RATES};
static int run(void) {
    if (sizeof(Route) != 0x84 || getRouteProjectedRate(-1) || getRouteLapCount(-1)) return 1;
    D_800872A0 = (u8 *)&records;
    for (int i = 0; i < 4; i++) {
        for (int n = -128; n < 128; n++) {
            f32 rate = rates[(i + n + 128) % 8];
            records[i].rate = rate;
            records[i].lap = n;
            if (getRouteProjectedRate(i) != (s32)rate) return 2;
            if (getRouteLapCount(i) != n) return 3;
        }
    }
    return 0;
}
""".replace('RATES', ','.join(str(x) + 'f' for x in RATES)) + START
    source = tmp / 'route.c'
    exe = tmp / 'route'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new, status in [('', '', 0), ('*(s8 *)', '*(u8 *)', 3), ('index * 0x84', 'index * 0', 2)]:
            source.write_text(program.replace(old, new))
            subprocess.run(native_command(opt) + [source, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    check_compiler({'build/src/game/generated_B3020.c.o': SLOTS})
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    rom = (GAME / 'conker.us.bin').read_bytes()
    reference = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880]
    linked = sections['.game'][1], sections['.game_data'][1]
    assert reference == linked
    for image in (reference, linked):
        exercise(*image)
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        native(Path(folder))
    print('29 direct words, 4 relocations, 4100 executions per image, 3 native profiles')
