"""Verify the quad join, loop guards and original slot against fresh IDO output."""
import argparse
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
import unittest

from verify_ido_slots import GAME
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob


def verify(test, symbolic):
    game = GAME
    unit, name = "FA360", "func_150CD59C"
    elf = (game / "build/conker.us.elf").read_bytes()
    start = elf_slot_offset(elf, 0x150CD59C, 604)
    retail = (game / "conker.us.bin").read_bytes()[0xFAA4C:0xFAA4C + 604]
    test.assertEqual(elf[start:start + 604], retail)
    obj = f"build/src/game/generated_{unit}.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=game, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "quad.o"
        subprocess.run([*command[:-2], raw, command[-1]], cwd=game, check=True)
        code, refs = payload(raw, name)

    fitted, bindings = payload(game / obj, name)
    test.assertEqual((len(code), len(fitted), len(refs)), (len(retail), len(retail), 5))
    with (game / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    offsets = [int(row["offset"], 0) for row in rows]
    test.assertEqual(len(offsets), 48)
    test.assertEqual(min(offsets), 75 * 4)
    test.assertEqual(max(offsets), 140 * 4)
    changes = [i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    test.assertEqual(changes, offsets)
    for row, i in zip(rows, offsets):
        for key, data, table in (("expected", code, refs), ("replacement", fitted, bindings)):
            test.assertEqual(int(row[key], 0), struct.unpack_from(">I", data, i)[0])
            label = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, []))
            test.assertEqual(row[key + "_relocations"], label or "-")
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    original = struct.unpack(">151I", retail)
    raw_words = tuple(bound_blob(code, refs, symbols))
    test.assertEqual(tuple(bound_blob(fitted, bindings, symbols)), original)
    # Both buffer paths must set the same FP zero before joining at the width load.
    test.assertEqual(raw_words[:75], original[:75])
    test.assertEqual(raw_words[40], 0x4480A000)
    test.assertEqual(raw_words[43], raw_words[40])
    test.assertEqual(raw_words[45], 0xC604002C)
    test.assertEqual(raw_words[141:], original[141:])
    print("151 words, five bindings, 48 remaining guards and linked slot verified")
    if symbolic:
        # The historical proof imports the frozen n385 symbol table.
        from tools.tests.game_transformed_quad_150cd59c_match_symbolic import prove
        paths, _ = prove(original, raw_words)
        test.assertEqual(len(paths), 8)
        print("All eight symbolic buffer, freshness and motion paths passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--symbolic", action="store_true",
                        help="also run the n385 proof (requires the local frozen baseline)")
    verify(unittest.TestCase(), parser.parse_args().symbolic)
