"""Check channel initialization, player-stop ordering and the state pointer spill."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_1000E934'
ENTRY = 0x1000E934
UNIT = 'src/init_B1B0.c'


def images(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd = next(shlex.split(line) for line in plan if '/cc -c ' in line and obj + '.compact ' in line)
    recipe = next(line for line in plan if line.endswith(' > ' + cmd[-1]))
    with (tmp / 'processed.c').open('wb') as out:
        subprocess.run(shlex.split(recipe.split(' > ')[0]), cwd=GAME, stdout=out, check=True)
    raw = tmp / 'raw.o'
    subprocess.run(cmd[:-2] + [raw, tmp / 'processed.c'], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 352 and len(refs) == len(sites) == 22
    assert code[176:184] == fitted[176:184] == bytes.fromhex('afa500448fa50044')
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as stream:
        guards = {int(r['offset'], 16) for r in csv.DictReader(stream) if r['function'] == NAME}
    # Only the first slot store and the loop comparison exchange places
    # with independent cursor increments.
    assert guards == {0x94, 0x9C, 0xBC, 0xE0}
    for offset, word in [(0x94, 0xAC500000), (0x9C, 0x24420010),
                         (0xBC, 0x24A50004), (0xE0, 0x2E610003)]:
        assert code[offset:offset+4] == struct.pack('>I', word)
    # All six table addresses and the channel reset must now match before fitting.
    assert refs == sites
    assert code[:0x60] == fitted[:0x60]
    assert not guards.intersection(refs)
    # The bound and two cursor increments must come directly from IDO.
    for offset, word in [(0x60, 0x24120010), (0x98, 0x24630010), (0xD0, 0x27DE0004)]:
        assert code[offset:offset+4] == fitted[offset:offset+4] == struct.pack('>I', word)
    assert guards == {i for i in range(0, 352, 4)
                      if code[i:i+4] != fitted[i:i+4] or refs.get(i) != sites.get(i)}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    offset = elf_slot_offset(elf, ENTRY, 352)
    rom = (GAME / 'conker.us.bin').read_bytes()
    retail = rom[0xE934:0xEA94]
    call = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    for pc, pos in [(0x1500006C, 0x2D51C), (0x151DDBF4, 0x20B0A4)]:
        at = elf_slot_offset(elf, pc, 4)
        assert elf[at:at+4] == rom[pos:pos+4] == call
    assert struct.pack('>88I', *bound_blob(fitted, sites, symbols)) == retail == elf[offset:offset+352]
    return (struct.pack('>88I', *bound_blob(code, refs, symbols)), retail), symbols


def simulate(code, symbols, fill):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    start = 0x417A0
    expected = bytearray([fill]) * (0x41E68 - start)
    cpu.mem_write(start, bytes(expected))
    cpu.mem_write(0x7FF00, bytes([fill]) * 256)
    calls = []

    def put(addr, data):
        expected[addr-start:addr-start+len(data)] = data

    def check():
        assert cpu.mem_read(start, len(expected)) == expected

    def callback(machine, pc, size, name):
        arg = machine.reg_read(reg.UC_MIPS_REG_A0)
        if name == 'func_10008F24':
            assert arg == len(calls) < 3
            for table, value in [(0x418B0, 0x8000), (0x417C0, 0x100)]:
                put(table + 64 * arg, struct.pack('>I', value) * 16)
            check()
            for addr in (0x417B0, 0x418A0, 0x41890, 0x41880):
                put(addr + 4 * arg, bytes(4))
        else:
            assert len(calls) == 3 and arg == 0x800419A8
            assert machine.reg_read(reg.UC_MIPS_REG_A1) == 1200
            check()
            machine.mem_write(0x419A8, bytes(1200))
            put(0x419A8, bytes(1200))
        calls.append(name)
        # The caller must recover the state pointer after each player stop.
        machine.reg_write(reg.UC_MIPS_REG_A1, 0xDEADBEEF)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for name in ('func_10008F24', 'bzero'):
        cpu.hook_add(UC_HOOK_CODE, callback, name, symbols[name], symbols[name])
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80080000)
    cpu.reg_write(reg.UC_MIPS_REG_RA, 0x60000)
    cpu.emu_start(ENTRY, 0x60000, count=1000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x60000
    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80080000
    assert calls == ['func_10008F24'] * 3 + ['bzero']
    put(0x419A0, bytes(1))
    for i in range(12):
        put(0x419AC + 100 * i, bytes([255]) * 4)
    check()


DRIVER = """
typedef int s32;
typedef unsigned int u32;
typedef struct { int unused; } struct151;
typedef struct { int first, unk4, tail[23]; } struct137;
#define NULL ((void *)0)
static struct151 *D_800417B0[3];
static int D_80041880[3], D_80041890[3], D_800418A0[3];
static int D_800418B0[48], D_800417C0[48];
static unsigned char D_800419A0;
static struct137 D_800419A8[12];
#define D_80041E58 (D_800419A8 + 12)
static int calls, error;
static void func_10008F24(unsigned char ch) {
    if (ch != calls++ || ch >= 3) { error = 1; return; }
    if (!D_800417B0[ch] || !D_80041880[ch] || !D_80041890[ch] || !D_800418A0[ch]) error = 1;
    for (int i = ch*16; i < ch*16+16; i++)
        if (D_800418B0[i] != 0x8000 || D_800417C0[i] != 0x100) error = 1;
}
static void bzero(void *p, unsigned n) {
    if (calls != 3 || p != D_800419A8 || n != 1200) error = 1;
    while (n) ((unsigned char *)p)[--n] = 0;
}
@body
int run(void) {
    struct151 root;
    for (int i=0; i<3; i++) {
        D_800417B0[i] = &root;
        D_80041880[i] = D_80041890[i] = D_800418A0[i] = 42;
    }
    D_800419A0 = 1;
    for (int i=0; i<12; i++) D_800419A8[i].first = 1;
    func_1000E934();
    if (calls != 3 || error || D_800419A0) return 1;
    for (int i=0; i<3; i++)
        if (D_800417B0[i] || D_80041880[i] || D_80041890[i] || D_800418A0[i]) return 1;
    for (int i=0; i<12; i++)
        if (D_800419A8[i].first || D_800419A8[i].unk4 != -1) return 1;
    return 0;
}
"""


def native(tmp):
    src = (GAME / UNIT).read_text()
    i = src.index('void ' + NAME + '(void) {')
    body = src[i:src.index('\n}', i)+2]
    path, exe = tmp / 'test.c', tmp / 'test'
    for before, after in [('', ''), ('state80[-1] = 0', 'state80[-1] = 1'),
                          ('value100 = 0x100;', 'value100 = 0x101;'),
                          ('record - 4', 'record - 3')]:
        assert before in body
        path.write_text(DRIVER.replace('@body', body.replace(before, after)) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-fno-builtin', path, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(bool(before))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        programs, addresses = images(Path(directory))
        for seed in (1, 0x55, 0x80, 0xA5, 0xFF):
            for program in programs:
                simulate(program, addresses, seed)
        native(Path(directory))
        print('Five paired MIPS cases and three native profiles with three negative controls passed')
