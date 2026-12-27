"""Verify the standard IDO position callback, indirect callers and Q14 arithmetic."""
import math
from pathlib import Path
import random
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_animation_timeline_oracle import bits, floating
from tools.tests.test_game_actor_triangle_transform_match import TriangleOracle
from tools.tests.test_game_point_transform_match import put
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_queued_segment_writer import STACK
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_EB340.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_150BE2E8"
ENTRY = 0x150BE2E8
ACTOR = 0x20000
OUTPUT = (16, 18, 20, 60, 62)


def image():
    check_compiler({OBJ: [(NAME, 336, 4)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    assert plan.count("/cc -c ") == 1 and ".float.compact" not in plan
    assert "-Wo,-no_const_in_reg" not in plan and "--function-object " + NAME not in plan
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    code = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    start = elf_slot_offset(elf, ENTRY, 336)
    assert struct.pack(">84I", *code) == elf[start:start+336] == rom[0xEB798:0xEB8E8]
    slot = elf_slot_offset(elf, 0x80088C90 + 56*12, 4)
    assert struct.unpack_from(">I", elf, slot)[0] == ENTRY
    return code, rom


class Callback(TriangleOracle):
    def execute(self, word):
        if word >> 26 == 17 and (word >> 21) & 31 == 16 and word & 63 == 13:
            value = floating(self.f[(word >> 11) & 31])
            assert math.isfinite(value) and -2147483648 <= value < 2147483648
            self.f[(word >> 6) & 31] = math.trunc(value) & 0xFFFFFFFF
        else:
            super().execute(word)

    def record_call(self, target):
        assert target == ENTRY
        self.calls.append((target, self.r[4]))


def f32(value):
    return floating(bits(value))


def expected(values, ticks, factor):
    step = values[6] / 16384
    step = f32(step - f32(step * factor))
    progress = f32(values[7] / 16384 + f32(step * ticks))
    coords = [f32(lo + f32((hi - lo) * progress)) for lo, hi in zip(values[:3], values[3:6])]
    return [math.trunc(x) & 65535 for x in (*coords, step*16384, min(progress, 1)*16384)]


def cases():
    yield (0, 1, -2, 100, 200, 300, 8192, 16384), 1, 0.0
    rng = random.Random(ENTRY)
    for i in range(400):
        yield (tuple(rng.randrange(-32768, 32768) for _ in range(8)),
               (0, 1, 2, -1, 31)[i % 5], (0.0, 0.5, -0.5, 1.0, f32(1/3), f32(0.1))[i % 6])


def guest(code, rom):
    seen = set()
    for i, (values, ticks, factor) in enumerate(cases()):
        memory = {STACK+j: j & 255 for j in range(-0x700, 0x180)}
        memory.update({ACTOR+j: j & 255 for j in range(256)})
        for off, value in zip((124, 126, 128, 130, 132, 134, 60, 62), values):
            put(memory, ACTOR+off, value & 65535, 2)
        put(memory, ACTOR+56, ENTRY)
        put(memory, 0x800A0068, bits(factor))
        put(memory, 0x800BE9E4, ticks & 0xFFFFFFFF)
        wanted = memory.copy()
        for off, value in zip(OUTPUT, expected(values, ticks, factor)):
            put(wanted, ACTOR+off, value, 2)
        for start in (ENTRY, 0x15113EE0, 0x15113FB8):
            if start == ENTRY:
                m = Callback(code, memory, entry=ENTRY, arguments=(ACTOR,))
            else:
                window = struct.unpack_from(">4I", rom, start - 0x14FD2B50)
                assert window == (0x8E190038, 0x02002025, 0x0320F809, 0)
                connected = dict(zip(range(ENTRY, ENTRY+336, 4), code))
                connected.update({start+16: 0x02E00008, start+20: 0})
                m = Callback(window, memory, entry=start, arguments=(0,), connected=connected, tail=True)
                m.r[16] = m.before[16] = ACTOR
                m.r[23] = m.before[23] = 0xDEAD0000
            m.run()
            assert m.calls == ([] if start == ENTRY else [(ENTRY, ACTOR)])
            assert all(m.memory[a] == v for a, v in wanted.items() if not STACK-0x700 <= a < STACK+0x180), i
            seen.update(m.visits)
    print(i+1, "cases per entry,", len(seen.intersection(range(ENTRY, ENTRY+336, 4))), "callback words visited")


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("void func_150BE2E8(")
    body = text[start:text.index("\n}", start)+2]
    rows = []
    for values, ticks, factor in cases():
        rows.append("{{%s},%d,%sf,{%s}}" % (",".join(map(str, values)), ticks,
                    factor.hex(), ",".join(map(str, expected(values, ticks, factor)))))
    header = "#include <ultra64.h>\nf32 D_800A0068; s32 D_800BE9E4;\n"
    harness = """
static const struct Case { s16 values[8]; s32 ticks; f32 factor; u16 output[5]; } cases[] = {
""" + ",\n".join(rows) + """
};
static int run(void) {
    static const int in[] = {62,63,64,65,66,67,30,31}, out[] = {8,9,10,30,31};
    s16 actor[96] = {0};
    int i,j;
    for (i=0; i<(int)(sizeof(cases)/sizeof(cases[0])); i++) {
        for (j=0; j<8; j++) actor[in[j]] = cases[i].values[j];
        D_800A0068 = cases[i].factor;
        D_800BE9E4 = cases[i].ticks;
        func_150BE2E8(actor);
        for (j=0; j<5; j++) if ((u16)actor[out[j]] != cases[i].output[j]) return 1;
    }
    return 0;
}
"""
    path, exe = tmp/"test.c", tmp/"test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("16384.0f", "8192.0f"),
                         ("p[0x10/2]", "if (t > 1.0f) t = 1.0f;\n    p[0x10/2]")]:
            assert old in body
            path.write_text(header + body.replace(old, new) + harness + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
        print(opt, len(rows), "native cases plus scale and clamp controls passed")


if __name__ == "__main__":
    guest(*image())
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
