"""Check the raw resource relocator, its direct caller and SDK32 behavior."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game_57FA0.c'
NAME = 'func_1502B4A8'
ENTRY = 0x1502B4A8

DRIVER = r"""
typedef int s32;
typedef unsigned int u32;
@body
static u32 raw[2*33+4];
static int run(void) {
    u32 offsets[] = {0, 1, 16, 0x7fffffff, 0x80000000, 0xfffffffe, 0xffffffff};
    u32 lengths[] = {0, 1, 0x0fffffff, 0x10000000, 0x70000000, 0x7fffffff};
    u32 *data = raw+2;
    for (int n = 1; n <= 33; ++n)
    for (int phase = 0; phase < 42; ++phase)
    for (int scan = 0; scan < 2; ++scan) {
        u32 expected[2*33+4];
        for (int i = 0; i < 70; ++i) raw[i] = expected[i] = 0xa5a5a5a5;
        for (int i = 0; i < n; ++i) {
            u32 offset = offsets[(i+phase)%7], size = lengths[(i+phase)%6];
            data[2*i] = offset;
            data[2*i+1] = size | (i+1 == n || (!scan && !i) ? 0x80000000u : 0);
            size %= 0x10000000u;
            expected[2*i+2] = size && offset != ~0u ? (u32)data + offset : 0;
            expected[2*i+3] = size;
        }
        if (func_1502B4A8(data, scan ? 0 : n) != n) return 1;
        for (int i = 0; i < 70; ++i) if (raw[i] != expected[i]) return 2;
    }
    return func_1502B4A8(data, -1) != -1;
}
"""


def native(tmp):
    text = (GAME/UNIT).read_text()
    at = text.index('s32 '+NAME+'(u32 *entries, s32 count) {')
    body = text[at:text.index('\n}', at)+2]
    path, exe = tmp/'test.c', tmp/'test'
    for old, new in [('', ''), ('0x0FFFFFFF', '0x00FFFFFF'), ('0xFFFFFFFF', '0xFFFFFFFE'),
                     ('+= base', '-= base'), ('||', '&&')]:
        assert not old or body.count(old) == 1
        path.write_text(DRIVER.replace('@body', body.replace(old, new))+START)
        for opt in (['-O2'] if old else ['-O0', '-O2', '-O3']):
            # The harness passes a word buffer viewed as two-word records.
            subprocess.run(native_command(opt)+['-fno-strict-aliasing', '-mstackrealign',
                                                path, '-o', exe], cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == (2 if old else 0)


def verify(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+NAME+'=' not in plan
    obj = tmp/'raw.o'
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 288 and not refs and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    at = elf_slot_offset(elf, ENTRY, 288)
    assert raw == elf[at:at+288] == rom[0x58958:0x58A78]
    caller = elf_slot_offset(elf, 0x1502B6BC, 0x134)
    assert elf[caller:caller+0x134] == rom[0x58B6C:0x58CA0]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert rom[0x58C48:0x58C4C] == jal
    native(tmp)
    print(NAME, '72 direct words, caller, 2773 cases per SDK32 profile, four controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
