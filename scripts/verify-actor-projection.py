#!/usr/bin/env python3
"""Verify the actor projection frame, reflected bounds and half-width multiply."""
import csv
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
from tools.tests import test_game_projection_probe_match as probe

GAME = ROOT / "conker"
ENTRY = 0x15035714
NAME = "func_15035714"
SOURCE = "src/game/generated_61D10.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 244)
    assert linked(0x15035B0C, 4) == struct.pack(">I", 0x0C000000 | (ENTRY >> 2 & 0x03FFFFFF))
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
    assert len(raw) == 244 and len(refs) == 9
    assert len(guards) == 1 and int(guards[0]["offset"], 0) == 0x64
    assert int(guards[0]["expected"], 0) == 0x46004402
    assert int(guards[0]["replacement"], 0) == 0x46080402
    assert raw[100:104] == bytes.fromhex("46004402")
    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert bindings == refs and fitted == raw[:100] + bytes.fromhex("46080402") + raw[104:]
    for label, blob in (("raw", raw), ("fitted", fitted)):
        words = list(bound_blob(blob, refs, elf_order=True))
        if label == "fitted":
            assert struct.pack(">61I", *words) == slot
        # Run the existing argument and coverage oracle on the current words.
        case = probe.ProjectionProbeMatchTests()
        case.receipt = {}
        case.words = words
        case.test_02_guest_float_abi_modes_returns_and_reachable_words()
        print(label, case.receipt["guest"])

    text = (GAME / SOURCE).read_text()
    start = text.index("s32 func_15035714(s32 mode")
    body = text[start:text.index("\n}", start) + 2]
    mutant = body.replace("mode == 1 || mode == 0", "mode == 0")
    assert mutant != body
    with tempfile.TemporaryDirectory() as temp:
        exe = Path(temp) / "probe"
        for opt in ("-O0", "-O2", "-O3"):
            for variant in (body, mutant):
                subprocess.run(probe.native_command(opt) + ["-x", "c", "-", "-o", exe],
                               input=probe.native_harness(variant).encode(), cwd=ROOT, check=True)
                result = subprocess.run([exe], timeout=10)
                if variant == body:
                    result.check_returncode()
                else:
                    assert result.returncode > 0
            print(opt, "5760 projection cases passed and missing reflection rejected")


if __name__ == "__main__":
    verify()
