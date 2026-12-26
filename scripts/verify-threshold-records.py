"""Verify both lifetime callbacks and the slot-zero to slot-one transition."""
from pathlib import Path
import itertools
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_threshold_effect_update_match as t

OBJ = "build/src/game/generated_1D0840.c.o"
TARGETS = [(t.source.ENTRY, 196), (t.NEXT, 156)]

HARNESS = r"""
typedef char CheckSize[sizeof(ThresholdEffectRecord1D0840) == 0xB4 ? 1 : -1];
static int run(void) {
    ThresholdEffectRecord1D0840 actual, wanted;
    u32 context[3] = {1, 2, 3};
    for (int follow = 0; follow < 2; follow++) {
        for (int n = -32768; n <= 32767; n++) {
            u8 *a = (u8 *)&actual, *w = (u8 *)&wanted;
            for (u32 i = 0; i < sizeof(actual); i++) a[i] = i * 17 + n;
            actual.counter = n;
            actual.parameters = (ThresholdParams1D0840){16, 15, 13, 19, 17, -24};
            actual.firstValue = 12.5f;
            actual.secondValue = -4.25f;
            D_800BE9E4 = (s32)(0x800001u * (u32)n + 1);
            for (u32 i = 0; i < sizeof(actual); i++) w[i] = a[i];
            if (n < 13) wanted.firstOutput = n * 19;
            if (n < 17) {
                f32 change = (s32)(0u - 24u * (u32)D_800BE9E4);
                wanted.firstValue += change;
                wanted.secondValue += change;
            }
            if (follow || n < 16) wanted.secondOutput = n * 15;
            if (!follow && n < 16) {
                wanted.state = 0x5203;
                wanted.firstMode = wanted.secondMode = 2;
                wanted.updateSelector = 1;
            }
            int result = follow ? func_151A4900(&actual, context) : func_151A483C(&actual, context);
            if (result != 1 || context[0] != 1 || context[1] != 2 || context[2] != 3) return 1;
            for (u32 i = 0; i < sizeof(actual); i++) if (a[i] != w[i]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, source):
    start = source.rindex("typedef struct {", 0, source.index("} ThresholdParams1D0840;"))
    body = source[start:source.index("extern f32 D_800A8D64;", start)]
    header = "#include <ultra64.h>\ns32 D_800BE9E4;\n"

    def run(opt, code):
        exe = tmp / "native"
        args = t.native_command(opt, True) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + t.START).encode(),
                       cwd=GAME.parent, check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [(" < parameters->", " <= parameters->"), ("0x5203", "0x5202"),
                     ("updateSelector = 1", "updateSelector = 2"),
                     ("secondValue +=", "secondValue -="), ("return 1;", "return 0;"),
                     ("parameters->firstScale", "parameters->secondScale")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("Both callbacks passed all 65536 counters per profile and six controls")


def verify(tmp):
    check_compiler({OBJ: [(f"func_{entry:X}", size, 2) for entry, size in TARGETS]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    native(tmp, (GAME / args[-1]).read_text())
    case = t.ThresholdEffectUpdateTests()
    case.receipt = {}
    rom = case.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    streams = {}
    for entry, size in TARGETS:
        offset = entry - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, entry, size)
        assert elf[at:at+size] == rom[offset:offset+size]
        images = [list(struct.unpack_from(f">{size//4}I", rom, offset))]
        for obj in (GAME / OBJ, raw):
            data, refs = payload(obj, f"func_{entry:X}")
            images.append(list(bound_blob(data, refs, {"D_800BE9E4": t.TICKS})))
        assert images[0] == images[1] == images[2]
        streams[entry] = images
    case.truth, case.words, case.raw = streams[t.source.ENTRY]
    case.test_02_guest_signed_thresholds_wrap_float_and_argument_homes()
    case.test_05_fired_access_prefixes_and_lazy_scale()
    print(case.receipt["guest"]["cases"], "guest cases,", case.receipt["faults"]["fired_prefix_pairs"], "faults")
    for entry, size, offset in [(t.PARENT, 1712, 0x15D89C), (t.TABLE, 160, 0x22E220),
                                (t.EXIT_TABLE, 4, 0x22E2C0)]:
        at = elf_slot_offset(elf, entry, size)
        assert elf[at:at+size] == rom[offset:offset+size]
    assert struct.unpack_from(">II", rom, 0x22E220) == (t.source.ENTRY, t.NEXT)
    count = calls = 0
    for counter, flags, ticks, phase in itertools.product((1, 5, 9), (0, 1), (0, 1), (0, 8)):
        c = t.Case(counter=counter, ticks=ticks, phase=phase)
        first = case.parent_case(c, flags, 0, 255)
        assert first.memory[t.RECORD + 0x72] == 1
        second = case.parent_case(c, flags, 1, 255, initial=first.memory)
        called = any(target == t.NEXT for target, _ in second.calls)
        assert called == (not (flags & 1 and counter - 2 * ticks < 0))
        calls += called
        count += 1
    assert calls == 22
    print(count, "two-tick sequences,", calls, "follow-up calls")
    seen = set()
    for n, limit, ticks in itertools.product((-32768, -1, 0, 1, 32767), (-1, 0, 1, 32767),
                                              (0, 1, 0x80000000, 0xFFFFFFFF)):
        c = t.Case(counter=n, limits=(0, limit, limit), ticks=ticks)
        memory = t.fixture(c)
        want = t.reference(memory, c, next_callback=True)
        for words in streams[t.NEXT]:
            m = t.ThresholdOracle(words, memory, c, t.NEXT).run()
            assert m.memory == want and m.r[2] == 1 and not m.calls
            seen.update(m.visits)
    assert seen == set(range(t.NEXT, t.NEXT + 156, 4))
    print("80 follow-up cases per body, all 39 words")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
