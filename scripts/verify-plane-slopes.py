"""Verify the triangle slope solver, its complete direction caller and four call windows."""
import csv
import hashlib
import json
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / 'conker'
NAME = 'func_1510E388'
OWNER = 'build/src/game/generated_13AE20.c.o'


def native(tmp, live, rows):
    begin = live.index('s32 ' + NAME + '(void *indirectVertices')
    body = live[begin:live.index('\n}', begin)+2]
    header = '#include <ultra64.h>\n'
    fixture = r"""
typedef union { f32 value; u32 bits; } Output;
static const struct Test {s16 xyz[9]; int style, alias, ok; u32 x,z;} tests[] = {
ROWS
};
static int run(void) {
    for (unsigned i=0; i<sizeof(tests)/sizeof(*tests); ++i) {
        const struct Test *t=&tests[i];
        s16 xyz[9], zero[3]={0};
        for (int j=0;j<9;j++) xyz[j]=t->xyz[j];
        s16 *table[]={xyz,xyz+3,xyz+6};
        if(t->style==3) table[0]=table[1]=table[2]=zero;
        Output x={42.0f},z={-42.0f};
        int ok=func_1510E388(t->style&2 ? table : NULL,t->style&1 ? xyz : NULL,
                             &x.value,t->alias ? &x.value : &z.value);
        if(ok!=t->ok || x.bits!=t->x || (!t->alias && z.bits!=t->z)) return 11;
    }
    return 0;
}
void _start(void) {
    int result=run();
    __asm__ volatile("int $0x80" :: "a"(1), "b"(result) : "memory");
    __builtin_unreachable();
}
""".replace('ROWS', ',\n'.join(rows))
    src, exe = tmp / 'native.c', tmp / 'native'
    for old, new in [('', ''), ('right - left', 'left - right'),
                     ('vertices[last][1]', 'vertices[last][0]'),
                     ('next * 6', 'next * 4'), ('*second = result;', '*second = 0.0f;')]:
        if old:
            assert body.count(old) == 1
        src.write_text(header + body.replace(old, new) + fixture)
        for opt in (['-O2'] if old else ['-O0', '-O2', '-O3']):
            subprocess.run([*native_command(opt), '-fstrict-aliasing', '-mstackrealign',
                            '-o', exe, src], cwd=ROOT, check=True)
            status = subprocess.run([exe], timeout=30).returncode
            assert status == (11 if old else 0), (old, opt, status)
    print(len(rows), 'native cases per profile, four controls rejected', flush=True)


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {OWNER}.compact ' in line]
    raw = tmp / 'candidate-v9-owner.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    fitted = tmp / 'selected-v15-generated.o'
    shutil.copyfile(GAME / OWNER, fitted)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def capture(addr, size, name):
        offset = addr - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, addr, size)
        data = rom[offset:offset+size]
        assert len(data) == size and data == elf[at:at+size]
        (tmp / name).write_bytes(data)
        return data

    target = capture(0x1510E388, 684, 'original-target.bin')
    assert payload(raw, NAME) == payload(fitted, NAME) == (target, {})
    # The archived models import symbol tables from two private directories.
    # Supply the current ELF in a temporary tree without altering those archives.
    manifest = ROOT / 'tools/experiments/game_plane_slope_solver_1510e388_match_manifest.json'
    for path in (json.loads(manifest.read_bytes())['build'],
                 'conker/build/game-next-function-1519d030-n328-private'):
        base = tmp / path / 'baseline'
        assert tmp in base.resolve().parents
        dest = base / 'conker/build/conker.us.elf'
        dest.parent.mkdir(parents=True)
        dest.symlink_to(GAME / 'build/conker.us.elf')
        (base / 'fingerprints.json').write_text(json.dumps({
            'inputs': {'conker/build/conker.us.elf': hashlib.sha256(elf).hexdigest()}}))
    env = {'CBFD_CONSUMER_ROOT': str(tmp), 'CBFD_PLANE_SLOPE_SOLVER_1510E388_OUT': str(tmp)}
    with patch.dict(os.environ, env):
        from tools.tests import game_plane_slope_solver_1510e388_match_callers as model
    capture(model.PARENT, 172, 'original-parent-v20.bin')
    for entry, end, _, _ in model.WINDOWS:
        capture(entry, end-entry, f'original-window-v20-{entry:08X}.bin')
    streams = model.roots()
    assert streams[0] == streams[1] == streams[2]
    print('171 direct words and all five US call sites verified', flush=True)
    rows = []
    for n, case in enumerate(model.cases(), 1):
        memory = model.fixture(case)
        expected, first, second = model.reference(memory, case)
        result = model.Machine(streams[1], memory, case).run()
        assert model.wire(result.memory, case) == model.wire(expected, case)
        assert not result.calls and result.r[2] in (0, 1)
        assert all(result.r[j] == result.entry_registers[j] for j in model.SAVED)
        assert result.f[20:] == result.entry_FPRs[20:]
        if case.phase == 0 and case.alias in (0, 1) and case.layout == 0:
            coords = ','.join(str(x) for point in case.vertices for x in point)
            rows.append(f'{{{{{coords}}},{case.style},{case.alias},{result.r[2]},{first}u,{second}u}}')
    print(n, 'guest cases', flush=True)
    native(tmp, (GAME / cmd[-1]).read_text(), rows)
    with patch.object(model, 'roots', lambda: streams):
        print(model.windows(), flush=True)
        print(model.full_parent(), flush=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
