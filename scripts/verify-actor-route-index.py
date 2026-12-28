"""Check the actor route lookup, four callers, guest reads and SDK32 results."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_READ
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_B3020.c'
NAME = 'func_1508855C'
ENTRY = 0x1508855C


def cases():
    for slot in range(-128, 128):
        for count in (0, 1, 2, 5, 7):
            for delta in (0, -1, 1):
                yield slot*812+delta, count, 0, int(count != 0), slot
    for delta in (-2147483648, -812, -811, 0, 811, 812, 2147483647):
        for players, extra in ((-128, -128), (-1, 3), (4, -1), (2, 5), (127, 127)):
            yield delta, players, extra, 1, -1
        yield delta, 1, 2, 0, 1


def reference(delta, players, extra, active, tag):
    slot = int(delta / 812)
    records = [tag, -1, 1, tag, 127, -128, tag] + [2]*247
    if not active or slot == 0:
        return records, 0 if active else -1, []
    reads = []
    for index in range(1, players+extra):
        reads.append(index)
        if records[index] == slot:
            return records, index, reads
    return records, -1, reads


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    # Unicorn reports physical addresses to memory hooks for KSEG0 loads.
    table = 0x100000
    reads = []

    def observe(machine, access, address, size, data, context):
        if table <= address < table+0x10000:
            assert size == 1 and (address-table) % 0x84 == 0x31
            reads.append((address-table)//0x84)

    cpu.hook_add(UC_HOOK_MEM_READ, observe)
    data = bytearray(254*0x84)
    data[0x31::0x84] = bytes([2])*254
    cpu.mem_write(table, bytes(data))
    for case in cases():
        delta, players, extra, active, tag = case
        records, result, indices = reference(*case)
        data[0x31:7*0x84:0x84] = bytes(t & 255 for t in records[:7])
        cpu.mem_write(table, bytes(data[:7*0x84]))
        cpu.mem_write(0x872A0, struct.pack('>I', table | 0x80000000 if active else 0))
        cpu.mem_write(0xD2398, struct.pack('>bb', players, extra))
        cpu.reg_write(reg.UC_MIPS_REG_A0, (0x800CC2D0+delta) & 0xffffffff)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x15000000)
        reads.clear()
        cpu.emu_start(ENTRY, 0x15000000, count=4096)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result & 0xffffffff, case
        assert reads == indices, (case, reads[:7], indices[:7])


DRIVER = r"""
typedef int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;
#define NULL ((void *)0)
static u8 records[254][0x84], D_800CC2D0[1], *D_800872A0;
static s8 D_800D2398, D_800D2399;
@body
static const s32 rows[][6] = {@rows};
static int run(void) {
    for (int i = 0; i < 254; i++) records[i][0x31] = 2;
    for (u32 i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        const s32 *r = rows[i];
        D_800D2398 = r[1];
        D_800D2399 = r[2];
        D_800872A0 = r[3] ? (u8 *)records : NULL;
        records[0][0x31] = records[3][0x31] = records[6][0x31] = r[4];
        records[1][0x31] = 255;
        records[2][0x31] = 1;
        records[4][0x31] = 127;
        records[5][0x31] = 128;
        if (func_1508855C((s32)((u32)D_800CC2D0 + (u32)r[0])) != r[5]) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME/UNIT).read_text()
    start = text.index('s32 '+NAME+'(s32 actorAddress) {')
    body = text[start:text.index('\n}', start)+2]
    rows = ',\n'.join('{'+str((*c, reference(*c)[1]))[1:-1]+'}' for c in cases())
    driver = DRIVER.replace('@rows', rows)+START
    path, exe = tmp/'test.c', tmp/'test'
    for old, new in [('', ''), ('index = 1;', 'index = 0;'), ('*(s8 *)', '*(u8 *)'),
                     ('<= count', '< count'), ('0x32C', '0x330')]:
        assert not old or body.count(old) == 1
        path.write_text(driver.replace('@body', body.replace(old, new)))
        for opt in (['-O2'] if old else ['-O0', '-O2', '-O3']):
            subprocess.run(native_command(opt)+['-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))


def verify(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+NAME+'=' not in plan
    obj = tmp/'raw.o'
    pre, = [shlex.split(line) for line in plan.splitlines() if line.endswith(' > build/'+UNIT)]
    with (tmp/'route.c').open('wb') as stream:
        subprocess.run(pre[:-2], cwd=GAME, stdout=stream, check=True)
    subprocess.run(cmd[:-2]+[obj, tmp/'route.c'], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 144 and len(refs) == 8 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    linked = struct.pack('>36I', *bound_blob(raw, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 144)
    assert linked == elf[at:at+144] == rom[0xB5A0C:0xB5A9C]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    callers = ((0x150538CC, 0x80E0C), (0x15088780, 0xB5C48),
               (0x15088D58, 0xB6234), (0x150D7790, 0x104D74))
    for address, site in callers:
        size, = [row[2] for _, name, row, _ in symbol_rows(elf) if name == f'func_{address:08X}']
        offset = address-0x14FD2B50
        pos = elf_slot_offset(elf, address, size)
        assert offset <= site < offset+size
        assert elf[pos:pos+size] == rom[offset:offset+size] and rom[site:site+4] == jal
    guest(linked)
    native(tmp)
    print(NAME, '36 direct words, eight bindings, four callers,', len(list(cases())), 'cases per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
