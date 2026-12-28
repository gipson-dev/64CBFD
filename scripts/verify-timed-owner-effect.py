#!/usr/bin/env python3
"""Check the timed owner effect and its callback using current linked providers."""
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
from tools.tests import game_timed_owner_effect_150bdf0c_match_guest as guest
from tools.tests import game_timed_owner_effect_150bdf0c_match_native as native
from tools.tests import game_timed_owner_effect_150bdf0c_match_callback as callback

GAME = ROOT / "conker"
ENTRY = 0x150BDF0C
NAME = "func_150BDF0C"
SOURCE = "src/game/generated_EB340.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 580)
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
    assert len(raw) == 568 and len(fitted) == 580 and len(refs) == len(bindings) == 14
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff10")
    assert len(guards) == 7 and sum(bool(row["insert_after"]) for row in guards) == 3
    truth = struct.unpack(">145I", slot)
    assert tuple(bound_blob(fitted, bindings, guest.SYMBOLS)) == truth
    words = tuple(bound_blob(raw, refs, guest.SYMBOLS))
    rebuilt = list(words)
    for row in sorted(guards, key=lambda r: int(r["offset"], 0), reverse=True):
        i = int(row["offset"], 0) // 4
        assert rebuilt[i] == int(row["expected"], 0)
        rebuilt[i] = int(row["replacement"], 0)
        if row["insert_after"]:
            rebuilt.insert(i+1, int(row["insert_after"], 0))
    assert tuple(rebuilt) == truth

    def data(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        return elf[pos:pos+size]

    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        inventory = folder / "inventory-v3"
        inventory.mkdir()
        for name, addr, size in (("func_150ADA20", guest.RI, 72),
                                 ("func_150ADA68", guest.RF, 100),
                                 ("func_1515548C", guest.CREATE, 216),
                                 ("memcpy", guest.COPY, 44)):
            code = data(addr, size)
            if addr == guest.COPY:
                assert code == rom[0x22EC0:0x22EC0+size]
            else:
                assert code == linked(addr, size)
            (inventory / (name + ".bin")).write_bytes(code)
        table = data(callback.UPDATES, 98*4)
        assert struct.unpack_from(">I", table, 79*4)[0] == ENTRY
        (folder / "original-callback-table-v12.bin").write_bytes(table)
        (folder / "func_15149264-original-v12.bin").write_bytes(linked(guest.PARENT, 180))
        (folder / "candidate-v5.c").write_bytes((GAME / SOURCE).read_bytes())
        with patch.object(guest, "O", folder), patch.object(callback, "O", folder), \
                patch.object(native, "O", folder), patch.object(native, "B", ROOT), \
                patch.object(guest, "B", ROOT):
            guest.providers.cache_clear()
            guest.scale_capture.cache_clear()
            # The raw frame now uses the same argument locations as retail.
            for cases, machine in ((guest.cases, guest.Machine),
                                   (callback.parent_cases, callback.ParentMachine)):
                corpus = list(cases())
                for case in corpus:
                    for program in (truth, words):
                        machine(program, case, False).run().verify()
                print(machine.__name__, len(corpus), flush=True)
            source, services, harness, count = native.prepare()
            for opt in ("-O0", "-O2", "-O3"):
                result = native.run_native(source, services, harness, "timed" + opt, opt)
                assert result["exit_code"] == 0, result
                print("SDK32", opt, count)


if __name__ == "__main__":
    verify()
