"""Compare the Init sound handle search with retail and a first-match oracle."""
import itertools
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1000FEF0
NAME = 'func_1000FEF0'
OBJ = 'build/src/init_EB00.c.o'


def cases():
    # Record types 0..3 fail one predicate each. Type 4 matches with unrelated flags set.
    for handle, count, kinds in itertools.product((0, 1, 0x8000, 0xFFFF), (-1, 0, 1, 2, 3),
                                                   itertools.product(range(5), repeat=3)):
        expected = next((i for i, kind in enumerate(kinds)
                         if handle and i < count and kind == 4), -1)
        yield handle, count, kinds, expected


def guest():
    check_compiler({OBJ: [(NAME, 160, 4)]}, suffix='.nounroll.compact')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    code = struct.pack('>40I', *bound_blob(*payload(GAME / OBJ, NAME), symbols))
    pos = elf_slot_offset(elf, ENTRY, 160)
    assert code == elf[pos:pos+160] == rom[0xFEF0:0xFF90]
    for call in (0x10010B1C, 0x10010B78):
        pos = elf_slot_offset(elf, call, 8)
        assert elf[pos:pos+8] == rom[call-0x10000000:call-0x10000000+8]
        assert struct.unpack_from('>I', elf, pos)[0] == 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x1000F000, 0x1000)
    cpu.mem_write(ENTRY, code)
    table = symbols['D_80041FE0'] & 0x1FFFFFFF
    size = symbols['D_80042760'] & 0x1FFFFFFF
    for handle, count, kinds, expected in cases():
        records = bytearray(3 * 48)
        for i, kind in enumerate(kinds):
            struct.pack_into('>I4xII4xH', records, i * 48 + 16,
                             0x80 if kind == 3 else 0x101, 0x80050000 + (kind == 1),
                             0xFFFFFFFE + (kind == 2), handle ^ (kind == 0))
        cpu.mem_write(table, bytes(records))
        cpu.mem_write(size, struct.pack('>i', count))
        for register, value in ((reg.UC_MIPS_REG_A0, handle), (reg.UC_MIPS_REG_A1, 0x80050000),
                                (reg.UC_MIPS_REG_A2, 0xFFFFFFFE), (reg.UC_MIPS_REG_RA, 0x90000),
                                (reg.UC_MIPS_REG_SP, 0x80000), (reg.UC_MIPS_REG_S0, 0xABCDEF)):
            cpu.reg_write(register, value)
        cpu.emu_start(ENTRY, 0x90000, count=200)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x90000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80000
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0xABCDEF
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == expected & 0xFFFFFFFF
        assert cpu.mem_read(table, len(records)) == records


def native():
    src = (GAME / 'src/init_EB00.c').read_text()
    start = src.index('s32 func_1000FEF0(u16 handle,')
    body = src[start:src.index('\n}', start)+2]
    rows = ['{' + ','.join(map(str, (handle, count, *kinds, expected))) + '}'
            for handle, count, kinds, expected in cases()]
    driver = """
#include <ultra64.h>
#include "structs.h"
static struct15 D_80041FE0[3];
static s32 D_80042760;
static struct127 owners[2];
static const int cases[][6] = { @rows };
@body
static int run(void) {
    if (sizeof(struct15) != 48) return 2;
    for (u32 n = 0; n < sizeof(cases) / sizeof(cases[0]); n++) {
        const int *c = cases[n];
        D_80042760 = c[1];
        for (int i = 0; i < 3; i++) {
            int kind = c[i+2];
            struct15 *record = &D_80041FE0[i];
            record->unk24 = c[0] ^ (kind == 0);
            record->unk18 = (s32)&owners[kind == 1];
            record->unk1C = -2 + (kind == 2);
            record->unk10 = kind == 3 ? 0x80 : 0x101;
        }
        if (func_1000FEF0(c[0], owners, -2) != c[5]) return 1;
    }
    return 0;
}
""".replace('@rows', ',\n'.join(rows)).replace('@body', body)
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        path, exe = Path(tmp) / 'lookup.c', Path(tmp) / 'lookup'
        path.write_text(driver + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run([*native_command(opt), path, '-o', exe], cwd=GAME.parent, check=True)
            subprocess.run([exe], check=True)


if __name__ == '__main__':
    guest()
    native()
    total = sum(1 for _ in cases())
    print(f'Sound handle lookup passed {total} guest and {3 * total} native cases')
