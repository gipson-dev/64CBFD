#!/usr/bin/env python3
"""Check the color effect initializer against the retail slot, guest model and native harness."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_color_effect_initializer_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x15187EC0
NAME = "func_15187EC0"
SOURCE = "src/game/generated_1B5370.c"


def guest(raw, refs, slot, helper, folder):
    visits = set()
    count = 0
    for layout, pool in enumerate((0x800DF700, 0x80207FFC, 0x80308004)):
        entry = ENTRY + layout * 0x1000000
        zero = (0x100226F0, 0x17200000, 0x1827FFFC)[layout]
        symbols = dict(D_800DF700=pool, D_800DF7B4=pool + 180, bzero=zero)
        words = bound_blob(raw, refs, symbols, elf_order=True)
        if not layout:
            direct = struct.pack(">52I", *words)
            assert direct == slot
            # The shared three-caller oracle expects two .text sections under legacy names.
            for label, code in (("original", slot), ("private25", direct)):
                path = folder / ("guest-0-" + label)
                path.write_bytes(code)
                subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-o",
                                path.with_suffix(".elf"), "-"], text=True, check=True,
                               input=f'.text\n.incbin "{path}"\n')
            assert oracle.callers(ROOT, folder)["cases"] == 120
        helpers = dict(zip(range(zero, zero + 160, 4), struct.unpack(">40I", helper)))
        for case, connected in itertools.product(oracle.cases(), (False, True)):
            initial = oracle.fixture(case, symbols)
            expected, calls, answer = oracle.reference(initial, case, symbols)
            machine = oracle.Oracle(words, initial, case, symbols, entry, helpers if connected else None)
            machine.run()
            assert oracle.public(machine.memory, case) == expected
            assert machine.calls == calls and machine.r[2] == answer
            assert machine.r[29] == machine.before[29] and machine.r[16:24] == machine.before[16:24]
            visits.update(machine.visits)
            count += 1
        case = oracle.Case(count=5)
        initial = oracle.fixture(case, symbols)
        del initial[oracle.STACK + 19]  # startBlue must not be read on rejection.
        machine = oracle.Oracle(words, initial, case, symbols, entry, None)
        machine.run()
        assert machine.r[2] == 0xFFFFFFFF and not machine.calls
    assert set(range(ENTRY, ENTRY + 208, 4)) <= visits
    return count


def native(source):
    body = source[:source.index("\n}", source.index("s32 " + NAME + "(")) + 2]
    harness = """
ColorEffectRecord15187EC0 D_800DF700[8];
s32 D_800DF7B4;
void bzero(void *p, int n) {
    u8 *b = p;
    while (n--) *b++ = 0;
}
static int run(void) {
    u8 expected[288], *pool = (u8 *)D_800DF700;
    int slot, sample, i, result;
    union {u32 bits; f32 value;} rate;
    for (slot = 0; slot < 8; slot++)
    for (sample = 0; sample < 256; sample++) {
        u8 *record = expected + 36 * slot;
        u32 mode = 0xBEAD0000u + sample;
        rate.bits = 0x3D800000 + sample;
        D_800DF7B4 = slot;
        for (i = 0; i < 288; i++) expected[i] = pool[i] = i * 29 + sample;
        if (slot < 5) {
            for (i = 0; i < 6; i++) record[i] = i + sample;
            for (i = 0; i < 3; i++) record[i+6] = record[i];
            for (i = 0; i < 4; i++) {
                record[16+i] = mode >> (8*i);
                record[20+i] = rate.bits >> (8*i);
            }
            for (i = 24; i < 36; i++) record[i] = 0;
        }
        result = func_15187EC0(mode, rate.value, sample, sample+1, sample+2,
                               sample+3, sample+4, sample+5);
        if (result != (slot < 5 ? slot : -1) || D_800DF7B4 != slot + (slot < 5)) return 2;
        for (i = 0; i < 288; i++) if (expected[i] != pool[i]) return 2;
    }
    return 0;
}
void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80" :: "a"(1), "b"(status));
    __builtin_unreachable();
}
"""
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp)/"check"
        for opt in ("-O0", "-O2", "-O3"):
            for code, expected in ((body, 0), (body.replace("< 5)", "<= 5)"), 2),
                                   (body.replace(".currentRed =", ".targetRed ="), 2),
                                   (body.replace("++D_800DF7B4 - 1", "++D_800DF7B4"), 2)):
                subprocess.run([*native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                                "-x", "c", "-", "-o", exe], cwd=ROOT, check=True,
                               input=code + harness, text=True)
                assert subprocess.run([exe]).returncode == expected, opt


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 208)
    for caller, size in ((0x15009BD0, 172), (0x15009C7C, 172), (0x15009F74, 180)):
        linked(caller, size)
    for address, size in ((0x100226F0, 160), (0x10022EC0, 44)):
        offset = elf_slot_offset(elf, address, size)
        start = address - 0x10000000
        assert elf[offset:offset + size] == rom[start:start + size]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        assert not any(row["function"] == NAME for row in csv.DictReader(f))
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert raw == fitted and refs == bindings and len(refs) == 7
    with tempfile.TemporaryDirectory() as tmp:
        count = guest(raw, refs, slot, rom[0x226F0:0x22790], Path(tmp))
    native((GAME / SOURCE).read_text())
    print(f"{count} guest cases, three sparse rejections, 120 caller cases, "
          "2,048 cases per native profile and three controls passed.")


if __name__ == "__main__":
    verify()
