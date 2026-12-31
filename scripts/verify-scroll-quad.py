"""Require an unguarded scrolling quad and replay the retail display-list cases."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_scroll_quad import ENTRY, ScrollQuadTests, replay

NAME = "func_150D1810"
TARGET = "build/src/game/generated_FECC0.c.o"


def verify(raw, fitted, ledger):
    with ledger.open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    assert len(code) == 804 and len(refs) == 28
    assert (code, refs) == payload(fitted, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    addresses = {name: info[1] for _, name, info, _ in symbol_rows(elf) if name}
    assert addresses[NAME] == ENTRY
    words = bound_blob(code, refs, addresses)
    at = elf_slot_offset(elf, ENTRY, 804)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert struct.pack(">201I", *words) == elf[at:at+804] == rom[0xFECC0:0xFEFE4]
    assert struct.unpack_from(">I", rom, 0x22DCA0)[0] == ENTRY
    assert rom[0xFEFE4:0xFEFF0] == bytes(12)
    seen, count = replay(words)
    assert count == 280 and seen == set(range(ENTRY, ENTRY+804, 4))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {TARGET}.compact " in line]
    with tempfile.TemporaryDirectory() as tmp:
        raw = Path(tmp) / "quad.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        verify(raw, GAME / TARGET, GAME / "retail_word_patches.us.csv")
    ScrollQuadTests("test_native").test_native()
    print("201 direct words, 28 relocations, 280 guest cases, three native profiles, four mutations passed")
