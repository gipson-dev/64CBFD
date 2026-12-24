"""Check the projectile interpolation loop, both callers and adjacent flyby constant."""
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
from tools.experiments.game_remaining_donor_candidates import compile_owner, sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests import game_particle_ring_tick_150b40e8_guest as guest

GAME = ROOT / 'conker'
ENTRY = 0x151C436C
NAME = 'func_151C436C'
SCALE = 0x800AAA7C
FLYBY = 0x800AAA38


def f32(value):
    return struct.unpack('>f', struct.pack('>f', value))[0]


def vectors():
    for ticks in (-3, 0, 1, 2, 5, 16, 60):
        for i in range(16):
            values = [f32((i - 7) * (j - 2) * 0.123 + j * (-4.5)**j) for j in range(6)]
            result = values[:]
            for _ in range(ticks):
                for j in range(3):
                    diff = f32(result[j + 3] - result[j])
                    result[j] = f32(result[j] + f32(diff * f32(0.228659)))
            yield ticks, values, result


def run_guest(rom, raw):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    sp, pos = 0x31000, 0x20110
    for addr in (0x20000, 0x30000, 0xAA000, 0xBE000, 0x151C2000, ENTRY & ~4095):
        cpu.mem_map(addr, 8192)
    cpu.mem_write(SCALE & 0x1FFFFFFF, bytes.fromhex('3e6a2596'))
    cpu.mem_write(ENTRY, raw)
    for pc in (0x151C26A0, 0x151C2760):
        offset = pc - 0x15000000 + 0x2D4B0
        cpu.mem_write(pc, rom[offset:offset+32])
    count = 0
    for ticks, before, after in vectors():
        for pc, end in ((ENTRY, ENTRY + 116), (0x151C26A0, 0x151C26BC), (0x151C2760, 0x151C2780)):
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, end)
            cpu.reg_write(reg.UC_MIPS_REG_A1, pos)
            cpu.reg_write(reg.UC_MIPS_REG_A2, ticks & 0xFFFFFFFF)
            cpu.reg_write(reg.UC_MIPS_REG_S1, pos - 0x110)
            cpu.mem_write(sp + 0x50, struct.pack('>I', pos))
            cpu.mem_write(sp + 0x1F4, struct.pack('>f', ticks + (-0.75 if ticks < 0 else 0.75)))
            cpu.mem_write(0xBE9E4, struct.pack('>i', ticks))
            cpu.mem_write(pos, b'x'*16 + struct.pack('>6f', *before) + b'y'*8)
            cpu.emu_start(pc, end, count=2000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert cpu.mem_read(pos, 48) == b'x'*16 + struct.pack('>6f', *after) + b'y'*8, (ticks, hex(pc))
            count += 1
    print('guest', count, flush=True)


def native(tmp, source):
    start = source.index('void func_151C436C(')
    body = source[start:source.index('\n}', start)+2]
    end = source.index('} SmoothedPosition;') + len('} SmoothedPosition;')
    declaration = source[source.rindex('typedef struct', 0, end):end]
    rows = []
    for ticks, before, after in vectors():
        rows.append('{' + str(ticks) + ',{' + ','.join(x.hex()+'f' for x in before) +
                    '},{' + ','.join(x.hex()+'f' for x in after) + '}}')
    program = """#include <ultra64.h>
""" + declaration + """
struct Row { s32 ticks; f32 before[6], after[6]; };
static const struct Row rows[] = {
""" + ',\n'.join(rows) + """
};
BODY
void _start(void) {
    int error = 0;
    for (unsigned i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        SmoothedPosition p = {0};
        __builtin_memcpy(&p.x, rows[i].before, 24);
        func_151C436C(NULL, &p, rows[i].ticks);
        for (unsigned j = 0; j < 24; j++)
            if (((u8 *)&p)[16+j] != ((const u8 *)rows[i].after)[j]) error = 1;
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path, exe = tmp / 'native.c', tmp / 'native'
    for opt, variant, result in [('-O0', body, 0), ('-O2', body, 0), ('-O3', body, 0),
                                 ('-O2', body.replace('0.228659f', '0.228658f'), 1),
                                 ('-O2', body.replace('ticks > 0', 'ticks > 1'), 1)]:
        path.write_text(program.replace('BODY', variant))
        subprocess.run([*native_command(opt), '-mstackrealign', path, '-o', exe], cwd=ROOT, check=True)
        assert subprocess.run([exe], timeout=10).returncode == result
    print('native passed')


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
        binding, = [row for row in rows if row[1] == 'func_151C2734' and int(row[2], 0) == 0x204]
        assert binding[3:7] == ['0xC4260004', '0xC4260000', 'R_MIPS_LO16:.rodata',
                                'R_MIPS_LO16:D_800AAA38']
    source = (sources / 'generated_1EF500.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    pool = sections(obj)['.rodata'][1]
    assert pool[:8] == bytes.fromhex('3e6a25963f666666')
    base, data = sections(path)['.game_data']
    for i, addr in enumerate((SCALE, FLYBY)):
        assert symbols[f'D_{addr:08X}'] == addr
        assert data[addr-base:addr-base+4] == pool[4*i:4*i+4]
    assert symbols[NAME] == ENTRY
    symbols['.rodata'] = SCALE
    raw = struct.pack('>29I', *guest.bound_blob(*guest.payload(obj, NAME), symbols))
    off = elf_slot_offset(elf, ENTRY, 116)
    assert raw == elf[off:off+116] == rom[0x1F181C:0x1F1890]
    flyby, refs = guest.payload(obj, 'func_151C2734')
    assert refs[0x204] == [('R_MIPS_LO16', '.rodata')]
    assert flyby[0x204:0x208] == bytes.fromhex('c4260004')
    off = elf_slot_offset(elf, 0x151C2734, 924)
    start = 0x151C2734 - 0x15000000 + 0x2D4B0
    assert elf[off:off+924] == rom[start:start+924]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert [i for i in range(0, len(rom), 4) if struct.unpack_from('>I', rom, i)[0] == jal] == [
        0x1EFB64, 0x1EFC28]
    run_guest(rom, raw)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
