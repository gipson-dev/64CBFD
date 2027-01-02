"""Replay the region callback with the installed IDO compact and fitted objects."""
import csv
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
GAME = ROOT / "conker"
UNIT = Path("src/game/generated_F4D20.c")
FN = "func_150C79BC"


def verify(source, raw, fitted, ledger):
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder)
        os.environ["CBFD_REGION_MOTION_CALLBACK_150C79BC_OUT"] = folder
        from tools.tests import game_region_motion_callback_150c79bc_match_roles as roles
        from tools.tests import game_region_motion_callback_150c79bc_match_guest as guest
        from tools.tests import game_region_motion_callback_150c79bc_match_callers as callers
        from tools.tests import game_region_motion_callback_150c79bc_match_native as native

        assert roles.O == out
        screen = runpy.run_path(str(ROOT / "scripts/screen-ido-passes.py"))
        with ledger.open() as stream:
            rows = [r for r in csv.DictReader(stream) if r["function"] == FN]
        words = screen["body"](raw, FN)
        target = screen["body"](fitted, FN)
        assert len(words) == len(target) == 181
        assert sum(a != b for a, b in zip(words, target)) == len(rows) == 77
        assert screen["edited_body"](words, rows, FN) == target

        # Undo the independent coordinate loads, conversions and gate address
        # hoist before applying the original register and stack-role proof.
        order = list(range(181))
        order[15:65] = [16, 15, 22, 18, 17, 20, 25, 19, 23, 24, 27, 21, *range(28, 65), 26]
        assert sorted(order) == list(range(181))
        stream_words, bindings = [], {}
        for i, j in enumerate(order):
            word, refs = words[j]
            if word >> 26 in (1, 4, 5, 6, 7, 20, 21, 22, 23):
                dest = j + 1 + ((word & 65535) ^ 32768) - 32768
                if i in (27, 40):
                    assert dest == 65
                    dest = 64  # The prior gate-address load preceded the flag read.
                else:
                    dest = order.index(dest)
                word = (word & 0xffff0000) | ((dest - i - 1) & 65535)
            stream_words.append(word)
            if refs:
                bindings[i * 4] = list(refs)
        data, refs = roles.normalize(struct.pack(">181I", *stream_words), bindings)
        assert [(w[0], tuple(refs.get(i*4, ())))
                for i, w in enumerate(struct.iter_unpack(">I", data))] == target

        # The historical harness uses these filenames for its three inputs.
        shutil.copyfile(raw, roles.RAW)
        shutil.copyfile(source, roles.SELECTED)
        shutil.copyfile(fitted, out / "selected-v26-generated.o")
        rom = (GAME / "conker.us.bin").read_bytes()
        (out / "original-target.bin").write_bytes(rom[0xF4E6C:0xF5140])
        (out / "original-caller.bin").write_bytes(rom[0x1A1EA8:0x1A1F54])
        original, _, linked = guest.variants()
        assert original == linked
        guest.main()
        callers.main()
        native.main()


if __name__ == "__main__":
    obj = GAME / "build" / (str(UNIT) + ".o")
    screen = runpy.run_path(str(ROOT / "scripts/screen-ido-passes.py"))
    [(name, command, _)] = screen["jobs"]([FN], True)
    assert name == FN and command[-1] == str(UNIT) and command[-3] == "-o"
    with tempfile.TemporaryDirectory() as folder:
        raw = Path(folder) / "region.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *command[:-2], raw, UNIT],
                       cwd=GAME, check=True)
        verify(GAME / UNIT, raw, obj, GAME / "retail_word_patches.us.csv")
