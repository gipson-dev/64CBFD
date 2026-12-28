#!/usr/bin/env python3
"""Check the capture request queue against the retail slot, guest model and native harness."""
import csv
import itertools
import json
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
        -O2 -g3 -Wab,-noxbb -Wo,-loopunroll,0 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    truth = list(struct.unpack(">40I", slot))
    assert len(raw) == len(fitted) == 156 and truth[-1] == 0
    assert list(bound_blob(fitted, bindings, elf_order=True)) == truth[:39]
    assert set(refs) == set(bindings) == {4, 8, 12, 16}
    assert refs == {4: bindings[8], 8: bindings[4], 12: bindings[12], 16: bindings[16]}
    changes = [i for i in range(0, 156, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert changes == [4*i for i in (1, 2, 8, 9, 10, 12, 13, 14, 15, 16)]
    assert changes == [int(row["offset"], 0) for row in guards]
    for row, offset in zip(guards, changes):
        for key, data, symbols in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, offset)[0]
            relocation = ":".join(symbols[offset][0]) if offset in symbols else "-"
            assert row[key + "_relocations"] == relocation

    checks = capture.CaptureRequestSlotTests()
    checks.retail = truth
    checks.words = list(bound_blob(raw, refs, elf_order=True)) + [0]
    text = (GAME / SOURCE).read_text()
    start = text.index("s32 " + NAME + "(")
    body = text[start:text.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory() as temp:
        checks.out = Path(temp)
        checks.test_02_guest_complete_public_memory_and_FP_abi()
        cases = json.loads((checks.out / "guest.json").read_text())["paired_SP_cases"]
        rows = list(itertools.product(capture.STATES, (-128, -1, 0, 127),
                                      (capture.VECTORS[0], capture.VECTORS[3]), range(4)))
        assert checks.native("queue", body, rows) == [0, 0]
        for label, old, new in (
            ("state", "state = 3", "state = 2"),
            ("z", "request->z = z", "(void)z; request->z = y"),
            ("payload", "request->payload = *payload",
             "request->payload.words[0] = payload->words[0]"),
            ("full", "return 1;", "return 0;"),
        ):
            assert body.count(old) == 1
            assert checks.native(label, body.replace(old, new), rows) == [2, 2]
        print(f"{cases} guest cases, {len(rows)} native cases and four controls per profile")


if __name__ == "__main__":
    verify()
