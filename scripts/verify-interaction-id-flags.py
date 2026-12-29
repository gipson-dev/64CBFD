"""Check the interaction ID load, priority scan and flag updates against retail."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.tests import game_object_id_flags_native as native
from tools.tests import game_object_id_flags_oracle as model
from tools.tests.test_game_object_id_flags_match import ObjectIDFlagsTests, match, native_command


def verify(tmp, source, raw, fitted):
    code, refs = payload(raw, match.FUNCTION)
    target, sites = payload(fitted, match.FUNCTION)
    assert len(code) == len(target) == 284
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = {int(r["offset"], 0) for r in csv.DictReader(stream)
                  if r["function"] == match.FUNCTION}
    differences = {i for i in range(0, len(code), 4)
                   if code[i:i+4] != target[i:i+4] or refs.get(i) != sites.get(i)}
    assert differences == guards <= {8, 16, 20, 24}
    retail = list(struct.unpack_from(">71I", (GAME / "conker.us.bin").read_bytes(), match.ROM))
    compiled = model.bound(raw, model.symbols())
    linked = model.bound(fitted, model.symbols())
    assert linked == retail
    check = ObjectIDFlagsTests()
    for count, case in enumerate(model.cases(), 1):
        check.compare(case, images=(retail, compiled, linked))

    text = source.read_text()
    start = text.index("void func_1503B840(")
    body = text[start:text.index("\n}", start) + 2]
    unit = tmp / "classifier.c"
    exe = tmp / "classifier"
    unit.write_text(native.source(body))
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        unit, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print(f"{count} guest cases, exhaustive native IDs at O0/O2/O3, {len(guards)} guards")


if __name__ == "__main__":
    obj = "build/src/game/generated_68C70.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {obj}.compact " in line]
    args = shlex.split(recipe)
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "raw.o"
        subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
        verify(tmp, GAME / args[-1], raw, GAME / obj)
