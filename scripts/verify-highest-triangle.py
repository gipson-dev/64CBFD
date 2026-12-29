"""Rebuild the highest triangle query and check every US instruction and binding."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_highest_height_150450cc_oracle as guest

SOURCE = "src/game/generated_71820.c"
OBJ = "build/" + SOURCE + ".o"
FUNCTION = "func_150450CC"


def compile_owner(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    lines = plan.replace("\\\n", " ").splitlines()
    pre, = [x for x in lines if x.endswith(" > build/" + SOURCE)]
    cc, = [x for x in lines if x.endswith(" -o " + OBJ + ".compact build/" + SOURCE)]
    post, = [x for x in lines if " --post-process " + OBJ + ".compact " in x]
    source, raw = tmp / "query.c", tmp / "query.o"
    with source.open("wb") as out:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
    subprocess.run(shlex.split(cc)[:-2] + [raw, source], cwd=GAME, check=True)
    subprocess.run(shlex.split(post.replace(OBJ + ".compact", str(raw))), cwd=GAME, check=True)
    return raw


def verify(raw):
    code, refs = payload(raw, FUNCTION)
    fitted, bindings = payload(GAME / OBJ, FUNCTION)
    assert len(code) == len(fitted) == 576 and refs == bindings
    differences = [i for i in range(0, 576, 4) if code[i:i+4] != fitted[i:i+4]]
    assert differences == [4 * i for i in (92, 93, 94, 95, 96, 98)]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == FUNCTION]
    assert [int(r["offset"], 0) for r in rows] == differences
    for i, row in zip(differences, rows):
        assert int(row["expected"], 0) == int.from_bytes(code[i:i+4], "big")
        assert int(row["replacement"], 0) == int.from_bytes(fitted[i:i+4], "big")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[FUNCTION] == guest.ENTRY
    start = elf_slot_offset(elf, guest.ENTRY, 576)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0x7257C)
        assert rom.read(576) == elf[start:start+576] == struct.pack(
            ">144I", *bound_blob(fitted, bindings, symbols))

    words = guest.words(raw)
    cases = guest.cases()
    for case in cases:
        context = guest.original_context() if case.real_context else None
        machine = guest.Oracle(words, guest.fixture(case), case, connected=context)
        machine.run()
        guest.check(machine, case)
    print(len(cases), "guest cases, 138 direct words and six cursor guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(compile_owner(Path(directory)))
