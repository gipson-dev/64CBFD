"""Check the direct actor command callback, including dispatcher and alias cases."""
import csv
import hashlib
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import tempfile
from unittest.mock import patch

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_actor_command_payload_oracle as model

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_FF0E0.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_150D1F6C"


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = tmp / "selected-final.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert (raw, refs) == payload(GAME / TARGET, NAME)
    assert len(raw) == 232 and len(refs) == 3
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == model.ENTRY
    pos = elf_slot_offset(elf, model.ENTRY, 232)
    code = struct.pack(">58I", *bound_blob(raw, refs, symbols))
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0xFF41C)
        assert code == elf[pos:pos+232] == image.read(232)

    # Rebuild the reference independently from the retained disassembly.
    assembly = (GAME / "asm/FF0E0.s").read_text()
    start = assembly.index("glabel " + NAME)
    stop = assembly.index("\n", assembly.index("endlabel " + NAME, start))
    asm = tmp / "reference.s"
    asm.write_text(assembly[:assembly.index("glabel ")] + assembly[start:stop] +
                   f"\n.type {NAME}, @function\n.size {NAME}, .-{NAME}\n")
    ref = tmp / ("original-" + NAME + ".o")
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-mabi=32",
                    "-I", "include", "-o", ref, asm], cwd=GAME, check=True)
    shutil.copyfile(GAME / TARGET, tmp / "qualified-padded.o")
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(struct260 *actor,")
    body = source[start:source.index("\n}", start)+2]
    with patch.object(model, "o", tmp), patch.object(model.source, "SELECTED", body):
        assert struct.pack(">58I", *model.linked(ref, "reference-check")) == code
        print(model.guest_suite())
        # Use the live retail input for the dispatcher, independent of the old guard snapshot.
        retail = (GAME / "conker.us.bin").read_bytes()
        assert hashlib.sha256(retail).hexdigest() == "f2ce85ad021adccf773bc62f847b4818bca5227bfdd5d14433231f8c663fd382"
        with patch.object(model.source, "snapshot", return_value={"conker/conker.us.bin": retail}):
            print(model.caller_suite())
        print(model.native_suite())


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
