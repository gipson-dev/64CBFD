#!/usr/bin/env python3
"""Check the map trail emitter against the US image, caller and native packet cases."""
import csv
from unittest.mock import patch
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
from tools.tests import game_map_trail_emitter_151058b4_oracle as guest
from tools.tests import game_map_trail_emitter_151058b4_frame_native as native

GAME = ROOT / "conker"
ENTRY = 0x151058B4
NAME = "func_151058B4"
SOURCE = "src/game_131F30.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 788)
    linked(0x15105848, 108)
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
        text = (GAME / SOURCE).read_text()
        start = text.index("void func_151058B4(MapTrailRecord131F30 *record) {")
        body = text[start:text.index("\n}", start) + 2]
        with patch.object(native.source, "FRAGMENT", body):
            report = native.native_checks(Path(temp))
        print("SDK32", report["cases_each_positive_profile"], report["controls"])

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 788 and len(refs) == len(bindings) == 25
    changes = {i for i in range(0, len(raw), 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert len(guards) == 10
    assert changes == {int(row["offset"], 0) for row in guards}
    assert changes == {4*i for i in (0, 45, 91, 92, 94, 95, 97, 98, 100, 196)}
    truth = struct.unpack(">197I", slot)
    assert tuple(bound_blob(fitted, bindings)) == truth
    words = bound_blob(raw, refs)
    print("guest", guest.guest_checks(truth, words))
    print("caller", guest.caller_checks(truth, words, ROOT))


if __name__ == "__main__":
    verify()
