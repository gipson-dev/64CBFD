"""Verify both motion callbacks from fresh IDO code, production and retail."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_frame_timing_oracle import TimingOracle, put, bits, floating
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def verify(tmp, unit, entry, offset, callback):
    name = f"func_{entry:08X}"
    obj = f"build/src/game/generated_{unit}.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "motion.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 128 and len(refs) == 2
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, entry, 128)
    assert symbols[name] == entry == struct.unpack_from(">I", rom, callback)[0]
    assert words == struct.unpack_from(">32I", elf, pos) == struct.unpack_from(">32I", rom, offset)
    check_guest(words, entry, symbols["D_800BE9A4"])
    source = (GAME / cmd[-1]).read_text()
    record = f"Generated{unit}MotionRecord"
    obj_type = f"Generated{unit}MotionObject"
    types = source[source.rindex("typedef struct {", 0, source.index("} " + record)):
                   source.index("} " + obj_type + ";") + len(obj_type) + 3]
    start = source.index("s32 " + name + "(")
    body = source[start:source.index("\n}", start)+2]
    check_native(tmp, types, obj_type, body, name)
    return words


def check_guest(words, entry, step):
    base = 0x300000
    seen = set()
    cases = itertools.product((0, 1, 2, 0xFFFFFFFF), (-32768, -33, -1, 0, 1, 31, 32, 32767),
                              (0, 8, 9, 248, 255), (-32768, -1, 0, 31, 32767),
                              ((-2.5, 0.5), (0.1, 0.3), (4.0, -1.25)))
    for count, (flags, value, limit, threshold, (rate, scale)) in enumerate(cases, 1):
        mem, events = {}, []

        def read(addr, size, value):
            raw = value & ((1 << (size*8)) - 1)
            mem.update(enumerate(raw.to_bytes(size, "big"), addr))
            events.append(("R", addr, size, raw))

        read(base+0x58, 4, flags)
        if flags & 1:
            read(base+0x1C, 2, value)
            if value < 32:
                read(base+0x5C, 1, limit)
                if value * 8 < limit:
                    events.append(("W", base+0x5C, 1, (value * 8) & 255))
                    read(base+0x1C, 2, value)
            read(base+0x128, 2, threshold)
            if threshold < value:
                read(step, 4, bits(scale))
                read(base+0x12C, 4, bits(rate))
                read(base+0x2C, 4, bits(3.5))
                read(base+0x30, 4, bits(-7.25))
                delta = floating(bits(floating(bits(rate)) * floating(bits(scale))))
                events.extend([("W", base+0x2C, 4, bits(3.5 + delta)),
                               ("W", base+0x30, 4, bits(-7.25 + delta))])
        expected = mem.copy()
        for op, addr, size, data in events:
            if op == "W":
                expected.update(enumerate(data.to_bytes(size, "big"), addr))
        m = TimingOracle(words, mem, entry=entry, arguments=(base,)).run()
        assert m.events == events and m.memory == expected, (m.events, events)
        assert not m.calls and m.r[2] == 1
        assert all(m.r[i] == m.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        seen.update(m.visits)
    print(hex(entry), count, "guest traces,", len(seen), "words", flush=True)
    assert len(seen) == 32


def check_native(tmp, types, obj_type, body, name):
    test = tmp / "motion.c"
    test.write_text("#include <ultra64.h>\n" + types + """
static f32 D_800BE9A4;
typedef OBJECT Motion;
_Static_assert(__builtin_offsetof(Motion, motion) == 0x128, "record offset");
_Static_assert(__builtin_offsetof(Motion, motion.rate) == 0x12C, "rate offset");
__attribute__((noinline,noclone))
""".replace("OBJECT", obj_type) + body + """
static int run(void) {
    Motion obj;
    s32 value, mode;
    D_800BE9A4 = 0.5f;
    for (value = -32768; value <= 32767; ++value) {
        for (mode = 0; mode < 8; ++mode) {
            u8 limit = mode & 2 ? 255 : 8;
            s32 threshold = mode & 4 ? 31 : -1;
            f32 delta = (mode & 1) && value > threshold ? -1.25f : 0.0f;
            obj.flags = mode;
            obj.value = value;
            obj.limit = limit;
            obj.motion.threshold = threshold;
            obj.motion.rate = -2.5f;
            obj.accumulator0 = 3.5f;
            obj.accumulator1 = -7.25f;
            if (CALLBACK(&obj) != 1) return 1;
            if ((mode & 1) && value * 8 < limit) limit = (u8)(value * 8);
            if (obj.limit != limit || obj.value != value || obj.flags != mode) return 2;
            if (obj.accumulator0 != 3.5f + delta || obj.accumulator1 != -7.25f + delta) return 3;
        }
    }
    return 0;
}
""".replace("CALLBACK", name) + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("motion" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(name, opt, "524288 native cases passed", flush=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        first = verify(Path(scratch), "F9430", 0x150CC638, 0xF9AE8, 0x22E880)
        second = verify(Path(scratch), "1DCA70", 0x151AFC08, 0x1DD0B8, 0x22E878)
        assert first == second
