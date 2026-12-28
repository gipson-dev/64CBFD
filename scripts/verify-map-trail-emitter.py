#!/usr/bin/env python3
"""Check the map trail emitter against the US image, caller and native packet cases."""
import csv
from unittest.mock import patch
from pathlib import Path
import struct
import runpy
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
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
    assert not guards
    base = 'D_800A23F4'
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[base] == guest.RANGE_BASE and symbols['D_800A23F8'] == guest.RANGE_SCALE
    pos = elf_slot_offset(elf, guest.RANGE_BASE, 8)
    constants = bytes.fromhex('40eccccc 4122147b')
    assert elf[pos:pos+8] == rom[0x246EB4:0x246EBC] == constants
    check_pool = runpy.run_path(str(ROOT / "scripts/verify-game-effect-pools.py"))['check_pool']
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "game_131F30.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        check_pool(GAME / obj, base)
        data = (GAME / obj).read_bytes()
        assert data.count(constants) == 1
        for delta in (3, 7, 8):
            changed = bytearray(data)
            changed[data.index(constants) + delta] ^= 1
            (GAME / obj).write_bytes(changed)
            try:
                check_pool(GAME / obj, base)
            except ValueError:
                continue
            raise AssertionError('Changed map trail pool accepted')
        (GAME / obj).write_bytes(data)
        raw, refs = payload(GAME / obj, NAME)
        text = (GAME / SOURCE).read_text()
        start = text.index("void func_151058B4(MapTrailRecord131F30 *record) {")
        body = text[start:text.index("\n}", start) + 2]
        original_fixture = guest.fixture

        def retail_range(case):
            memory = original_fixture(case)
            for i, byte in enumerate(constants):
                memory[guest.RANGE_BASE + i] = byte
            return memory

        with patch.object(guest, "fixture", retail_range), patch.object(native.source, "FRAGMENT", body):
            report = native.native_checks(Path(temp), literal_range="10.13f + 7.3999996f")
        print("SDK32", report["cases_each_positive_profile"], report["controls"])

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 788 and len(refs) == len(bindings) == 25
    assert raw == fitted and raw[:4] == bytes.fromhex("27bdff10")
    translated = {i: [(kind, base if sym == '.rodata' else sym) for kind, sym in rows]
                  for i, rows in refs.items()}
    assert translated == bindings
    assert [i for i, rows in refs.items() if any(n == '.rodata' for _, n in rows)] == [380, 388, 392, 400]
    truth = struct.unpack(">197I", slot)
    words = bound_blob(raw, refs, {**symbols, '.rodata': symbols[base]})
    assert tuple(words) == tuple(bound_blob(fitted, bindings, symbols)) == truth
    # Retain the synthetic one-ULP variant as a separate MIPS memory test.
    print("synthetic", guest.guest_checks(truth, words, direct=True))
    with patch.object(guest, "fixture", retail_range):
        print("retail", guest.guest_checks(truth, words, direct=True))
        print("caller", guest.caller_checks(truth, words, ROOT))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    verify()
