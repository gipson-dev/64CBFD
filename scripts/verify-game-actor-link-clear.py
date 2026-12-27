"""Check the actor link clearer using the production recipe and Note 2821 oracles."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from unittest.mock import patch
from tools.tests import game_actor_slot_link_clearer_15060d54_guest as guest


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15060D54"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)
    assert refs == bindings and len(refs) == 14
    assert len(code) == len(padded) == 468
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert not rows and code == padded

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    assert all(sym == "D_800CC2D0" for group in refs.values() for _, sym in group)
    target = tuple(bound_blob(code, refs))
    retail = struct.unpack_from(">117I", rom, 0x8E204)
    assert target == retail == struct.unpack_from(">117I", elf, pos)
    images = [("retail", retail), ("compiler", target)]
    seen = set()
    for count, case in enumerate(guest.corpus(), 1):
        models = guest.compare(case, images)
        seen.update(models[1].visits)
    assert count == 724 and len(seen) == 97
    assert guest.fault_prefixes(images) == 394

    # Exercise the real call and delay slot with the removed actor in S1.
    parent = 0x15060F28
    offset = parent - 0x15000000 + 0x2D4B0
    caller = rom[offset:offset + 704]
    start = elf_slot_offset(elf, parent, len(caller))
    assert caller == elf[start:start + len(caller)]
    (tmp / "original-func_15060F28.bin").write_bytes(caller)
    with patch.object(guest.r, "O", tmp):
        assert guest.caller_cases(images) == 8
    print("117 words, 14 relocations, 724 cases, 394 fault-prefix runs and eight caller cases passed.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
