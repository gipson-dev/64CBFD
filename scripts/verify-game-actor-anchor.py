"""Check the actor anchor using the production recipe and Note 2246 oracles."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_actor_anchor_15060be0_callers as callers
from tools.tests import game_actor_anchor_15060be0_oracle as guest


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15060BE0"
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
    assert refs == bindings and len(refs) == 4
    assert len(code) == len(padded) == 372
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert not rows and code == padded

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    target = bound_blob(code, refs)
    assert struct.pack(">93I", *target) == rom[0x8E090:0x8E204] == elf[pos:pos+372]
    assert callers.census()["caller_windows_qualified"] == 0
    seen = set()
    cases = guest.cases()
    prefixes = 0
    for case in cases:
        m = guest.run(target, case)
        seen.update((pc - guest.ENTRY) // 4 for pc in m.visits if guest.ENTRY <= pc < guest.ENTRY + 372)
        prefixes += m.prefix is not None
    # Branch-likely 28 executes 29 and jumps to 54. Branch 51 skips 53.
    assert seen == set(range(93)) - {53}
    assert target[29] == target[53] and target[28] == 0x45030019 and target[51] == 0x10000005
    print(len(cases), "guest cases including", prefixes, "invalid conversion prefixes")
    for low in (0, 0x7FFC, 0x8000, 0xFFFC):
        syms = {"D_800C3E90": 0x80300000 + low, "D_800D1C90": 0x80400000 + (low ^ 0x8000)}
        rebased = bound_blob(code, refs, syms)
        for c in (guest.Case(), guest.Case(identity=255, sparse=True), guest.Case(alias=2), guest.Case(alias=4)):
            guest.run(rebased, c, syms, guest.ENTRY + 0x40000)
    print("93 words matched, 92 executed and 16 rebased cases passed.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
