"""Check the isolated type 46 updater profile against the US build."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments import game_type46_record_update_150c5568_match as fixture
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

NAME = "func_150C5568"
SOURCE = "src/game/generated_F2820.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if f" -o {OBJECT}.paired.compact " in line]
    assert "-Wab,-nosymregs" in command and command[-1] == SOURCE
    raw = folder / "paired.o"
    subprocess.run([*command[:-2], raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(code) == len(fitted) == 316
    assert refs == bindings == {
        84: [("R_MIPS_HI16", "D_80088760")],
        92: [("R_MIPS_LO16", "D_80088760")],
        264: [("R_MIPS_26", "func_15143E64")],
        292: [("R_MIPS_26", "func_1516972C")],
    }
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert not rows and code == fitted

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == fixture.ENTRY
    start = elf_slot_offset(elf, fixture.ENTRY, 316)
    retail = (GAME / "conker.us.bin").read_bytes()[fixture.ROM:fixture.ROM+316]
    assert struct.pack(">79I", *bound_blob(fitted, refs, symbols)) == elf[start:start+316] == retail

    # Compile the production body using the same SDK32 boundary as the callback tests.
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_150C5568(u8 *owner) {")
    body = source[start:source.index("\n}", start)+2]
    src = folder / "distance.c"
    src.write_text(fixture.ISOLATED_HEADER + body + "\n")
    obj = folder / "distance.o"
    subprocess.run([*native_command("-O2"), "-include", GAME / "include/cbfd_function_names.h",
                    "-c", src, "-o", obj], cwd=GAME.parent, check=True)
    names = subprocess.check_output(["nm", "-g", "--defined-only", obj], text=True).split()
    assert "updateType46Distance" in names and NAME not in names
    print("79 direct words, four bindings, zero guards and native alias verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
