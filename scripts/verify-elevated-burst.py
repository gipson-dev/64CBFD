#!/usr/bin/env python3
"""Check the elevated burst against both US call sites and the retail effect trace."""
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
from tools.tests import test_game_elevated_burst as guest


class Burst(guest.Burst):
    def execute(self, word):
        if word >> 26 == 0x20:  # LB uses the same address and memory access as LBU.
            super().execute(word | (4 << 26))
            rt = (word >> 16) & 31
            if rt and self.r[rt] & 128:
                self.r[rt] |= 0xFFFFFF00
        else:
            super().execute(word)


GAME = ROOT / "conker"
ENTRY = 0x151C9740
NAME = "func_151C9740"
SOURCE = "src/game/generated_1F4650.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 896)
    for offset in (0x9D6BC, 0xAAD00):
        call = linked(0x15000000 + offset - 0x2D4B0, 8)
        assert struct.unpack(">II", call) == (0x0D4725D0, 0x24060001)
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
    assert len(raw) == len(fitted) == 896 and refs == bindings and len(refs) == 18
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff68")
    changes = {i for i in range(0, len(raw), 4) if raw[i:i+4] != fitted[i:i+4]}
    assert len(guards) == len(changes) == 23
    assert changes == {int(row["offset"], 0) for row in guards}
    for row in guards:
        i = int(row["offset"], 0)
        assert i not in refs
        assert int(row["expected"], 16) == int.from_bytes(raw[i:i+4], "big")
        assert int(row["replacement"], 16) == int.from_bytes(fitted[i:i+4], "big")
    truth = struct.unpack(">224I", slot)
    assert tuple(bound_blob(fitted, bindings)) == truth
    visited, expected = guest.replay(truth)
    with patch.object(guest, "Burst", Burst):
        seen, traces = guest.replay(bound_blob(raw, refs))
    assert traces == expected and len(traces) == 128
    assert seen == visited and len(seen) == 220
    guest.ElevatedBurstTests.setUpClass()
    guest.ElevatedBurstTests("test_guest").test_guest()
    guest.ElevatedBurstTests("test_native").test_native()
    print("Elevated burst passed both call sites, 128 guest traces and SDK32 checks.")


if __name__ == "__main__":
    verify()
