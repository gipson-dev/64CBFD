"""Verify the mode 8 marker cursor and event dispatch."""
import csv
import subprocess
from pathlib import Path
import struct
from itertools import product
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

GAME = ROOT / 'conker'
NAME = 'func_151E82B8'
ENTRY = 0x151E82B8
TABLE = 0x8008FDEC


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = (sources / 'generated_20AE20.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    assert symbols[NAME] == ENTRY and symbols['D_8008FDEC'] == TABLE
    code = struct.pack('>76I', *bound_blob(*payload(obj, NAME), symbols))
    off = elf_slot_offset(elf, ENTRY, 304)
    pos = ENTRY - 0x15000000 + 0x2D4B0
    assert code == elf[off:off+304] == rom[pos:pos+304]
    assert code[36:40] == bytes.fromhex('14a20015')
    off = elf_slot_offset(elf, TABLE, 48)
    assert elf[off:off+48] == rom[0x2348AC:0x2348DC]
    assert struct.unpack_from('>I', elf, off+32)[0] == ENTRY
    cases = []
    for cursor, timer, end in product((-32768, -3, -2, -1, 0, 1, 2, 3),
                                      (-1, 0, 120, 121, 122, 445, 446, 447), (0, 1)):
        event = cursor == -1 and timer >= 121
        index = 0 if cursor == -2 else cursor
        scan = index >= 0 and timer >= 446
        final = 0 if event else (-1 if end else 4) if scan else index
        cases.append((cursor, timer, end, final, 0 if event or scan else timer,
                      9 if event else 8, 255 if event else 12, int(event)))
    guest(code, cases)
    start = source.index('void ' + NAME + '(void) {')
    body = source[start:source.index('\n}', start)+2]
    native(tmp, body, cases)
    print('76 words, mode 8,', len(cases), 'cases per stream and controls passed')


def guest(code, cases):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    stack = 0x300000

    def put(addr, value, size=4):
        cpu.mem_write(addr, (value % (1 << (size*8))).to_bytes(size, 'big'))

    def hook(machine, address, size, unused):
        calls.append(address)
        if address == 0x151E530C:
            put(0xE0A80, cursor, 2)
            put(0xE0A90, timer)
        else:
            assert [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)] == [6, 29, 0, 0]
            assert cpu.mem_read(cpu.reg_read(reg.UC_MIPS_REG_SP)+16, 4) == bytes.fromhex('00000001')

    for address in (0x151E530C, 0x1501C730):
        cpu.mem_write(address, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    put(0xE0BD8, 0x80180000)
    for i in range(5):
        put(0x180000+i*4, 0x80190000+i)
    for cursor, timer, end, final, elapsed, mode, flag, event in cases:
        calls = []
        cpu.mem_write(0x190000, bytes([1, 2, 3, 42, 61 if end else 4]))
        put(0xE0A80, 3, 2)
        put(0xE0A90, 20)
        put(0xE0B94, 8, 1)
        put(0x8FDCC, 12, 2)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, ENTRY+512)
        cpu.emu_start(ENTRY, ENTRY+512, count=300)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY+512
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert calls == [0x151E530C] + [0x1501C730]*event
        for addr, size, value in [(0xE0A80, 2, final), (0xE0A90, 4, elapsed),
                                  (0xE0B94, 1, mode), (0x8FDCC, 2, flag)]:
            assert int.from_bytes(cpu.mem_read(addr, size), 'big', signed=True) == value


def native(tmp, body, cases):
    header = """
typedef int s32;
typedef short s16;
typedef unsigned char u8;
s16 D_800E0A80, D_8008FDCC;
s32 D_800E0A90, *row, calls;
u8 D_800E0B94, data[5] = {1, 2, 3, 42, 4};
u8 *D_800E0BD8[] = {data, data+1, data+2, data+3, data+4};
void func_151E530C(void) { calls++; D_800E0A80=row[0]; D_800E0A90=row[1]; }
void func_1501C730(int a,int b,int c,int d,int e) {
    calls += a==6 && b==29 && !c && !d && e==1 ? 10 : 100;
}
"""
    rows = ','.join('{' + ','.join(map(str, c)) + '}' for c in cases)
    main = 'int cases[][8] = {' + rows + '};' + """
void _start(void) {
    int bad=0;
    for (int i=0; i<sizeof(cases)/sizeof(cases[0]); i++) {
        row=cases[i]; calls=0; data[4]=row[2]?61:4;
        D_800E0B94=8; D_8008FDCC=12; D_800E0A80=3; D_800E0A90=20;
        func_151E82B8();
        if (D_800E0A80!=row[3] || D_800E0A90!=row[4] || D_800E0B94!=row[5] ||
            D_8008FDCC!=row[6] || calls!=1+10*row[7]) bad=1;
    }
    asm volatile("int $0x80"::"a"(1),"b"(bad));
    __builtin_unreachable();
}
"""
    for opt in ('-O0', '-O2', '-O3'):
        for old, new in [('', ''), ('idle = -1', 'idle = -3'), ('0x1BE', '0x1BF')]:
            path = tmp / 'cursor.c'
            path.write_text(header + body.replace(old, new) + main)
            exe = tmp / 'cursor'
            subprocess.run(['gcc', '-m32', opt, '-nostdlib', '-static', '-fno-pie',
                            '-fno-stack-protector', '-ffreestanding', path, '-o', exe], check=True)
            assert subprocess.run([exe]).returncode == int(bool(old))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
