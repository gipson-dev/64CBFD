"""Check the direct line callback dispatcher against the US image."""
import csv
import json
import os
import shutil
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_176A00.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_1514C470"


def verify(tmp, objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 520 and raw == fitted
    assert len(refs) == 2 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1514C470
    pos = elf_slot_offset(elf, symbols[NAME], 520)
    assert struct.pack(">130I", *bound_blob(raw, refs, symbols)) == elf[pos:pos+520] == rom[0x179920:0x179B28]

    # Replay the original guest and SDK32 fixtures with current build inputs.
    (tmp / "original-target.bin").write_bytes(rom[0x179920:0x179B28])
    shutil.copyfile(obj, tmp / "selected-v10-owner.o")
    shutil.copyfile(GAME / TARGET, tmp / "selected-v10-generated.o")
    shutil.copyfile(GAME / UNIT, tmp / "selected-source-v10.c")
    with patch.dict(os.environ, {"CBFD_LINE_DISPATCH_1514C470_ELF": str(GAME / "build/conker.us.elf")}):
        from tools.tests import game_line_dispatch_1514c470_match_native as native
        from tools.tests import game_line_dispatch_1514c470_match_guest as guest
    assert guest.SYMBOL_ELF == GAME / "build/conker.us.elf"
    with patch.object(guest, "O", tmp), patch.object(native, "O", tmp):
        original, direct, padded = guest.streams()
        assert original == direct == padded
        (tmp / "selection-v10.json").write_text(json.dumps({"passed": original == direct == padded}))
        guest.main()
        native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as objects, tempfile.TemporaryDirectory(dir=GAME / "build") as results:
        verify(Path(results), Path(objects))
