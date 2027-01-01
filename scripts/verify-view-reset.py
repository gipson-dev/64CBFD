"""Verify the view reset with the current compiler, ledger, and US image."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_view_reset_15017640_oracle as guest
from tools.tests import game_view_reset_15017640_native as native
from tools.tests import game_view_reset_15017640_callers as callers
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.pad_generated_object import parse_object

NAME = "func_15017640"
GAME = ROOT / "conker"
UNIT = "src/game_44A90.c"
OBJ = "build/" + UNIT + ".o"


def slot(path):
    data, symbols, refs = parse_object(path)
    start = symbols[NAME]["value"]
    end = start + symbols[NAME]["size"]
    return data[start:end], {pos-start: rows for pos, rows in refs.items()
                             if start <= pos < end}


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {OBJ}.compact " in line]
    raw = tmp / "reset.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = slot(raw)
    fitted, bindings = slot(GAME / OBJ)
    assert len(code) == 328 and len(fitted) == 328
    replay = bytearray(code)
    moved = dict(refs)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [4, 8, 12, 20, 24, 28, 80, 84, 88, 124, 128]
    for row in rows:
        pos = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, pos)[0] == int(row["expected"], 0)
        assert (":".join(refs[pos][0]) if pos in refs else "-") == row["expected_relocations"]
        struct.pack_into(">I", replay, pos, int(row["replacement"], 0))
        if row["replacement_relocations"] != "-":
            moved[pos] = [tuple(row["replacement_relocations"].split(":"))]
    assert replay == fitted and moved == bindings
    source = guest.source
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = elf_slot_offset(elf, source.ENTRY, 336)
    assert elf[offset:offset+336] == rom[source.ROM:source.ROM+336]
    symbols = source.symbols(ROOT)
    truth = list(struct.unpack_from(">82I", rom, source.ROM))
    linked = bound_blob(fitted, bindings, symbols, elf_order=True)
    assert linked == truth
    streams = [(words, source.ENTRY) for words in
               (truth, bound_blob(code, refs, symbols, elf_order=True), linked)]
    text = (GAME / UNIT).read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    with patch.object(source, "BUILD", tmp), patch.object(source, "pointer_body", lambda: body), \
            patch.object(source, "programs", lambda root: streams), \
            patch.object(callers.s, "programs", lambda: streams), patch.object(callers.s, "OUT", tmp):
        guest.main()
        callers.main()
        native.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
