"""Verify the direct effect contact callback against the installed build and US image."""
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
from tools.experiments import game_effect_contact_1515a78c_match as match
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_185560.c.o"
NAME = "func_1515A78C"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "contact.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 404 and len(refs) == 12
    assert (raw, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert not any(row["function"] == NAME for row in csv.DictReader(table))

    rom = (GAME / "conker.us.bin").read_bytes()
    image = GAME / "build/conker.us.elf"
    elf = image.read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x1515A78C
    for addr, length in [(symbols[NAME], 404), (0x15130A0C, 68)]:
        offset = addr - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, addr, length)
        assert elf[pos:pos+length] == rom[offset:offset+length]

    # Reuse the original dispatcher and provider models with live symbol addresses.
    baseline = tmp / "baseline/conker/build/conker.us.elf"
    baseline.parent.mkdir(parents=True)
    baseline.symlink_to(image)
    source = (GAME / cmd[-1]).read_text()
    start = source.index("s32 " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(match, "OUT", tmp), patch.dict(match.MANIFEST, body=body):
        from tools.tests import game_effect_contact_1515a78c_guest as guest
        from tools.tests import game_effect_contact_1515a78c_native as native

        programs = dict(raw=bound_blob(raw, refs, symbols),
                        fitted=bound_blob(*payload(GAME / OWNER, NAME), symbols),
                        linked=struct.unpack_from(">101I", elf, elf_slot_offset(elf, symbols[NAME], 404)),
                        retail=struct.unpack_from(">101I", rom, 0x187C3C))
        assert len({tuple(words) for words in programs.values()}) == 1
        with patch.object(guest, "streams", return_value=programs):
            report = guest.main()
            assert report["cases_per_stream"] == 804
            assert report["unexecuted_original_words"] == [19, 55]
            assert guest.faults()["padded_retail_full_state_and_dispatched_access_prefix_triples"] == 137
            caller = guest.callers()
            assert caller["cases_per_stream"] == 32 and caller["callback_called"] == 8
        result = native.main()
        assert len(result["effective_source_controls"]) == 14
        assert set(result["profiles"]) == {"-O0", "-O2", "-O3"}
        assert all(row["cases"] == 804 for row in result["profiles"].values())


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
