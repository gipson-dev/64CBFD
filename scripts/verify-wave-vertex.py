"""Verify wave vertices, the two stack frames and the original caller."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.experiments import game_wave_vertices_15179db0_match as source
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_wave_vertices_15179db0_native as native
from tools.tests import game_wave_vertices_15179db0_oracle as guest

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_1A7260.c"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert f"--function-object {source.NAME}=" not in plan
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {obj}.compact " in line]
    assert cmd[-1] == UNIT
    raw = tmp / "wave.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = source.payload(raw, source.NAME)
    fitted, bindings = source.payload(GAME / obj, source.NAME)
    assert refs == bindings and len(refs) == 15
    assert len(code) == len(fitted) == 560
    # The arrays end at SP+0x74. The extra eight private bytes are unused.
    # Keep the argument store at the original incoming SP in both frames.
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == source.NAME]
    assert [int(r["offset"], 0) for r in rows] == [0, 4, 556]
    for blob, frame, key in ((code, 0x88, "expected"), (fitted, 0x80, "replacement")):
        words = struct.unpack(">140I", blob)
        assert words[:2] == (0x27BE0000 - frame, 0xAFA40000 + frame)
        assert words[-2:] == (0x03E00008, 0x27BD0000 + frame)
        assert [words[i] & 65535 for i in (41, 42, 43)] == [0x64, 0x6C, 0x5C]
        assert [int(row[key], 0) for row in rows] == [*words[:2], words[-1]]
        assert all(row[key + "_relocations"] == "-" for row in rows)
    assert code[8:-4] == fitted[8:-4]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = list(struct.unpack_from(">140I", rom, source.ROM))
    at = elf_slot_offset(elf, source.ENTRY, source.SIZE)
    assert elf[at:at+source.SIZE] == rom[source.ROM:source.ROM+source.SIZE]
    symbols = {n: guest.SINE if n == "sinf" else int(n.split("_")[1], 16)
               for items in refs.values() for _, n in items}
    programs = [retail, source.bound_blob(code, refs, symbols, elf_order=True),
                source.bound_blob(fitted, bindings, symbols, elf_order=True)]
    assert programs[0] == programs[2]
    assert programs[0][2:-1] == programs[1][2:-1]
    text = (GAME / UNIT).read_text()
    start = text.index("void " + source.NAME + "(")
    body = text[start:text.index("\n}", start)+2]
    with patch.object(source, "BUILD", tmp), patch.object(source, "SELECTED", body), \
            patch.object(guest, "load", return_value=(ROOT, tmp, programs)):
        guest.main()
        native.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
