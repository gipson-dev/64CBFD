"""Check the direct IDO asset walker with the existing retail and native fixtures."""

import csv
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME

from tools.tests import test_game_asset_block_walker_match as w


def main():
    m = w.match
    obj = "build/src/game/generated_42DC0.c.o"
    with (GAME / "retail_word_patches.us.csv").open() as fp:
        assert not any(r["function"] == m.FUNCTION for r in csv.DictReader(fp))
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    args = shlex.split(
        next(line for line in plan.splitlines() if f" -o {obj}.compact " in line)
    )
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp:
        t = w.AssetBlockWalkerTests()
        t.out = Path(tmp)
        raw = t.out / "raw.o"
        subprocess.run(
            [*args[:-2], raw.relative_to(GAME), args[-1]], cwd=GAME, check=True
        )
        t.root = GAME.parent
        original = w.view_setup.ViewListSetupTests.original.__func__(
            t, "walker-original", (t.root / m.ASM).read_text(), m.FUNCTION
        )
        t.blobs = [m.function_blob(p) for p in (original, raw, GAME / obj)]
        code, refs = t.blobs[1]
        assert (code, refs) == t.blobs[2] and len(code) == 280 and len(refs) == 6
        t.rom = (GAME / "conker.us.bin").read_bytes()
        t.retail = list(struct.unpack_from(">70I", t.rom, m.ROM))
        t.images = [t.retail] + [m.bound_blob(*b, w.g.SYMS) for b in t.blobs[1:]]
        assert list(t.images[0]) == list(t.images[1]) == list(t.images[2])
        assert list(m.bound_blob(*t.blobs[0], w.g.SYMS)) == t.retail
        t.test_02_live_reference_argument_widths_and_byte_steps()
        t.test_03_output_table_home_aliases_and_fault_prefixes()
        t.test_04_original_consumer_texture_expansion()
        t.test_05_original_startup_window_ignores_void_return()
        # Use the current typed consumer and the live walker in the old native fixture.
        source = (GAME / args[-1]).read_text()
        body = source[source.index("void func_15015920(") :].split("\n}", 1)[0] + "\n}"
        program = w.native.program

        def current_program():
            text, n, names = program()
            old = w.candidate.SELECTED.replace(m.FUNCTION, "selected")
            assert text.count(old) == 1
            text = text.replace(old, body.replace(m.FUNCTION, "selected"))
            text = text.replace(
                "s32 func_15015A38();", "void func_15015A38(u8 *, s32, s32);"
            )
            text = text.replace(
                "s32 func_15015A38(u8*", "void func_15015A38(u8*"
            ).replace("return (s32)0xFEDCBA98u;", "return;")
            return text, n, names

        with patch.object(w.native, "program", current_program):
            t.test_07_native32_exact_deltas_ABI_and_controls()
        for p in sorted(t.out.glob("*.json")):
            print(p.stem, json.loads(p.read_text()))


if __name__ == "__main__":
    main()
