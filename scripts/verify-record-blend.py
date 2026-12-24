"""Check the record-based vertex colour dispatch against the retail slots."""
from pathlib import Path
import csv
import struct
import sys
import tempfile
import itertools
import subprocess

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests.game_record_parameter_150a2940_oracle import FactoryOracle, Case, STACK, wr, u32
from tools.tests.test_game_character_effect_pair import WindowCode, WindowBoundary
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests import game_particle_ring_tick_150b40e8_guest as guest

GAME = ROOT / 'conker'


ENTRY, LOOKUP, BLEND, BASE = 0x15173C90, 0x151149AC, 0x151739B0, 0x800DBEF4


class Dispatch(FactoryOracle):
    def record_call(self, target):
        assert target in (ENTRY, LOOKUP, BLEND)
        args = tuple(map(u32, self.arguments({ENTRY: 3, LOOKUP: 1, BLEND: 5}[target])))
        self.calls.append((target, args))

    def hook(self, target):
        if target == LOOKUP:
            self.put(BASE, self.pool, 4)
        for reg in (1, 2, 3, *range(4, 16), 24, 25):
            self.r[reg] = 0xA5000000 + reg
        self.r[2] = self.record if target == LOOKUP else 0


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        guarded = {row[1] for row in csv.reader(stream)}

    def compile_slot(unit, name, count):
        assert name not in guarded
        source = (sources / ('generated_' + unit + '.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, name)
        address = int(name[5:], 16)
        assert symbols[name] == address
        start = address - 0x15000000 + 0x2D4B0
        off = elf_slot_offset(elf, address, count * 4)
        raw = list(guest.bound_blob(*guest.payload(obj, name), symbols))
        assert len(raw) == 27
        linked = list(struct.unpack_from(f'>{count}I', elf, off))
        retail = list(struct.unpack_from(f'>{count}I', rom, start))
        assert raw == linked == retail
        return source, obj, raw, linked, retail

    source, _, raw, linked, retail = compile_slot('1A0E60', 'func_15173C90', 27)
    assert struct.unpack_from('>I', rom, 0x1A11AC)[0] == 0
    assert symbols['D_800DBEF4'] == BASE
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert [i for i in range(0, len(rom), 4) if struct.unpack_from('>I', rom, i)[0] == jal] == [
        0xCC0CC, 0x1463B8]
    assert struct.unpack_from('>4I', rom, 0xCC0C4) == (0x8E040008, 0x8E05000C, jal, 0x90E60072)
    assert struct.unpack_from('>4I', rom, 0x1463B0) == (0x02002025, 0x2825, jal, 0x240600F8)
    connected = dict(zip(range(ENTRY, ENTRY + 108, 4), raw))
    for offset in (0xCC0C4, 0x1463B0):
        pc = offset - 0x2D4B0 + 0x15000000
        window = struct.unpack_from('>5I', rom, offset)
        for found in (False, True):
            memory = {STACK + i: 0 for i in range(-64, 48)}
            wr(memory, BASE, 0x30000)
            wr(memory, 0x50008, 0xFFFFFFFF)
            wr(memory, 0x5000C, 0x87654321)
            wr(memory, 0x60072, 0xFA, 1)
            wr(memory, 0x40054, 0x8003, 2)
            m = Dispatch(window, memory, Case(), entry=pc, arguments=(0, 0, 0, 0x60000),
                         connected=connected, s=symbols)
            m.r[16] = 0x50000
            m.pool, m.record = 0x40000, 0x40000 if found else 0
            m.code = WindowCode(m.code, m)
            m.code.ends = (pc + 16,)
            try:
                m.run()
            except WindowBoundary:
                pass
            else:
                raise AssertionError('Caller failed to resume')
            args = (0xFFFFFFFF, 0x87654321, 0xFA) if offset == 0xCC0C4 else (0x50000, 0, 248)
            expected = [(ENTRY, args), (LOOKUP, (args[2],))]
            if found:
                expected.append((BLEND, (3, 1, *args[:2], 0)))
            assert m.calls == expected and m.r[29] == STACK
    seen = set()
    cases = itertools.product((0, 8), (None, 0, 1, 9), (0, 0x7FFF, 0x8000, 0xFFFF),
                              (0x100, 0xFF, 0x12340001, 248))
    for count, (phase, index, flags, key) in enumerate(cases, 1):
        args = (0x80000000 + count, 0xFEDCBA98, key)
        initial = {STACK + i: 0xAA for i in range(-64, 48)}
        pool = 0x40000
        record = 0 if index is None else pool + index * 160
        wr(initial, BASE, 0x30000)
        calls = [(LOOKUP, (key & 255,))]
        if record:
            wr(initial, record + 0x54, flags, 2)
            calls.append((BLEND, (flags & 0x7FFF, 1, *args[:2], index)))
        machine = Dispatch(raw, initial, Case(phase=phase), entry=ENTRY, arguments=args, s=symbols)
        machine.record, machine.pool = record, pool
        machine.run()
        assert machine.calls == calls and machine.r[29] == STACK + phase
        seen.update(machine.visits)
    assert set(range(ENTRY, ENTRY + 108, 4)) <= seen
    print('guest', count, flush=True)
    start = source.index('void func_15173C90(')
    body = source[start:source.index('\n}', start) + 2]
    native(tmp, body)


def native(tmp, body):
    prefix = """#include <ultra64.h>
static u16 records[10][80];
static u8 *D_800DBEF4;
static s32 key, slot, calls, error;
static u8 *func_151149AC(u8 id) {
    if (id != (u8)key) error = 1;
    D_800DBEF4 = (u8 *)&records;
    return slot < 0 ? NULL : (u8 *)&records[slot];
}
static void func_151739B0(s32 flags, s32 mode, s32 weight, s32 selector, s32 index) {
    calls++;
    if (slot < 0 || flags != (records[slot][42] & 0x7FFF) || mode != 1 ||
        weight != -123456 || selector != 0x7FFFFFFF || index != slot) error = 1;
}
"""
    suffix = """
void _start(void) {
    for (slot = -1; slot < 10; slot++) {
        for (key = 256; key < 512; key++) {
            D_800DBEF4 = NULL;
            calls = 0;
            if (slot >= 0) records[slot][42] = (u16)(key * 257);
            func_15173C90(-123456, 0x7FFFFFFF, key);
            if (calls != (slot >= 0) || !D_800DBEF4) error = 1;
        }
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path = tmp / 'native.c'
    exe = tmp / 'native'
    variants = [('-O0', body), ('-O2', body), ('-O3', body),
                         ('-O2', body.replace('~0x8000', '0xFFFF')),
                         ('-O2', body.replace('0xA0', '0x80')),
                         ('-O2', body.replace('1, weight, selector', '1, selector, weight'))]
    assert len(set(v for _, v in variants)) == 4
    for opt, variant in variants:
        path.write_text(prefix + variant + suffix)
        subprocess.run([*native_command(opt), '-mstackrealign', path, '-o', exe], cwd=ROOT, check=True)
        assert subprocess.run([exe], timeout=20).returncode == int(variant != body)
    print('native passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
