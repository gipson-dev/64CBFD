"""Verify the inverse-motion constructor against the installed build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_inverse_motion_151a4638_callers as callers
from tools.tests import game_inverse_motion_151a4638_native as native
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1D0840.c.o"
NAME = "func_151A4638"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "motion.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 516 and len(refs) == 10
    assert (raw, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert not any(row["function"] == NAME for row in csv.DictReader(table))

    rom = (GAME / "conker.us.bin").read_bytes()
    image = GAME / "build/conker.us.elf"
    elf = image.read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151A4638
    for addr, length in [(symbols[NAME], 516), (0x151342BC, 261 * 4)]:
        offset = addr - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, addr, length)
        assert elf[pos:pos+length] == rom[offset:offset+length]

    guest = callers.g
    factory = callers.cmod
    source = (GAME / cmd[-1]).read_text()
    assert guest.source.PIN["declarations"] in source
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    programs = dict(raw=bound_blob(raw, refs, symbols),
                    fitted=bound_blob(*payload(GAME / OWNER, NAME), symbols),
                    linked=struct.unpack_from(">129I", elf, elf_slot_offset(elf, symbols[NAME], 516)),
                    retail=struct.unpack_from(">129I", rom, 0x1D1AE8))
    assert len({tuple(words) for words in programs.values()}) == 1
    with (patch.object(guest, "programs", return_value=programs),
          patch.object(guest, "O", tmp), patch.object(factory, "O", tmp),
          patch.object(callers, "O", tmp), patch.object(native, "O", tmp),
          patch.dict(guest.source.PIN, body=body)):
        report = guest.main()
        assert not any(report["FP_order_disagreements"].values())
        assert report["cases_per_stream"] == 2112
        assert all(count == 129 for count in report["words_visited"].values())
        assert factory.main()["cases_per_stream"] == 192
        assert callers.main()["cases_per_stream"] == 576
        result = native.main()
        assert result["cases_per_profile"] == 2112 and len(result["runs"]) == 10


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
