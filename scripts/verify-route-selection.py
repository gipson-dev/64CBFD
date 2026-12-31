"""Exercise node scoring and lateral offsets together in native 32-bit builds."""
from pathlib import Path
import subprocess
import tempfile
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

HARNESS = r"""
static struct127 actor;
static PathNode8 path[2], *paths[] = {path};
static u8 nodes[64], counts[] = {2};
struct127 *D_800D154C = &actor;
s32 *D_800D2104 = (s32 *)paths;
u8 D_800D1890 = 1, *D_800D2108 = counts, *D_800D2350 = nodes;
s32 D_800D2354 = 37;
static int draws, dx, dz, chosen, accept;
static float offsetDraw;

f32 sqrtf(f32 value) {
    f32 result;
    __asm__("sqrtss %1, %0" : "=x"(result) : "x"(value));
    return result;
}

f32 func_150ADA68(void) {
    draws++;
    return draws == 1 ? 0.75f : draws == 2 ? 0.25f : offsetDraw;
}
s32 func_15086098(f32 a, f32 b, f32 c, s8 d, s8 e, u8 *f, u8 *g) { return 255; }
s32 func_15086364(s32 a, s8 b, s8 c, u8 *d, u8 *e) { return 255; }
s32 func_15086CBC(s32 node, f32 *x, f32 *y, f32 *z) {
    chosen = node;
    *x = 10 + dx;
    *y = -17;
    *z = 20 + dz;
    return accept;
}

static int run(void) {
    int vectors[][3] = {{0,0,0}, {1,0,1}, {0,-1,1}, {3,4,5}, {-4,3,5}, {6,-8,10}};
    actor.x_position = 10;
    actor.z_position = 20;
    nodes[9] = 1;
    nodes[10] = 3;
    nodes[11] = 2;
    nodes[12] = nodes[13] = 255;
    for (int i = 0; i < 6; i++)
    for (int radius = 0; radius <= 10; radius += 5)
    for (int j = 0; j < 4; j++)
    for (accept = 0; accept < 2; accept++) {
        dx = vectors[i][0];
        dz = vectors[i][1];
        int distance = vectors[i][2];
        offsetDraw = j * 0.25f;
        nodes[40] = radius;
        actor.unk20F = 0;
        actor.pad210 = 3;
        path[1] = (PathNode8){55, 66, 77, 88};
        chosen = draws = 0;
        func_15077508();
        if (chosen != 2 || draws != 2 + (accept && distance > 1)) return 1;
        if (!accept) {
            if (actor.unk20F || path[1].x != 55 || path[1].pad2 != 66 || path[1].z != 77) return 1;
            continue;
        }
        f32 scale = distance > 1 ? (j * radius) / (2.0f * distance) : 0;
        if (actor.unk20F != 2 || actor.pad210 || path[1].pad6 != 88 ||
            path[1].x != (s16)(10 + dx - dz * scale) || path[1].pad2 != -17 ||
            path[1].z != (s16)(20 + dz + dx * scale)) return 1;
    }
    return 0;
}
"""


def main():
    source = (ROOT / 'conker/src/game_A28B0.c').read_text()
    start = source.index('extern u8 *D_800D2350;')
    body = (source[:source.index('/* Generated placeholder')] +
            source[source.index('typedef struct {\n    s16 x;'):source.index('} PathNode8;') + len('} PathNode8;')] +
            '\n' + source[start:source.index('\n}', start) + 2])
    with tempfile.TemporaryDirectory() as tmp:
        src, exe = Path(tmp) / 'route.c', Path(tmp) / 'route'
        for opt in ('-O0', '-O2', '-O3'):
            for old, new in [('', ''), ('distance > 1.0f', 'distance >= 1.0f'),
                             ('x -=', 'x +='), ('< best', '> best')]:
                assert old in body
                src.write_text(body.replace(old, new) + HARNESS + START)
                subprocess.run(native_command(opt) + ['-Wno-unused-variable', '-fno-strict-aliasing',
                                                      '-mstackrealign', src, '-o', exe], cwd=ROOT, check=True)
                assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print('144 route cases and three negative controls per optimization level passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    main()
