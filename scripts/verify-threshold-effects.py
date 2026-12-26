"""Exercise both threshold callbacks from the retail dispatch table."""
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_threshold_flags_match as t
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_1D43B0.c.o"
TARGETS = [(0x151A77C0, 188), (0x151A787C, 140)]


def expected(memory, actor, unconditional):
    if not unconditional:
        return t.reference(memory, actor)
    result = dict(memory)

    def field(offset):
        return t.half(t.read(memory, actor + offset, 2))

    timer = field(0x38)
    if timer < field(0x54):
        t.put(result, actor + 0x3F, timer * field(0x56), 1)
    if timer < field(0x58):
        # If the clock overlaps offset 0x3F, the fade store changes its low byte.
        delta = field(0x5A) * t.read(result, t.CLOCK)
        for offset in (0x34, 0x36):
            t.put(result, actor + offset, field(offset) + delta, 2)
    for offset in (0x40, 0x41, 0x42):
        t.put(result, actor + offset, timer * field(0x52), 1)
    return result


def exercise(entry, size, streams):
    visited = set()
    cases = cuts = aliases = 0
    unconditional = entry == TARGETS[1][0]
    with patch.object(t.source, "ENTRY", entry):
        for timer, mode, clock, phase in itertools.product(
                t.VALUES, range(4), (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF), (0, 8)):
            memory = t.fixture(timer, mode, clock, seed=cases & 255)
            want = expected(memory, t.ACTOR, unconditional)
            for words in streams:
                model = t.ThresholdOracle(words, memory, phase=phase).run()
                assert model.memory == want and not model.calls
                assert model.r[29] == t.producer.STACK + phase
                visited.update(model.visits)
            cases += 1
        assert visited == set(range(entry, entry + size, 4))
        for offset, mode in itertools.product((0x14, 0x34, 0x38, 0x3C, 0x40, 0x44,
                                                0x50, 0x54, 0x58, 0x5C), range(4)):
            actor = t.CLOCK - offset
            memory = t.fixture(actor=actor, mode=mode)
            want = expected(memory, actor, unconditional)
            for words in streams:
                model = t.ThresholdOracle(words, memory, actor).run()
                assert model.memory == want, (hex(entry), offset, mode)
            aliases += 1
            for cut in range(model.accesses):
                states = []
                for words in streams:
                    trial = t.ThresholdOracle(words, memory, actor, fault=cut)
                    try:
                        trial.run()
                    except t.consumer.AccessBoundary:
                        states.append(t.producer.complete_state(trial))
                    else:
                        raise AssertionError("Missing access fault")
                assert states[0] == states[1] == states[2]
                cuts += 1
    print(hex(entry), cases, "cases per stream,", len(visited), "words,", aliases, "aliases,", cuts, "faults")


HARNESS = r"""
#define HALF(base, pos) (*(s16 *)((base) + (pos)))
static int run(void) {
    u32 actual[24], wanted[24];
    u8 *a = (u8 *)actual, *w = (u8 *)wanted;
    for (int mode = 0; mode < 2; mode++) {
        for (int timer = -32768; timer <= 32767; timer++) {
            for (int i = 0; i < 24; i++) actual[i] = 0xA55AC3E7u + i;
            HALF(a, 0x38) = timer;
            HALF(a, 0x34) = 32767;
            HALF(a, 0x36) = -32768;
            HALF(a, 0x50) = 12;
            HALF(a, 0x52) = -179;
            HALF(a, 0x54) = -7;
            HALF(a, 0x56) = 233;
            HALF(a, 0x58) = 208;
            HALF(a, 0x5A) = -32767;
            D_800BE9E4 = (s32)((u32)timer * 0x80000003u);
            for (int i = 0; i < 24; i++) wanted[i] = actual[i];
            if (timer < -7) w[0x3F] = timer * 233;
            if (timer < 208) {
                u32 step = (u32)D_800BE9E4 * (u32)-32767;
                HALF(w, 0x34) = 32767u + step;
                HALF(w, 0x36) = step - 32768u;
            }
            if (!mode && timer < 12) {
                w[0x2F] = 0x15;
                *(u16 *)(w + 0x44) |= 0x201;
                wanted[5] = 0xC000F;
            }
            if (mode || timer < 12) w[0x40] = w[0x41] = w[0x42] = timer * -179;
            if (mode) func_151A787C(a);
            else func_151A77C0(a);
            for (int i = 0; i < 24; i++) if (actual[i] != wanted[i]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, source):
    start = source.rindex("typedef struct {", 0, source.index("void func_151A77C0("))
    body = source[start:source.index("void func_151A7908(", start)]
    header = "#include <ultra64.h>\ns32 D_800BE9E4;\n"

    def run(opt, functions):
        exe = tmp / "native"
        flags = ["-mstackrealign", "-fno-strict-aliasing", "-x", "c", "-", "-o", exe]
        subprocess.run(native_command(opt, True) + flags, cwd=GAME.parent, check=True,
                       input=(header + functions + HARNESS + START).encode())
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("< params->activationThreshold", "<= params->activationThreshold"),
                     ("|= 0x201", "|= 0x200"), ("< params->fadeThreshold", "<= params->fadeThreshold"),
                     ("< params->growthThreshold", "<= params->growthThreshold"),
                     ("params->intensityScale", "params->fadeScale")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("All signed timers passed for both callbacks at three profiles and five controls failed as expected")


def verify(tmp):
    check_compiler({OBJ: [(f"func_{entry:X}", size, 2) for entry, size in TARGETS]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    table = elf_slot_offset(elf, 0x8008CA18, 8)
    assert elf[table:table+8] == rom[0x2314D8:0x2314E0] == struct.pack(">II", *(x for x, _ in TARGETS))
    native(tmp, (GAME / args[-1]).read_text())
    for entry, size in TARGETS:
        offset = entry - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, entry, size)
        assert elf[at:at+size] == rom[offset:offset+size]
        streams = [list(struct.unpack_from(f">{size//4}I", rom, offset))]
        for obj in (raw, GAME / OBJ):
            streams.append(list(bound_blob(*payload(obj, f"func_{entry:X}"), t.source.SYMBOLS)))
        assert streams[0] == streams[1] == streams[2]
        exercise(entry, size, streams)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
