"""Check vertical motion, its seven call sites and adjacent boundary constant."""
import csv
import itertools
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
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
ENTRY = 0x1505A770
NAME = 'func_1505A770'
POOL = 0x800994E0
SITES = (0x7CB94, 0x7F85C, 0x8161C, 0x82980, 0x86648, 0xDED68, 0xF076C)


def f32(value):
    return struct.unpack('>f', struct.pack('>f', value))[0]


def vectors():
    for time, velocity, gravity, gate in itertools.product(
            (-0.1, 0, 0.05, 0.1, 0.2, 0.3, 0.7, 1.5, 2),
            (-501, -500, -499.75, -1, 0, 1, 500), (-2, 0, 9.8, 99), (0, 1)):
        time, velocity, gravity, gate = map(f32, (time, velocity, gravity, gate))
        y = f32(50.125)
        before = (time, y, velocity, gravity, gate)
        if gate != 0 or velocity > 0:
            step = f32(0.1)
            for _ in range(int(f32(time / step))):
                velocity = f32(velocity - f32(gravity * step))
                y = f32(y + f32(velocity * f32(0.05)))
        else:
            velocity = f32(velocity - f32(gravity * time))
            y = f32(y + f32(f32(velocity * time) * 0.5))
        yield before, (y, max(velocity, -500.0))


def run_guest(rom, raw, constants):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    actor, other, sp = 0x20000, 0x21000, 0x30000
    cpu.mem_map(0x15000000, 0x100000)
    for addr in (actor, sp, 0x99000, 0xD1000):
        cpu.mem_map(addr, 8192)
    cpu.mem_write(0x994DC, constants)
    cpu.mem_write(ENTRY, raw)
    for offset in SITES:
        cpu.mem_write(offset + 0x15000000 - 0x2D4B0, rom[offset:offset+8])
    count = 0
    for (time, y, velocity, gravity, gate), (height, speed) in vectors():
        for offset in (None, *SITES):
            pc = ENTRY if offset is None else offset + 0x15000000 - 0x2D4B0
            end = pc + (572 if offset is None else 8)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, end)
            cpu.reg_write(reg.UC_MIPS_REG_A0, actor if offset in (None, 0xDED68) else 0)
            cpu.reg_write(reg.UC_MIPS_REG_S0, other if offset == 0xDED68 else actor)
            cpu.reg_write(reg.UC_MIPS_REG_F6, 0x41280000)
            cpu.mem_write(other + 0xB8, bytes(4))
            cpu.mem_write(0xD1550, struct.pack('>f', time))
            expected = bytearray(b'x' * 812)
            struct.pack_into('>f', expected, 24, y)
            struct.pack_into('>3f', expected, 32, velocity, gravity, gate)
            cpu.mem_write(actor, bytes(expected))
            cpu.emu_start(pc, end, count=2000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            if offset == 0xDED68:
                assert cpu.mem_read(other + 0xB8, 4) == bytes.fromhex('41280000')
            struct.pack_into('>f', expected, 24, height)
            struct.pack_into('>f', expected, 32, speed)
            assert cpu.mem_read(actor, 812) == expected, (time, velocity, gravity, gate, offset)
            count += 1
    print('guest', count, flush=True)


def native(tmp, source):
    start = source.index('void func_1505A770(struct127 *actor) {')
    body = source[start:source.index('\n}', start)+2]
    rows = ['{' + ','.join(x.hex()+'f' for x in before + after) + '}' for before, after in vectors()]
    program = """#include <ultra64.h>
#include "structs.h"
f32 D_800994DC = 0.1f, D_800D1550;
static const f32 rows[][7] = {
""" + ',\n'.join(rows) + """
};
BODY
void _start(void) {
    int error = 0;
    struct127 actor;
    for (unsigned i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        D_800D1550 = rows[i][0];
        actor.y_position = rows[i][1];
        actor.y_velocity = rows[i][2];
        actor.gravity = rows[i][3];
        actor.unk28 = rows[i][4];
        func_1505A770(&actor);
        if (actor.y_position != rows[i][5] || actor.y_velocity != rows[i][6]) error = 1;
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path, exe = tmp / 'native.c', tmp / 'native'
    for opt, variant, result in [('-O0', body, 0), ('-O2', body, 0), ('-O3', body, 0),
                                 ('-O2', body.replace('0.05f', '0.1f'), 1),
                                 ('-O2', body.replace('-500.0f', '-499.0f'), 1),
                                 ('-O2', body.replace('index < steps', 'index <= steps'), 1),
                                 ('-O2', body.replace('0.5f', '1.0f'), 1)]:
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
        binding, = [r for r in rows if r[1] == 'func_15055E50' and int(r[2], 0) == 0x124]
        assert binding[3:7] == ['0xC43A0008', '0xC43A0000', 'R_MIPS_LO16:.rodata',
                                'R_MIPS_LO16:D_8009943C']
    source = (sources / 'game_83300.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    pool = sections(obj)['.rodata'][1]
    base, data = sections(path)['.game_data']
    constants = data[POOL-base-4:POOL-base+8]
    assert constants == bytes.fromhex('3dcccccd3d4ccccd3d4ccccd')
    assert pool[:8] == constants[4:]
    assert pool[8:12] == data[0x8009943C-base:0x80099440-base]
    assert symbols[NAME] == ENTRY and symbols['D_800994E0'] == POOL
    boundary, refs = payload(obj, 'func_15055E50')
    assert boundary[0x124:0x128] == bytes.fromhex('c43a0008')
    assert refs[0x124] == [('R_MIPS_LO16', '.rodata')]
    raw = struct.pack('>143I', *bound_blob(*payload(obj, NAME), {**symbols, '.rodata': POOL}))
    for addr, length in ((ENTRY, 572), (0x15055E50, 768)):
        off = elf_slot_offset(elf, addr, length)
        pos = addr - 0x15000000 + 0x2D4B0
        assert elf[off:off+length] == rom[pos:pos+length]
        if addr == ENTRY:
            assert raw == elf[off:off+length]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert tuple(i for i in range(0, len(rom), 4) if struct.unpack_from('>I', rom, i)[0] == jal) == SITES
    run_guest(rom, raw, constants)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src', GAME / 'retail_word_patches.us.csv')
