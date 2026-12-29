#!/usr/bin/env python3
"""Check the transformed edge pair with the existing edge-effect oracle and SDK32 harness."""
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
from tools.tests import game_actor_edge_effect_150bd740_match_guest as guest
from tools.tests import game_actor_edge_effect_150bd740_match_native as native

GAME = ROOT / "conker"
ENTRY = 0x150BD740
NAME = "func_150BD740"
SOURCE = "src/game/generated_E8C10.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 532)
    call = linked(0x15000000 + 0x19F120 - 0x2D4B0, 8)
    assert struct.unpack_from(">I", call)[0] == 0x0D42F5D0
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
    assert len(raw) == len(fitted) == 532 and len(refs) == len(bindings) == 13
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bd fec8")
    changes = {i for i in range(0, len(raw), 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert refs == bindings
    assert len(guards) == 4
    assert changes == {int(row["offset"], 0) for row in guards}
    assert changes == {4*i for i in (19, 24, 25, 26)}
    truth = struct.unpack(">133I", slot)
    assert tuple(bound_blob(fitted, bindings)) == truth
    words = tuple(bound_blob(raw, refs))
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        inputs = folder / "inventory-v7"
        inputs.mkdir()
        for addr in guest.INPUTS:
            pos = elf_slot_offset(elf, addr, 48)
            (inputs / f"D_{addr:08X}.bin").write_bytes(elf[pos:pos+48])
        (folder / "candidate-v24.c").write_bytes((GAME / SOURCE).read_bytes())
        with patch.object(guest, "O", folder), patch.object(native, "O", folder):
            guest.retail_inputs.cache_clear()
            cases = list(guest.cases())
            for case in cases:
                original = guest.Machine(truth, case).run().verify()
                candidate = guest.Machine(words, case).run().verify()
                assert guest.state(original) == guest.state(candidate), case
            print("Guest cases", len(cases), flush=True)
            source, harness, count = native.prepare()
            for opt in ("-O0", "-O2", "-O3"):
                result = native.run_native(source, harness, "edge" + opt, opt)
                assert result["exit_code"] == 0, result
                print("SDK32", opt, count)


if __name__ == "__main__":
    verify()
