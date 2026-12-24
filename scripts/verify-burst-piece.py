"""Check the burst factory and caller with signed halfword coordinates."""
import csv
import shutil
import subprocess
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
NAME = 'func_1517A644'
ENTRY = 0x1517A644
CALLER = 0x1517AA20


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = (sources / 'generated_1A7260.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    from tools.tests import game_burst_piece_1517a644_oracle as oracle
    from tools.tests import game_burst_piece_1517a644_caller as caller
    from tools.tests import game_burst_piece_1517a644_native as native

    def streams(addr, count):
        name = f'func_{addr:08X}'
        pos = addr - 0x15000000 + 0x2D4B0
        offset = elf_slot_offset(elf, addr, count*4)
        retail = list(struct.unpack_from(f'>{count}I', rom, pos))
        compiled = list(bound_blob(*payload(obj, name), symbols))
        linked = list(struct.unpack_from(f'>{count}I', elf, offset))
        assert retail == compiled == linked
        return retail, compiled, linked

    programs = streams(ENTRY, 130)
    assert programs[1][58] == 0x87AD0072
    burst = streams(CALLER, 87)[1]
    assert burst[69] == 0x0D45E991
    for word, expected in ((ENTRY, []), (burst[69], [0x1A7FE4])):
        assert [4*i for i, (w,) in enumerate(struct.iter_unpack('>I', rom)) if w == word] == expected
    values = oracle.constants(ROOT)
    shutil.copyfile(obj, tmp / 'selected.o')
    with patch.object(oracle, 'load', return_value=(ROOT, tmp, values, programs)):
        oracle.main()
        caller.main()
    for z, pattern in ((-32768, 0), (32767, 1), (0x7FFFFFFF, 1), (-0x80000000, 0)):
        case = oracle.Case(size=oracle.bits(16.), z=z, outcome=1, pattern=pattern)
        initial = oracle.fixture(case, values)
        expected, calls, observations = caller.reference(initial, case, 2)
        machine = caller.Coupled(burst, initial, case, 2, programs[1])
        machine.run()
        assert oracle.public(machine.memory) == oracle.public(expected)
        assert machine.calls == calls and machine.observed == observations

    # Adapt the historical SDK harness to the current field name and callback type.
    start = source.index('void func_1517A644(')
    body = source[start:source.index('\n}', start)+2]
    assert 's16 y, s16 z)' in body
    (tmp / 'selected.c').write_text(source)
    command = native.native_command

    def native_command(opt):
        if opt == '-O0':
            harness = tmp / 'native.c'
            text = harness.read_text()
            for old, new in [('retainedB2', 'retireNibbles'),
                             ('(f32,u8,s16,s16,s32)', '(f32,u8,s16,s16,s16)'),
                             ('(s32)current->z', '(s16)current->z')]:
                assert text.count(old) == 1
                text = text.replace(old, new)
            harness.write_text(text)
        return command(opt) + ['-Werror=incompatible-pointer-types']

    with (patch.object(oracle.source, 'BUILD', tmp),
          patch.object(oracle.source, 'SELECTED', body),
          patch.object(native, 'native_command', native_command)):
        native.main()
    # Exercise both current C bodies together at the signed coordinate boundaries.
    prefix = source[:source.index('} SettleFade1517A84C;')+len('} SettleFade1517A84C;')]
    start = source.index('void func_1517AA20(')
    emit = source[start:source.index('\n}', start)+2]
    test = tmp / 'pair.c'
    test.write_text(prefix + '\n' + body + '\n' + emit + """
static SettleFade1517A84C storage;
static int sample, draws, queries, expected, bad;
f32 D_800A7224 = 0.125f, D_800A7228 = 0.25f;
s32 func_150ADA20(void) { draws++; return sample; }
void *func_15167A68(s32 a,s32 b,s32 c,s32 d,u8 e,u8 f) { return &storage; }
void func_1510E82C(s32 a,s32 b,f32 *out,s32 d,s32 e,s32 f,f32 x,f32 y,
                   f32 z,f32 height,u16 flags,s32 last) {
    queries++;
    if (z != (f32)expected) bad = 1;
    *out = 0;
}
static int run(void) {
    int rows[][3] = {{-32768,0,32736},{32767,-1,-32738},
                     {2147483647,-1,30},{-2147483647-1,0,-32}};
    int i;
    for (i=0; i<4; i++) {
        draws = queries = 0;
        sample = rows[i][1];
        expected = rows[i][2];
        func_1517AA20(16.0f, 0, 0, rows[i][0], 2);
        if (storage.z != expected || draws != 18 || queries != 2) return 1;
    }
    return bad;
}
""" + native.START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)'))
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'pair'
        subprocess.run(command(opt) + ['-o', str(exe), str(test)], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print('Four coordinate wrap cases passed in the guest and each native caller build.')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
