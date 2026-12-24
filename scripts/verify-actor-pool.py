"""Check the two actor array scans, their call sites and native array offsets."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT / 'conker'
LOOKUP, CLEAR = 0x15063C60, 0x150727F0
BASE, STRIDE = 0x800CC2D0, 0x32C
UNITS = [(LOOKUP, 'game/generated_90840', 137, 14, [0x32C, 4, 0x65, 0x4F4C]),
         (CLEAR, 'game_981E0', 74, 20, [0x32C, 0x65, 0x218, 0x232, 0x4F4C])]


def verify(tmp, private=None):
    rom = (C / 'conker.us.bin').read_bytes()
    elf = ((private / 'test.elf') if private else C / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols['D_800CC2D0'] == BASE
    guards = private / 'guards.csv' if private else C / 'retail_word_patches.us.csv'
    with guards.open() as stream:
        guarded = {row['function'] for row in csv.DictReader(stream)}

    def read(addr, length):
        offset = elf_slot_offset(elf, addr, length)
        pos = addr - 0x15000000 + 0x2D4B0 if addr < 0x80000000 else addr-0x80000000+0x1A4AC0
        assert elf[offset:offset+length] == rom[pos:pos+length]
        return rom[pos:pos+length]

    bodies = []
    programs = {}
    for addr, unit, count, relocations, addends in UNITS:
        name = f'func_{addr:08X}'
        assert name not in guarded and symbols[name] == addr
        path = private / (Path(unit).name+'.o') if private else C / ('build/src/'+unit+'.c.o')
        data, refs = payload(path, name)
        assert len(refs) == relocations
        offsets = [int.from_bytes(data[i+2:i+4], 'big') for i in sorted(refs)
                   if refs[i] == [('R_MIPS_LO16', 'D_800CC2D0')]]
        assert [x for x in offsets if x] == addends
        code = struct.pack(f'>{count}I', *bound_blob(data, refs, symbols))
        assert code == read(addr, count*4)
        if private:
            raw = payload(Path(str(path)+'.compact'), name)
            assert raw == (data, refs)
        programs[addr] = code
        source = (C / ('src/'+unit+'.c')).read_text()
        start = source.rindex('struct127 *func_15063C60(' if addr == LOOKUP else 'void func_150727F0(')
        bodies.append(source[start:source.index('\n}', start)+2])
    assert read(0x800863FC+400, 4) == struct.pack('>I', CLEAR)
    calls = {pc: read(pc, 8) for pc in (0x1506A170, 0x1506A388, 0x1506AEC0)}
    guest(programs, calls)
    native(tmp, bodies)


def guest(programs, calls):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x100000)
    for addr, code in {**programs, **calls}.items():
        cpu.mem_write(addr, code)
    pool = BASE & 0x1FFFFFFF
    stack = 0x300000
    cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
    for n in range(2048):
        player = n % 26 if n % 9 else 255
        kind = (n % 256, 256, -1, 7)[n % 4]
        actor = n % 26
        bank = bytearray([0xAA]) * (STRIDE*26)
        first = 0
        expected = bank.copy()
        for i in range(26):
            pos = i*STRIDE
            active = (i+n) % 5
            tag = (kind + int((i+n) % 3 == 0)) & 255
            owner = (actor+1 if (i+n) % 7 == 0 or i == 25 else (i+n*3) % 27)
            struct.pack_into('>IB', bank, pos, active, tag)
            bank[pos+0x65] = owner
            if not first and i < 25 and active and tag == kind and owner == actor+1:
                first = BASE+pos
        expected[:] = bank
        for pos in range(0, 25*STRIDE, STRIDE):
            if any(bank[pos:pos+4]) and bank[pos+0x65] == player+1:
                expected[pos+0x218:pos+0x21C] = bytes(4)
                expected[pos+0x232] = n & 255
        cpu.mem_write(pool, bytes(bank))
        cpu.mem_write(stack+124, struct.pack('>i', kind))
        cpu.reg_write(reg.UC_MIPS_REG_V1, 0x80200000)
        cpu.reg_write(reg.UC_MIPS_REG_A0, BASE+actor*STRIDE)
        cpu.reg_write(reg.UC_MIPS_REG_A1, kind & 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_RA, LOOKUP+548)
        pc = (LOOKUP, 0x1506A170, 0x1506A388)[n % 3]
        stop = LOOKUP+548 if pc == LOOKUP else pc+8
        cpu.emu_start(pc, stop, count=1500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == first and cpu.mem_read(pool, len(bank)) == bank
        cpu.mem_write(0xC3E78, bytes([player]))
        cpu.mem_write(0xD1580, struct.pack('>I', 0x7F000000+n))
        cpu.reg_write(reg.UC_MIPS_REG_T9, CLEAR)
        cpu.emu_start(0x1506AEC0, 0x1506AEC8, count=1500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x1506AEC8
        assert cpu.mem_read(pool, len(bank)) == expected, n
    print('2048 guest pool comparisons per routine', flush=True)


def native(tmp, bodies):
    code = """#include <ultra64.h>
#include "structs.h"
struct127 D_800CC2D0[26];
u8 D_800C3E78;
s32 D_800D1580;
typedef char stride[sizeof(struct127)==0x32C ? 1 : -1];
""" + '\n'.join(bodies) + """
static int run(void) {
    int n,i;
    for(n=0;n<65536;n++){
        int who=n%26, type=n%257;
        struct127 *match=NULL;
        D_800C3E78=n%29==0 ? 255 : who;
        D_800D1580=n;
        for(i=0;i<26;i++){
            struct127 *a=&D_800CC2D0[i];
            a->interaction_state=(i+n)%5;
            a->id=type+((i+n)%3==0);
            a->unk65=((i+n)%7==0 || i==25) ? who+1 : (i+n)%27;
            a->unk218=(void*)a;
            a->unk232=0;
            if(i<25 && !match && a->interaction_state && a->id==type && a->unk65==who+1) match=a;
        }
        if(func_15063C60(&D_800CC2D0[who],type)!=match) return 1;
        func_150727F0();
        for(i=0;i<26;i++){
            struct127 *a=&D_800CC2D0[i];
            int clear=i<25 && a->interaction_state && a->unk65==D_800C3E78+1;
            if(a->unk218!=(clear ? NULL : (void*)a) || a->unk232!=(clear ? (u8)n : 0)) return 2;
        }
    }
    return 0;
}
""" + START
    for level in ('-O0', '-O2', '-O3'):
        for old, new in [('', ''), ('i < 25', 'i < 26'), ('unk232 = D_800D1580', 'unk232 = 0')]:
            src = tmp / 'check.c'
            src.write_text(code.replace(old, new))
            exe = tmp / 'check'
            subprocess.run(native_command(level)+[src, '-o', exe], cwd=ROOT, check=True)
            result = subprocess.run([exe]).returncode
            assert result in ((1, 2) if old else (0,)), (old, result)
        print(level, '65536 native pool cases and both controls passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=C / 'build') as directory:
        verify(Path(directory))
