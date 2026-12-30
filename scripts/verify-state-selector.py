"""Verify the state selector, its two callers and the adjacent constant pool."""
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
from tools.pad_generated_object import parse_object
from tools.tests import game_particle_ring_tick_150b40e8_guest as guest

GAME = ROOT / 'conker'
ENTRY = 0x150829D8
NAME = 'func_150829D8'
POOL = 0x8009CC30
STATE = 0x800BE9F0
CLEAR = {0, 10, 14, 18, 19, 25, 27, 44, 60, 61, 66, 67, 68}


def vectors():
    for state in (-2147483648, -1, *range(71), 2147483647):
        for gate in (-1, 0, 1):
            for flags in (0, 0xFFFFFFFF, 0xA5A55A5A):
                result = (flags & 0xF7FFFFFD) | 4
                if gate == 0 and state not in CLEAR:
                    result |= 2
                yield state, gate, flags, result


def run_guest(rom, raw, table):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    actor, attached, sp = 0x20000, 0x21000, 0x30000
    for addr in (actor, sp, 0x9C000, 0xBE000, ENTRY & ~4095, 0x150A1000):
        cpu.mem_map(addr, 8192)
    cpu.mem_write((POOL + 16) & 0x1FFFFFFF, table)
    cpu.mem_write(ENTRY, raw)
    callers = (0x15083048, 0x150A1290)
    for pc in callers:
        offset = pc - 0x15000000 + 0x2D4B0
        cpu.mem_write(pc, rom[offset:offset+12])
    count = 0
    for state, gate, flags, result in vectors():
        for pc in (ENTRY, *callers):
            end = pc + (108 if pc == ENTRY else 12)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, end)
            cpu.reg_write(reg.UC_MIPS_REG_A0, actor if pc == ENTRY else 0)
            cpu.reg_write(reg.UC_MIPS_REG_S0, actor)
            cpu.reg_write(reg.UC_MIPS_REG_S1, actor)
            cpu.reg_write(reg.UC_MIPS_REG_T9, 0xCAFE)
            cpu.reg_write(reg.UC_MIPS_REG_T1, 0xBEEF)
            cpu.mem_write(STATE & 0x1FFFFFFF, struct.pack('>i', state))
            cpu.mem_write(attached + 0x56, bytes([gate & 255]))
            cpu.mem_write(sp + 0xBE, bytes(2))
            expected = bytearray(b'x'*0x320)
            struct.pack_into('>I', expected, 0x31C, attached if gate >= 0 else 0)
            struct.pack_into('>I', expected, 0xF8, flags)
            cpu.mem_write(actor, bytes(expected))
            cpu.emu_start(pc, end, count=64)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            if pc == callers[0]:
                struct.pack_into('>H', expected, 0xB2, 0xCAFE)
            if pc == callers[1]:
                assert cpu.mem_read(sp + 0xBE, 2) == bytes.fromhex('beef')
            struct.pack_into('>I', expected, 0xF8, result)
            assert cpu.mem_read(actor, len(expected)) == expected
            count += 1
    print('guest', count, flush=True)


def native(tmp, source):
    start = source.index('void func_150829D8(')
    body = source[start:source.index('\n}', start)+2]
    rows = [f'{{{state}, {gate}, {flags}U, {result}U}}' for state, gate, flags, result in vectors()]
    program = """#include <ultra64.h>
static s32 D_800BE9F0;
struct Row { s32 state, gate; u32 flags, result; };
static const struct Row rows[] = {
""" + ',\n'.join(rows) + """
};
BODY
void _start(void) {
    int error = 0;
    u32 words[200];
    u8 attached[0x58];
    u8 *actor = (u8 *)words;
    for (unsigned i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        D_800BE9F0 = rows[i].state;
        attached[0x56] = rows[i].gate;
        *(u8 **)(actor + 0x31C) = rows[i].gate < 0 ? NULL : attached;
        words[0xF8 / 4] = rows[i].flags;
        func_150829D8(actor);
        if (words[0xF8 / 4] != rows[i].result) error = 1;
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path, exe = tmp / 'native.c', tmp / 'native'
    for opt, variant, result in [('-O0', body, 0), ('-O2', body, 0), ('-O3', body, 0),
                                 ('-O2', body.replace('case 68:', 'case 69:'), 1),
                                 ('-O2', body.replace('0xF7FFFFFD', '0xFFFFFFFD'), 1),
                                 ('-O2', body.replace('[0x56] == 0', '[0x56] != 0'), 1)]:
        path.write_text(program.replace('BODY', variant))
        subprocess.run([*native_command(opt), '-fno-strict-aliasing', path, '-o', exe], cwd=ROOT, check=True)
        assert subprocess.run([exe], timeout=10).returncode == result
    print('native passed')


def setup_cases():
    masks = (0x3A, 0x38, 0x1A, 0x18, 0x36, 0x34, 0x16, 0x14,
             0x2E, 0x2C, 0x0E, 0x0C, 0x0A, 0x0A, 0x14, 0x14)
    for mode in (*range(256), 256, 0x1000000D, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF):
        for flags in (0, 2, 0x80000000, 0x123456E1, 0xFFFFFFFF):
            expected = flags | 2 if mode in (9, 15) else flags
            if 17 <= mode <= 32:
                expected = masks[mode - 17]
            yield mode, flags, expected, {13: 118, 14: 120, 15: 119}.get(mode, 0)


def replay_setup(code, table, rom, elf):
    actor, child, stack, provider = 0x20000, 0x21000, 0x30000, 0x40000
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for addr in (actor, stack, provider, 0x9C000, 0x15083000, 0x151E8000):
        cpu.mem_map(addr, 8192)
    cpu.mem_write(0x9CD54, table)
    cpu.mem_write(0x15083384, code)
    cpu.mem_write(0x15083568, bytes.fromhex('03E0000800000000'))
    calls = []

    def animation(machine, pc, size, data):
        calls.append(tuple(machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)))

    from unicorn import UC_HOOK_CODE
    cpu.hook_add(UC_HOOK_CODE, animation, begin=0x15083568, end=0x15083568)
    count = 0
    for entry, offset in ((0x15083060, 0xB0510), (0x151E81AC, 0x21565C)):
        pos = elf_slot_offset(elf, entry, 12)
        assert elf[pos:pos+12] == rom[offset:offset+12]
        cpu.mem_write(entry, rom[offset:offset+12])
        for mode, flags, expected, animation_id in setup_cases():
            if entry == 0x151E81AC and mode > 255:
                continue
            for link in (0, child, actor, actor - 0x11C):
                calls.clear()
                memory = bytearray([0xA5] * 0x1200)
                struct.pack_into('>I', memory, 0x94, flags)
                struct.pack_into('>I', memory, 0x31C, link)
                cpu.mem_write(actor, bytes(memory))
                cpu.mem_write(provider + 6, bytes([mode & 255]))
                for r, value in ((reg.UC_MIPS_REG_SP, stack+1024), (reg.UC_MIPS_REG_A0, actor),
                                 (reg.UC_MIPS_REG_S0, actor), (reg.UC_MIPS_REG_V0, mode),
                                 (reg.UC_MIPS_REG_T0, provider)):
                    cpu.reg_write(r, value)
                cpu.emu_start(entry, entry+12, count=150)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == entry+12
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack+1024
                assert calls == ([(actor, animation_id, 0, 0)] if animation_id else [])
                struct.pack_into('>I', memory, 0x94, expected)
                if mode in (37, 38) and link:
                    memory[link + 0x1B2 - actor] = 1
                assert cpu.mem_read(actor, len(memory)) == memory
                count += 1
    print('Setup caller executions', count)


def native_setup(tmp, source):
    rows = ',\n'.join(f'{{{m}U,{f}U,{e}U,{a}}}' for m, f, e, a in setup_cases())
    harness = """
static struct127 actor;
static u32 child[112];
static unsigned calls, error, animation;
u8 *func_15083568(u8 *object, s32 id, f32 scale, s32 mode) {
    if (object != (u8 *)&actor || id != (s32)animation || scale != 0 || mode) error = 1;
    calls++;
    return 0;
}
static const struct { u32 mode, flags, expected, animation; } cases[] = {
""" + rows + """
};
void _start(void) {
    for (unsigned i = 0; i < sizeof(cases)/sizeof(cases[0]); i++) {
        for (unsigned linked = 0; linked <= 1; linked++) {
            calls = 0;
            animation = cases[i].animation;
            actor.unk94 = cases[i].flags;
            actor.unk31C = linked ? (struct126 *)child : 0;
            ((u8 *)&child)[0x1B2] = 0;
            func_15083384(&actor, (s32)cases[i].mode);
            if ((u32)actor.unk94 != cases[i].expected || calls != !!animation ||
                ((u8 *)&child)[0x1B2] != (linked && (cases[i].mode == 37 || cases[i].mode == 38)))
                error = 1;
        }
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path, exe = tmp / 'setup.c', tmp / 'setup'
    for opt, body, result in [('-O0', source, 0), ('-O2', source, 0), ('-O3', source, 0),
                              ('-O2', source.replace('0x76;', '0x75;'), 1),
                              ('-O2', source.replace('s32 setupId', 'u8 setupId'), 1)]:
        path.write_text(body + harness)
        subprocess.run([*native_command(opt), path, '-o', exe], cwd=ROOT, check=True)
        assert subprocess.run([exe], timeout=10).returncode == result
    print('Native setup cases per profile', 2 * len(list(setup_cases())))


def verify_setup_mode(tmp, sources, rows, symbols, data, base, rom, elf, fitted):
    name, entry = 'func_15083384', 0x15083384
    assert symbols[name] == entry and symbols['jtbl_8009CD54'] == POOL + 0x124
    assert not any(row[1] == name for row in rows)
    source = (sources / 'object_setup_mode.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, name)
    code, refs = guest.payload(obj, name)
    assert len(code) == 484 and len(refs) == 3
    assert refs[0x20] == [('R_MIPS_HI16', '.rodata')]
    assert refs[0x28] == [('R_MIPS_LO16', '.rodata')]
    assert code[0x28:0x2C] == bytes.fromhex('8C2F0000')
    from verify_ido_slots import bind_literal_base
    sites = bind_literal_base(refs, 'jtbl_8009CD54')
    assert (code, sites) == guest.payload(fitted, name)
    raw = struct.pack('>121I', *guest.bound_blob(code, sites, symbols))
    assert raw == rom[0xB0834:0xB0834+484]
    parts = sections(obj)
    offsets = struct.unpack_from('>30I', parts['.rodata'][1])
    assert parse_object(obj)[1][name]['value'] == 0
    assert all(pos < len(code) and pos % 4 == 0 for pos in offsets)
    table = struct.pack('>30I', *(entry + pos for pos in offsets))
    assert table == data[POOL-base+0x124:POOL-base+0x19C] == rom[0x241814:0x24188C]
    replay_setup(raw, table, rom, elf)
    native_setup(tmp, source)


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
        binding, = [r for r in rows if r[1] == 'func_15081E78' and int(r[2], 0) == 0x70]
        assert binding[3:7] == ['0x8C290124', '0x8C290000', 'R_MIPS_LO16:.rodata',
                                'R_MIPS_LO16:jtbl_8009CBE4_game']
    source = (sources / 'generated_AEB40.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    pool = sections(obj)['.rodata'][1]
    base, data = sections(path)['.game_data']
    assert pool[:16] == data[POOL-base:POOL-base+16] == bytes.fromhex('48ce4c8049ce4c804ae6ca08469c4000')
    assert symbols[NAME] == ENTRY and symbols['D_8009CC30'] == POOL
    symbols['.rodata'] = POOL
    verify_setup_mode(tmp, sources, rows, symbols, data, base, rom, elf,
                      GAME / 'build/src/game/generated_AEB40.c.o')
    raw = struct.pack('>27I', *guest.bound_blob(*guest.payload(obj, NAME), symbols))
    _, functions, _ = parse_object(obj)
    impact, refs = guest.payload(obj, 'func_15081E78')
    assert refs[0x70] == [('R_MIPS_LO16', '.rodata')]
    assert impact[0x70:0x74] == bytes.fromhex('8c290124')
    spawn, refs = guest.payload(obj, 'func_150825C0')
    for i, offset in enumerate((0x114, 0x128, 0x130, 0x2E8)):
        assert refs[offset] == [('R_MIPS_LO16', '.rodata')]
        assert struct.unpack_from('>I', spawn, offset)[0] == 0xC42C0000 + 4*i
    start = functions[NAME]['value']
    table = b''.join(struct.pack('>I', ENTRY + x - start) for x in struct.unpack_from('>69I', pool, 16))
    assert table == data[POOL-base+16:POOL-base+0x124]
    for addr, length in ((ENTRY, 108), (0x15081E78, 1864), (0x150825C0, 924), (0x15083384, 484)):
        off = elf_slot_offset(elf, addr, length)
        pos = addr - 0x15000000 + 0x2D4B0
        assert elf[off:off+length] == rom[pos:pos+length]
        if addr == ENTRY:
            assert raw == elf[off:off+length]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert [i for i in range(0, len(rom), 4) if struct.unpack_from('>I', rom, i)[0] == jal] == [
        0xB04FC, 0xCE744]
    run_guest(rom, raw, table)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
