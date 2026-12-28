#!/usr/bin/env python3
"""Check the capture request queue against the retail slot, guest model and native harness."""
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
from tools.tests import test_game_capture_request_slot as capture

GAME = ROOT / "conker"
ENTRY = 0x151745F0
NAME = "func_151745F0"
SOURCE = "src/game/generated_1A11B0.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 160)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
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
    truth = list(struct.unpack(">40I", slot))
    assert len(raw) == len(fitted) == 156 and truth[-1] == 0
    assert list(bound_blob(fitted, bindings, elf_order=True)) == truth[:39]
    assert not guards
    assert raw == fitted
    assert refs == bindings == {
        4: [("R_MIPS_HI16", "D_800DD348")],
        8: [("R_MIPS_HI16", "D_800DD3FC")],
        12: [("R_MIPS_LO16", "D_800DD3FC")],
        16: [("R_MIPS_LO16", "D_800DD348")],
    }
    # The raw and fitted objects enumerate their HI/LO pairs differently.
    # Cross the signed low-half boundary to catch swapped pairings.
    for base in (0x80207F80, 0x80308004, 0x8040FFF0):
        symbols = {"D_800DD348": base, "D_800DD3FC": base + 3 * 0x3C}
        for code, relocations in ((raw, refs), (fitted, bindings)):
            moved = bound_blob(code, relocations, symbols, elf_order=True)
            for hi, lo, address in ((1, 4, base), (2, 3, symbols["D_800DD3FC"])):
                low = (moved[lo] & 0xFFFF) - (0x10000 if moved[lo] & 0x8000 else 0)
                assert ((moved[hi] & 0xFFFF) << 16) + low == address

    words = list(bound_blob(raw, refs, elf_order=True)) + [0]
    assert words == truth

    # The direct match has no private register differences. Run the shared
    # memory and ABI oracle once for each input and stack alignment.
    coverage = set()
    cases = 0
    for states, callback, vector, mode, phase in itertools.product(
            capture.STATES, capture.CALLBACKS, capture.VECTORS, range(4), (0, 8)):
        memory, ptr, value = capture.fixture(states, callback, vector, mode, phase)
        expected, result = capture.reference(memory, states, callback, vector, ptr, value, phase)
        machine = capture.RequestOracle(words, memory, vector, ptr, phase).run()
        assert (machine.memory, machine.r[2], machine.calls) == (expected, result, [])
        coverage.update(machine.visits)
        cases += 1
    assert cases == 14336
    assert set(range(ENTRY, ENTRY + 160, 4)) - coverage == {0x15174674, 0x1517468C}
    checks = capture.CaptureRequestSlotTests()
    text = (GAME / SOURCE).read_text()
    start = text.index("s32 " + NAME + "(")
    body = text[start:text.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory() as temp:
        checks.out = Path(temp)
        rows = list(itertools.product(capture.STATES, (-128, -1, 0, 127),
                                      (capture.VECTORS[0], capture.VECTORS[3]), range(4)))
        assert checks.native("queue", body, rows) == [0, 0]
        for label, old, new in (
            ("state", "state = 3", "state = 2"),
            ("z", "D_800DD348[slot].z = z", "(void)z; D_800DD348[slot].z = y"),
            ("payload", "D_800DD348[slot].payload = *payload",
             "D_800DD348[slot].payload.words[0] = payload->words[0]"),
            ("full", "return 1;", "return 0;"),
        ):
            assert body.count(old) == 1
            assert checks.native(label, body.replace(old, new), rows) == [2, 2]
        print(f"{cases} guest cases, {len(rows)} native cases and four controls per profile")


if __name__ == "__main__":
    verify()
