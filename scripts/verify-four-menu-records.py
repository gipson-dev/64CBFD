"""Verify the direct US four-record menu build and command 10 behavior."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_menu_four_records_150b791c_oracle as guest
from tools.tests import game_menu_four_records_150b791c_native as native

FUNCTION = "func_150B791C"
SOURCE = "src/game/generated_E4070.c"


def verify(raw, fitted, ledger, source, tmp):
    code, refs = payload(raw, FUNCTION)
    assert len(code) == 548 and len(refs) == 17
    assert (code, refs) == payload(fitted, FUNCTION)
    with ledger.open() as stream:
        assert not any(row["function"] == FUNCTION for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[FUNCTION] == guest.ENTRY
    offset = elf_slot_offset(elf, guest.ENTRY, len(code))
    slot = (GAME / "conker.us.bin").read_bytes()[0xE4DCC:0xE4FF0]
    words = list(bound_blob(code, refs, symbols))
    assert struct.pack(">137I", *words) == slot == elf[offset:offset+548]

    seen = set()
    cases = list(guest.cases())
    for case in cases:
        seen.update(guest.verify(words, case).visits)
    assert set(range(guest.ENTRY, guest.ENTRY + 548, 4)) <= seen
    print(len(cases), "menu cases, 137 direct words, no guards")

    # Run the historical fixtures with the current US image and source.
    text = source.read_text()
    start = text.index("void " + FUNCTION + "(void) {")
    (tmp / "proposed-owner.c").write_text(text)
    (tmp / "candidate.body").write_text(text[start:text.index("\n}", start)+2])
    with patch.multiple(guest, p=tmp, f=GAME.parent, streams=lambda: [("direct", words)]):
        from tools.tests import game_menu_four_records_150b791c_callers as callers
        assert callers.main()["passes"]
        assert native.main()["passes"]


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if line.endswith(" -o " + obj + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "menu.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / obj, GAME / "retail_word_patches.us.csv", GAME / SOURCE, tmp)
