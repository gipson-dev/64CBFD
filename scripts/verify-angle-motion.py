"""Check the raw and fitted angle updater against the retail dispatch and native cases."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

import unicorn
from verify_angle_table import check, ENTRY, TABLE, ROOT
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_angle_motion_match import AngleMotionTests, cases, ACTOR, SOUND
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_142560.c.o'
NAME = 'func_1511E780'


def guest(raw, obj, ledger):
    check(raw)
    code, refs = payload(raw, NAME)
    installed, bindings = payload(obj, NAME)
    translated = {i: [(kind, TABLE if name == '.rodata' else name) for kind, name in rows]
                  for i, rows in refs.items()}
    assert len(refs) == 29 and list(translated.items()) == list(bindings.items())
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    changes = [i for i in range(0, 1232, 4) if code[i:i+4] != installed[i:i+4]]
    assert changes == [252, 280, 284, 292, 340, 356] == [int(r['offset'], 0) for r in rows]
    for i, row in zip(changes, rows):
        assert code[i:i+4] == bytes.fromhex(row['expected'][2:])
        assert installed[i:i+4] == bytes.fromhex(row['replacement'][2:])
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    assert symbols[TABLE] == 0x800A331C
    pos = elf_slot_offset(elf, ENTRY, 1232)
    retail = elf[pos:pos+1232]
    assert struct.pack('>308I', *bound_blob(installed, bindings, symbols)) == retail
    direct = struct.pack('>308I', *bound_blob(code, translated, symbols))
    AngleMotionTests().test_motion()
    # Replay the identical retail oracle with only the six register choices changed.
    writes = []

    original_write = unicorn.Uc.mem_write

    def write(machine, address, data):
        if address == ENTRY:
            assert data == retail
            data = direct
            writes.append(address)
        return original_write(machine, address, data)

    with patch.object(unicorn.Uc, 'mem_write', write):
        AngleMotionTests().test_motion()
    assert writes == [ENTRY]


HARNESS = r"""
s32 D_800BE9E4;
AngleSpringSound151172D8 D_80089260[2];
f32 D_800A3354=.01f,D_800A3358=.04f,D_800A335C=12.566370614f,D_800A3360=12.566370614f;
f32 D_800A3364=.01f,D_800A3368=.04f;
f64 D_800A3370=180.0;
static AngleMotion1511E780 actor;
static int rng, count;
static u32 logWords[16];
static void logWord(u32 x) { if(count>=16)__builtin_trap(); logWords[count++]=x; }
f32 sinf(f32 v) {
    union { f32 f; u32 u; } bits;
    bits.f=v; logWord(0x15047D64); logWord(bits.u); return .5f;
}
s32 func_150ADA20(void) { logWord(0x150ADA20); return rng; }
void func_15114D24(void *p,s32 id,s32 volume,s16 a,s16 b,s32 c) {
    if(p!=&actor)__builtin_trap();
    logWord(0x15114D24); logWord(id); logWord(volume); logWord(a); logWord(b); logWord(c);
}
static int run(void) {
    int i,j;
    for(i=0;i<1536;i++) {
        const u32 *r = data[i];
        D_800BE9E4=r[0];rng=r[1];
        D_80089260[1].soundIds[0]=r[2];D_80089260[1].soundIds[1]=r[3];
        __builtin_memcpy(&actor,r+4,136);
        count=0;
        func_1511E780(&actor);
        if((u32)count!=r[72])return 1;
        for(j=0;j<count;j++)if(logWords[j]!=r[73+j])return 2;
        for(j=0;j<136;j++)if(((u8*)&actor)[j]!=((const u8*)(r+38))[j])return 3;
    }
    return 0;
}
"""


def native(tmp, source):
    rows = []
    for ticks, rng, ids, initial, expected, calls in cases():
        trace = []
        for call in calls:
            if call[0] == SOUND:
                assert call[1] == ACTOR
                call = (SOUND, *call[2:])
            trace.extend(call)
        assert len(trace) <= 16
        row = [ticks, rng, *ids, *struct.unpack('>68I', initial + expected), len(trace), *trace]
        # The flag byte at 0x73 stays at its byte offset on the native host.
        for index in (4 + 28, 38 + 28):
            row[index] = int.from_bytes(row[index].to_bytes(4, 'big'), 'little')
        rows.append('{' + ','.join(map(str, row)) + '}')
    assert len(rows) == 1536
    fixture = 'static const u32 data[1536][89] = {\n' + ',\n'.join(rows) + '};\n'
    test = tmp / 'motion.c'
    test.write_text(source.read_text() + '\n' + fixture + HARNESS + START)
    for opt in ('-O0', '-O2'):
        exe = tmp / 'motion'
        subprocess.run(native_command(opt) + ['-mstackrealign', test, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        output = OWNER + '.angle_motion.compact'
        plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
        line, = [l for l in plan.splitlines() if f' -o {output} ' in l]
        args, = [shlex.split(p) for p in line.split(' && ') if f' -o {output} ' in p]
        raw = tmp / 'angle.o'
        subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
        guest(raw, GAME / OWNER, GAME / 'retail_word_patches.us.csv')
        native(tmp, GAME / args[-1])
        print('14 switch entries and 1536 cases each for raw, fitted, native O0 and O2 passed')
