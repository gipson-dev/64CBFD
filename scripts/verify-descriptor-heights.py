"""Verify signed descriptor heights through dispatch table slot three."""
from pathlib import Path
import csv
import itertools
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_owner_float_payload_oracle import FactoryOracle, Case, STACK
from tools.tests.test_game_point_transform_match import put
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
FN = 'func_150AF2E0'
ENTRY, PARENT, PROVIDER = 0x150AF2E0, 0x1515F270, 0x151CF898
OWNER, DESC, TABLE = 0x30000, 0x50000, 0x8008B090


class Machine(FactoryOracle):
    def record_call(self, target):
        count = {ENTRY: 2, PROVIDER: 3}[target]
        self.calls.append((target, tuple(self.arguments(count))))

    def hook(self, target):
        assert target == PROVIDER
        for i in range(4):
            self.put(self.r[29] + 4*i, 0xDEADBEEF, 4)
        for i in (*range(1, 16), 24, 25):
            self.r[i] = 0xA5A5A5A5
        self.f[:20] = [0xA5A5A5A5] * 20


def guest(raw, parent, provider):
    def bits(n):
        return struct.unpack('>I', struct.pack('>f', n))[0]

    seen = set()
    samples = (-32768, -32767, -1, 0, 1, 32766, 32767)
    count = 0
    for lower, delta, phase, index, connect in itertools.product(samples, samples, (0, 8), (-1, 3, 12), (False, True)):
        memory = {STACK+i: 0xA5 for i in range(-256, 64)}
        put(memory, DESC+24, index)
        put(memory, TABLE+12, ENTRY)
        put(memory, DESC+2, lower, 2)
        put(memory, DESC+8, delta, 2)
        put(memory, OWNER+0x318, 0)
        code = {ENTRY+4*i: w for i, w in enumerate(raw)}
        if connect:
            code.update({PROVIDER+4*i: w for i, w in enumerate(provider)})
        m = Machine(parent, memory, Case(phase=phase), entry=PARENT, s={}, arguments=(OWNER, DESC), connected=code)
        before, fp = m.r[:], m.f[:]
        m.run()
        expected = [(ENTRY, (OWNER, DESC)), (PROVIDER, (OWNER, bits(lower+delta), bits(lower)))]
        assert m.calls == (expected if index == 3 else [])
        assert all(m.r[i] == before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        assert m.f[20:] == fp[20:]
        assert all(m.memory[k] == value for k, value in memory.items() if not STACK-256 <= k < STACK+64)
        seen.update(m.visits)
        count += 1
    assert set(range(ENTRY, ENTRY+72, 4)) <= seen and PROVIDER in seen
    print(count, 'guest cases passed', flush=True)


DRIVER = r"""
static u32 owner[256], descriptor[8];
static int calls, bad, base, delta;
void func_151CF898(u8 *p, f32 height, f32 lower) {
    calls++;
    if (p != (u8 *)owner || lower != base || height != base + delta) bad = 1;
}
void func_150AF2E0(u8 *, u8 *);
void (*D_8008B090[12])() = { [3] = func_150AF2E0 };
static int run(void) {
    for (base = -32768; base <= 32767; base++) {
        for (int j = 0; j < 3; j++) {
            delta = j == 0 ? -32768 : j == 1 ? 32767 : base;
            *(s16 *)((u8 *)descriptor + 2) = base;
            *(s16 *)((u8 *)descriptor + 8) = delta;
            descriptor[6] = 3;
            calls = 0;
            func_1515F270((u8 *)owner, (u8 *)descriptor);
            if (calls != 1 || bad) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, source):
    dispatch = (GAME / 'src/game/generated_18A8F0.c').read_text()
    a, b = function_span(dispatch, 'func_1515F270')
    i, j = function_span(source, FN)
    unit, driver, exe = tmp / 'target.c', tmp / 'driver.c', tmp / 'test'
    driver.write_text('#include <ultra64.h>\nextern void (*D_8008B090[])();\n' + dispatch[a:b] + DRIVER +
                      START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)'))
    for old, new in (('', ''), ('s16', 'u16'), ('descriptor + 8', 'descriptor + 2')):
        body = source[i:j]
        assert old in body
        unit.write_text('#include <ultra64.h>\nvoid func_151CF898(u8 *, f32, f32);\n' +
                        (body.replace(old, new) if old else body))
        for opt in (('-O2',) if old else ('-O0', '-O2', '-O3')):
            flags = native_command(opt) + ['-flto', '-Werror=lto-type-mismatch', '-fno-strict-aliasing']
            subprocess.run([*flags, unit, driver, '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(bool(old))
    print('196608 native cases per profile and two controls passed')


def verify(tmp, source, guards):
    with guards.open() as stream:
        assert all(row[1] != FN for row in csv.reader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, FN)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}

    def slot(address, count):
        pos = elf_slot_offset(elf, address, count*4)
        offset = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+count*4] == rom[offset:offset+count*4]
        return list(struct.unpack_from(f'>{count}I', elf, pos))

    blob, refs = payload(obj, FN)
    assert refs == {48: [('R_MIPS_26', 'func_151CF898')]}
    raw = list(bound_blob(blob, refs, symbols))
    assert raw == slot(ENTRY, 18) and raw[6] == 0x004E7821
    for opcode in (0x08000000, 0x0C000000, 0):
        word = (opcode | ((ENTRY >> 2) & 0x3ffffff)) if opcode else ENTRY
        hits = [m.start() for m in re.finditer(re.escape(struct.pack('>I', word)), rom) if m.start() % 4 == 0]
        assert hits == ([] if opcode else [0x22FB5C])
    assert struct.unpack_from('>I', elf, elf_slot_offset(elf, TABLE+12, 4))[0] == ENTRY
    guest(raw, slot(PARENT, 18), slot(PROVIDER, 109))
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), (GAME / 'src/game/generated_DC6B0.c').read_text(),
               GAME / 'retail_word_patches.us.csv')
