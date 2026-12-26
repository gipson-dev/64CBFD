"""Verify direct IDO output and the installed random path-node handler."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_script_150793d8_oracle as path
from tools.tests import game_script_150793d8_caller as caller
from tools.tests.test_game_script_150793d8 import RandomPathTests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def guest(rom, text):
    retail = struct.unpack_from(">102I", rom, 0xA6888)
    linked = struct.unpack_from(">102I", text, 0x793D8)
    assert retail == linked
    positions = (-1181, -1180, 0, 1180, 1181)
    offsets = (-300, 0, 300)
    count = 0
    for args in itertools.product(positions, positions, offsets, offsets,
                                  range(2), range(2), range(2), (0, 8)):
        case = path.Case(*args)
        expected = path.reference(path.fixture(case), case)
        for code in (retail, linked):
            model = path.Oracle(code, case).run()
            assert path.public(model.memory) == expected, case
            assert [pc for pc, _ in model.calls] == [path.RNG, path.VECTOR]
            assert model.r[29] == path.STACK + case.phase
        count += 1
    # The historical harness calls its candidate input raw_words. Supply
    # the linked slot here after check_compiler verifies unpadded bytes/refs.
    state = dict(rom=rom, raw_words=linked, retail_words=retail)
    report = caller.run(state)
    assert report["table_index"] == 180 and report["cases"] == 288
    checks = RandomPathTests()
    checks.state = state
    checks.test_access_cut_prefixes()
    print(count, "cases and 288 dispatcher cases per image, access prefixes passed")


HEADER = r"""
#include <ultra64.h>
#include "structs.h"
typedef struct { s16 x, pad2, z, pad6; } PathNode8;
struct127 D_800CC2D0[26], actors[2], *D_800D154C;
s32 *D_800D2104;
u8 D_800D1890;
static PathNode8 nodes[2][4], *paths[] = {nodes[0], nodes[1]};
static f32 deltaX, deltaZ;
static int calls, actor, index, error;
s32 func_150ADA20(void) {
    if (calls++ != 0) error = 1;
    return 0x1234ABCD;
}
void func_1505A184(u16 yaw, f32 distance, f32 y, f32 *dx, f32 *dz, f32 *dy) {
    if (calls++ != 1 || yaw != 0xABCD || distance != 550.0f || y != 0) error = 1;
    *dx = deltaX;
    *dz = deltaZ;
    *dy = 123.0f;
    D_800D154C = &actors[actor];
    D_800D1890 = index;
}
"""

DRIVER = r"""
static int clamp(int value) {
    return value < -1200 ? -1200 : (value > 1200 ? 1200 : value);
}
static int run(void) {
    static const int origin[] = {-1181, -1180, -1, 0, 1, 1180, 1181};
    static const f32 shift[] = {-300, -20.75f, 0, 20.75f, 300};
    int a, b, c, d, route, i, j;
    D_800D2104 = (s32 *)paths;
    for (a = 0; a < 7; ++a) for (b = 0; b < 7; ++b)
    for (c = 0; c < 5; ++c) for (d = 0; d < 5; ++d)
    for (actor = 0; actor < 2; ++actor) for (route = 0; route < 2; ++route)
    for (index = 0; index < 2; ++index) {
        int x = origin[a], z = origin[b];
        D_800CC2D0[0].x_position = x + (x < 0 ? -0.25f : 0.25f);
        D_800CC2D0[0].z_position = z + (z < 0 ? -0.25f : 0.25f);
        actors[actor].unk13F = route;
        actors[actor ^ 1].unk13F = route ^ 1;
        D_800D154C = &actors[actor ^ 1];
        D_800D1890 = index ^ 1;
        deltaX = shift[c];
        deltaZ = shift[d];
        if (a == 0 || a == 6 || b == 0 || b == 6) x = z = 0;
        x = clamp((int)(x + deltaX));
        z = clamp((int)(z + deltaZ));
        for (i = 0; i < 2; ++i) for (j = 0; j < 4; ++j)
            nodes[i][j] = (PathNode8){3100, 3200, 3300, 3400};
        calls = error = 0;
        func_150793D8();
        if (error || calls != 2) return 1;
        for (i = 0; i < 2; ++i) for (j = 0; j < 4; ++j) {
            PathNode8 *n = &nodes[i][j];
            int selected = i == route && j == index + 1;
            if (n->x != (selected ? x : 3100) || n->z != (selected ? z : 3300) ||
                n->pad2 != 3200 || n->pad6 != 3400) return 2;
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game_A28B0.c").read_text()
    body = re.search(r"^void func_150793D8\(void\) \{.*?^}", source, re.M | re.S).group()
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "node"
        subprocess.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        "-xc", "-", "-o", exe], cwd=GAME.parent,
                       input=(HEADER + body + DRIVER + START).encode(), check=True)
        subprocess.run([exe], check=True)
        print(opt, "9800 SDK32 cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game_A28B0.c.o": [("func_150793D8", 408, 10)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
    guest(rom, text)
