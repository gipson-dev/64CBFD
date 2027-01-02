"""Check the direct radial callback dispatcher against the US image."""
import csv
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
from tools.tests import game_radial_dispatch_1514c2f0_native as native
from tools.tests import game_radial_dispatch_1514c2f0_oracle as guest
from tools.tests import game_radial_dispatch_1514c2f0_connected as connected

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_176A00.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_1514C2F0"


def verify(tmp, objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 384 and raw == fitted
    assert len(refs) == 4 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1514C2F0
    pos = elf_slot_offset(elf, symbols[NAME], 384)
    assert struct.pack(">96I", *bound_blob(raw, refs, symbols)) == elf[pos:pos+384] == rom[0x1797A0:0x179920]

    shutil.copyfile(obj, tmp / "independent-selected.o")
    shutil.copyfile(GAME / UNIT, tmp / "selected-source.c")
    # Feed the fitted object to the historical harness in place of its
    # 17 substitutions. The independent raw object is already identical.
    def direct(data, bindings):
        assert data == raw and bindings == refs
        return fitted, links

    with patch.object(guest.p, "out", tmp), patch.object(guest.n, "normalize", direct):
        report = guest.main()
        assert report["cases"] == 900 and report["visited_words"] == 96
        assert connected.main()["cases"] == 512
        native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as objects, tempfile.TemporaryDirectory(dir=GAME / "build") as results:
        verify(Path(results), Path(objects))
