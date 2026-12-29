"""Verify the full debris compiler output and replay live guest and native cases."""
import csv
import hashlib
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_six_piece_debris_match import SixPieceDebrisMatchTests, source


def verify(test, folder):
    name = "func_15170B90"
    obj = "build/src/game/generated_19E040.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and f" -o {obj}.compact " in line]
    raw = folder / "debris.o"
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    test.assertIn("--rodata-symbol D_800A6F94", plan)
    fitted, bindings = payload(GAME / obj, name)
    # Cover every word and binding, including formerly redundant CSV rows.
    digest = hashlib.sha256(code + json.dumps(sorted(refs.items())).encode()).hexdigest()
    test.assertEqual(digest, "c927179fe3685bc60d50b2a8de75060bf91b7d62e5a66ab09a8cc71b9ff5d3bc")
    test.assertEqual((len(code), len(fitted), len(refs)), (820, 820, 21))
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    offsets = [int(row["offset"], 0) for row in rows]
    test.assertEqual(len(offsets), 25)
    # Compare against the same retail base used by the production padder.
    refs = {i: [(kind, "D_800A6F94" if symbol == ".rodata" else symbol)
                for kind, symbol in entries] for i, entries in refs.items()}
    changes = [i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    test.assertEqual(changes, offsets)
    for row, i in zip(rows, offsets):
        for key, data, table in (("expected", code, refs), ("replacement", fitted, bindings)):
            test.assertEqual(int(row[key], 0), struct.unpack_from(">I", data, i)[0])
            label = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, []))
            test.assertEqual(row[key + "_relocations"], label or "-")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    test.root = GAME.parent
    test.out = folder
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.truth = list(struct.unpack_from(">205I", test.rom, 0x19E040))
    test.words = bound_blob(fitted, bindings, symbols)
    test.raw_words = bound_blob(code, refs, symbols)
    test.assertEqual(test.words, test.truth)
    offset = elf_slot_offset(elf, 0x15170B90, 820)
    test.assertEqual(list(struct.unpack_from(">205I", elf, offset)), test.truth)

    text = (GAME / command[-1]).read_text()
    start = text.index("void func_15170B90(")
    body = text[start:text.index("\n}", start) + 2]
    test.test_03_all_96_bytes_literal_and_raw_provider_observations()
    test.test_04_fired_literal_fault_prefixes_and_retained_pointer_mutations()
    # Use the live packet layout and helper prototypes with the SDK32 fixtures.
    declarations = text[text.index("typedef struct DebrisKinds19E040"):
                        text.index("typedef struct TableDebris19E040")]
    with patch.object(source, "SELECTED", body), patch.object(source, "DECLARATIONS", declarations):
        test.test_07_native32_initialized_bytes_seeded_holes_and_void_ring_ABI()
    for receipt in sorted(folder.glob("qualification-*.json")):
        print(receipt.name, receipt.read_text()[:300])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(SixPieceDebrisMatchTests(), Path(tmp))
