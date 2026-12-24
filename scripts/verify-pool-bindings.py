"""Check complete read-only data mappings against compiler output and retail."""
import csv
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_remaining_donor_candidates import compile_owner, sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import test_game_floor_scatter_match as scatter
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / 'conker'
# Source stem, sole pool user, retail base, number of referenced words.
POOLS = (
    ('game_3BA70', 'func_1500E738', 'jtbl_800961D0_game', 16),
    ('game/generated_61D10', 'func_15036148', 'D_80097D74', 1),
    ('game/generated_157840', 'func_1512B1B8', 'D_800A3678', 1),
    ('game/generated_1B81D0', 'func_1518B2A8', 'D_800A73E0', 5),
    ('game_DBA60', 'func_150AE790', 'D_8009F774', 5),
    ('game/generated_1A6360', 'func_15179008', 'jtbl_800A71F0_game', 5),
    ('game/generated_A9260', 'func_1507C3E0', 'jtbl_8009B4A0_game', 122),
)


def verify(tmp, makefile, guards):
    image = GAME / 'build/conker.us.elf'
    elf = image.read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    base, data = sections(image)['.game_data']
    with guards.open() as stream:
        rows = list(csv.reader(stream))
    with (GAME / 'progress.csv').open() as stream:
        sizes = {r[3]: int(r[5]) for r in csv.reader(stream) if r and r[1] == "game"}
    targets = ['build/src/' + stem + '.c.o' for stem, *_ in POOLS]
    dry = subprocess.check_output(['make', '-f', makefile, '-n', '-B', *targets], cwd=GAME, text=True, stderr=subprocess.PIPE)
    for stem, name, target, count in POOLS:
        owner = Path(stem).name
        lines = [line for line in dry.splitlines() if 'tools/pad_' in line and
                 'build/src/' + stem + '.c.o.compact' in line]
        assert len(lines) == 1
        args = lines[0].split()
        assert args.count('--rodata-symbol') == 1 and args[args.index('--rodata-symbol')+1] == target
        assert not any(r[0] == owner and r[5].endswith(':.rodata') for r in rows)
        src = GAME / ('src/' + stem + '.c')
        obj, _ = compile_owner(ROOT, tmp, src.read_text(), name)
        text, functions, refs = parse_object(obj)
        start = functions[name]['value']
        size = functions[name]['size']
        offsets = []
        high = 0
        for pos, bindings in refs.items():
            for kind, symbol in bindings:
                if symbol != '.rodata':
                    continue
                assert start <= pos < start + size
                if kind == 'R_MIPS_LO16':
                    offsets.append(struct.unpack_from('>H', text, pos+2)[0])
                else:
                    assert kind == 'R_MIPS_HI16'
                    high += 1
        assert high == len(offsets)
        sec = sections(obj)
        pool = sec['.rodata'][1]
        address = symbols[name]
        if target.startswith('jtbl'):
            positions = [pos for pos, _ in struct.iter_unpack('>II', sec['.rel.rodata'][1])]
            assert sorted(positions) == list(range(0, count*4, 4))
            assert sorted(offsets) == ([0, 0x118, 0x1D4] if count == 122 else [0])
            entries = struct.unpack_from(f'>{count}I', pool)
            assert all(start <= x < start+size for x in entries)
            expected = b''.join(struct.pack('>I', x-start+address) for x in entries)
        else:
            assert sorted(offsets) == list(range(0, count*4, 4))
            expected = pool[:count*4]
        at = symbols[target] - base
        assert expected == data[at:at+count*4], name
        length = sizes[name]
        off = elf_slot_offset(elf, address, length)
        pos = address - 0x15000000 + 0x2D4B0
        assert elf[off:off+length] == rom[pos:pos+length]
        if name in ('func_1500E738', 'func_1518B2A8'):
            assert not any(r[1] == name for r in rows)
            raw = bound_blob(*payload(obj, name), {**symbols, '.rodata': symbols[target]})
            assert struct.pack(f'>{len(raw)}I', *raw) == rom[pos:pos+size]
            assert rom[pos+size:pos+length] == bytes(length-size)
        print(name, count, 'pool words verified', flush=True)

    from tools.experiments import game_view_scale_1500e738_match as view
    shutil.copyfile(GAME / 'src/game_3BA70.c', tmp / 'variant-case1_default.c')
    shutil.copyfile(GAME / 'build/src/game_3BA70.c.o', tmp / 'padded.o')
    with patch.object(view, 'OUT', tmp):
        for suffix in ('caller', 'native'):
            runpy.run_module('tools.tests.game_view_scale_1500e738_' + suffix, run_name='__main__')
    scatter.ScatterTests().test_scatter()
    native_scatter(tmp)


def native_scatter(tmp):
    src = (GAME / 'src/game/generated_1B81D0.c').read_text()
    head = src[:src.index('void func_151429E0')]
    body = src[src.index('void func_1518B264('):]
    harness = """
static int error, calls, hit, fail, repeat;
static Func1518B1D8Object output;
s32 func_150ADA20(void) { return repeat; }
f32 func_150ADA68(void) { return 0.5f; }
f32 func_151423D8(u8 angle) { return 0.0f; }
s32 func_15046C80(f32 *pos, u16 mode, f32 limit, BurstHeight *floor) {
    if (floor->height != 99999.9f || limit != -10000.0f) error = 1;
    floor->height = 77.0f;
    return hit;
}
void *func_15132A4C(void *arg, s32 a, s32 b, s32 c, u8 slot, s32 last) {
    BurstDescriptor124 *p = arg;
    if (p->field04 != 0.4f || p->field4C != -1.3f || p->resource != 4 ||
        p->field62 != (calls ? 3 : 2) || p->field00 != (calls ? 0.25f : 2.0f) ||
        slot != 31 || a != 3 || b != 255 || c != 4 || last != 0) error = 1;
    calls++;
    return fail ? NULL : &output;
}
void _start(void) {
    f32 origin[3] = {1,2,3};
    for (hit=0; hit<2; hit++) for (fail=0; fail<2; fail++) for (repeat=0; repeat<4; repeat++) {
        calls = 0;
        output.unk170 = 0;
        func_1518B264(origin, 8, 2, 1, 31);
        if (calls != (hit ? repeat+2 : 0) || output.unk170 != (hit && !fail ? 77 : 0)) error = 1;
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(error));
}
"""
    path, exe = tmp / 'scatter.c', tmp / 'scatter'
    for opt, variant, status in [('-O0', body, 0), ('-O2', body, 0), ('-O3', body, 0),
                                 ('-O2', body.replace('0.3f', '0.2f'), 1)]:
        path.write_text(head + variant + harness)
        subprocess.run([*native_command(opt), '-mstackrealign', path, '-o', exe], cwd=ROOT, check=True)
        assert subprocess.run([exe], timeout=10).returncode == status
    print('scatter passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'Makefile', GAME / 'retail_word_patches.us.csv')
