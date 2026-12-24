"""Check the three D_800898B0 motion callbacks against US instructions and state."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import game_kinematic_integration_oracle as oracle
from tools.tests.test_game_character_effect_pair import WindowBoundary, WindowCode
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
TIMES = (0, 0x80000000, 0x3F800000, 0xBF800000, 0x3EAAAAAB, 0x42C80000,
         1, 0x007FFFFF, 0x7F7FFFFF, 0x7F800000, 0xFF800000, 0x7FC12345)
ALIASES = (-1, 0x20, 0x24, 0x28, 0x38, 0x3C, 0x40, 0x48, 0x5C)


def guest(entry, words):
    for args in itertools.product(TIMES, range(6), ALIASES, (0, 8)):
        case = oracle.Case(*args)
        initial = oracle.fixture(case)
        expected = oracle.reference(initial, case)
        machine = oracle.Oracle.__new__(oracle.Oracle)
        oracle.FactoryOracle.__init__(machine, words, initial, case, entry=entry,
                                     s=dict(D_800BE9A4=oracle.TIME), arguments=(case.record,))
        machine.run()
        assert (machine.memory, machine.r[2], machine.calls) == (expected, 1, []), args


def dispatch(rom, entry, slot, words):
    assert struct.unpack_from('>I', rom, 0x22E370 + 4 * slot)[0] == entry
    window = list(struct.unpack_from('>13I', rom, 0x15F6F4))
    connected = dict(zip(range(entry, entry + 212, 4), words))
    connected.update({0x15132278: 0, 0x1513227C: 0})

    class Caller(oracle.Oracle):
        def __init__(self, memory, case):
            oracle.FactoryOracle.__init__(self, window, memory, case, entry=0x15132244,
                                         s=dict(D_800BE9A4=oracle.TIME), connected=connected,
                                         arguments=(case.record,))

        def record_call(self, target):
            args = tuple(self.arguments(1))
            assert target == entry and args == (self.case.record,)
            self.calls.append((target, args))
            self.events.append(('CALL', target, args))

    for dt, pattern, index, flag, phase in itertools.product(
            (0, 0x3F800000, 0xBF800000, 0x7FC12345), (0, 3, 5), (0, slot), (0, 1), (0, 8)):
        case = oracle.Case(dt, pattern, -1, phase)
        initial = oracle.fixture(case)
        initial[case.record + 0x71] = index
        oracle.put(initial, 0x800898B0 + 4 * slot, entry)
        expected = oracle.reference(initial, case) if index else dict(initial)
        if index:
            expected[oracle.STACK + phase + 0x23] = flag
        calls = [(entry, (case.record,))] if index else []
        machine = Caller(initial, case)
        machine.r[16], machine.r[5] = case.record, flag
        machine.before = machine.r[:]
        machine.code = WindowCode(machine.code, machine)
        machine.code.ends = (0x15132278, 0x1513227C)
        try:
            machine.run()
        except WindowBoundary:
            pass
        else:
            raise AssertionError('Dispatcher missed the expected exit')
        assert (machine.memory, machine.r[2], machine.r[5], machine.calls) == (
            expected, int(bool(index)), flag, calls)


def native(tmp, functions):
    def snapshot(memory, case):
        return '{' + ','.join('0x%08Xu' % oracle.read(memory, case.record + i * 4)
                              for i in range(32)) + '}'

    fixtures = []
    for dt, pattern, alias in itertools.product(TIMES, range(6), ALIASES):
        case = oracle.Case(dt, pattern, alias, 0)
        initial = oracle.fixture(case)
        expected = oracle.reference(initial, case)
        fixtures.append('{0x%08Xu,%d,%s,%s}' % (
            dt, alias, snapshot(initial, case), snapshot(expected, case)))
    harness = r'''
#include <ultra64.h>
static f32 *nativeTime;
#define D_800BE9A4 (*nativeTime)
#include "game/effect_motion.h"
''' + '\n'.join(functions.values()) + '''
static s32 (*callbacks[])(u8 *) = {''' + ','.join(functions) + '''};
static const struct { u32 dt; s32 alias; u32 before[32], after[32]; } cases[] = {
''' + ',\n'.join(fixtures) + r'''
};
typedef union { f32 f; u32 u; } Bits;
static int is_nan(u32 bits) { return (bits & 0x7fffffff) > 0x7f800000; }
static int run(void) {
    union { EffectMotion motion; f32 values[32]; u32 bits[32]; } record;
    for (unsigned n = 0; n < sizeof(cases)/sizeof(cases[0]); n++) {
        for (unsigned j = 0; j < sizeof(callbacks)/sizeof(callbacks[0]); j++) {
            Bits dt = {.u = cases[n].dt};
            for (int i = 0; i < 32; i++) record.bits[i] = cases[n].before[i];
            nativeTime = cases[n].alias < 0 ? &dt.f : record.values + cases[n].alias/4;
            if (callbacks[j]((u8 *)&record.motion) != 1 || dt.u != cases[n].dt) return 1;
            for (int i = 0; i < 32; i++) {
                u32 got = record.bits[i], want = cases[n].after[i];
                int output = (i >= 8 && i <= 10) || (i >= 14 && i <= 16) || i == 18;
                if (got != want && !(output && is_nan(got) && is_nan(want))) return 2;
            }
        }
    }
    return 0;
}
''' + START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    source, exe = tmp / 'motion.c', tmp / 'motion'
    source.write_text(harness)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', source, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, len(fixtures) * len(functions), 'native cases passed')


def main(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guarded = {row['function'] for row in csv.DictReader(stream)}
    functions = {}
    for unit, targets in [('F5800', [(0x150CA07C, 7), (0x150CB008, 4)]),
                          ('F8590', [(0x150CBE88, 2)])]:
        source = (GAME / 'src/game' / f'generated_{unit}.c').read_text()
        obj, _ = compile_owner(ROOT, tmp, source, unit)
        text, symbols, refs = parse_object(obj)
        for entry, slot in targets:
            name = f'func_{entry:08X}'
            assert name not in guarded and symbols[name]['size'] == 212
            start = symbols[name]['value']
            reloc = {i-start: r for i, r in refs.items() if start <= i < start+212}
            assert reloc == {0: [('R_MIPS_HI16', 'D_800BE9A4')], 4: [('R_MIPS_LO16', 'D_800BE9A4')]}
            words = bound_blob(text[start:start+212], reloc)
            assert tuple(words) == struct.unpack_from('>53I', rom, entry - 0x15000000 + 0x2D4B0)
            guest(entry, words)
            dispatch(rom, entry, slot, words)
            functions[name] = body(source, name)
            print(name, '53 words, 1296 guest cases, 96 dispatcher cases passed')
    native(tmp, functions)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        main(Path(directory))
