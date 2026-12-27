"""Verify both forms of the attachment emission loop and replay the particle ring."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import test_game_horizontal_strip_1519d9f4_study as strip
from tools.tests.test_game_attachment_producer_1519d454 import AttachmentProducerTest, ENTRY
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob


def verify(test):
    game = GAME
    unit, name = "1CA420", "func_1519D454"
    offsets = [297 * 4, 298 * 4]
    elf = (game / "build/conker.us.elf").read_bytes()
    start = elf_slot_offset(elf, ENTRY, 1440)
    retail = (game / "conker.us.bin").read_bytes()[0x1CA904:0x1CAEA4]
    test.assertEqual(elf[start:start + 1440], retail)
    obj = f"build/src/game/generated_{unit}.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=game, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "attachment.o"
        subprocess.run([*command[:-2], raw, command[-1]], cwd=game, check=True)
        code, refs = payload(raw, name)
        renderer = payload(raw, "func_1519D9F4")
    fitted, bindings = payload(game / obj, name)
    test.assertEqual((len(code), len(fitted), len(refs)), (len(retail), len(retail), 12))
    with (game / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    test.assertEqual([int(row["offset"], 0) for row in rows], offsets)
    changes = [i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    test.assertEqual(changes, offsets)
    for row, i in zip(rows, offsets):
        for key, data, table in (("expected", code, refs), ("replacement", fitted, bindings)):
            test.assertEqual(int(row[key], 0), struct.unpack_from(">I", data, i)[0])
            label = "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(i, []))
            test.assertEqual(row[key + "_relocations"], label or "-")
    # IDO moves the cursor load into a taken-only delay slot. Retail
    # branches back to that load and leaves its ordinary delay slot empty.
    test.assertEqual(struct.unpack_from(">II", code, 297 * 4), (0x4503FF93, 0x8238002E))
    test.assertEqual(struct.unpack_from(">II", fitted, 297 * 4), (0x4501FF92, 0))
    test.assertEqual(struct.unpack_from(">I", fitted, 188 * 4)[0], 0x8238002E)
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    fmt = f">{len(code) // 4}I"
    test.assertEqual(struct.pack(fmt, *bound_blob(fitted, bindings, symbols)), retail)
    raw_code = struct.pack(fmt, *bound_blob(code, refs, symbols))
    linked = test.replay()
    test.assertEqual(len(linked), 16)
    test.assertEqual(linked, test.replay(raw_code))
    # A scope change in the producer can change the next routine's allocation.
    body = struct.pack(">512I", *bound_blob(*renderer, symbols))
    test.assertEqual(hashlib.sha256(body).hexdigest(), strip.BOUND)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder, patch.object(strip, "OUT", Path(folder)):
        (Path(folder) / "bound.bin").write_bytes(body)
        strip.HorizontalStripStudy().test_z_dispatch()
    print("Renderer fingerprint and dispatch passed")
    print("360 words, 12 relocation sites, two loop guards, 16 paired guest cases passed")


if __name__ == "__main__":
    verify(AttachmentProducerTest())
