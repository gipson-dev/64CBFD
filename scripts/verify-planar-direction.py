"""Verify the current direct planar-direction slot against the original caller windows."""
from pathlib import Path
import re
import runpy
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_planar_direction_match as planar

source = planar.source
OBJ = "build/src/game/generated_13BB20.c.o"


def exercise(tmp):
    check_compiler({OBJ: [(source.FUNCTION, 172, 3)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    code, symbols = source.link_owner(GAME.parent, tmp, raw, source.OWNER)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    game = sections[".game"][1]
    assert game == rom[0x2D4B0:0x2275E0]
    assert sections[".game_data"][1] == rom[0x2275E0:0x255880]

    # Supply today's three images to the original execution fixtures.
    case = planar.PlanarDirectionTests()
    case.receipt = {}
    case.values = {"conker/conker.us.bin": rom}
    case.truth = list(struct.unpack_from(">43I", rom, source.ROM))
    case.words = list(struct.unpack_from(">43I", game, source.ENTRY - 0x15000000))
    case.raw = list(struct.unpack_from(">43I", code, symbols[source.FUNCTION]["value"]))
    assert case.truth == case.words == case.raw
    case.leaf = list(struct.unpack_from(">3I", rom, source.ROM + 172))
    case.leaf_words = list(struct.unpack_from(">3I", game, source.LEAF_ENTRY - 0x15000000))
    case.helper = list(struct.unpack_from(">171I", rom, source.HELPER - 0x15000000 + 0x2D4B0))
    case.test_02_guest_float_aliases_and_live_outputs()
    case.test_03_low_five_bits_unsigned_word_ABI()
    case.test_04_all_five_original_call_windows()
    case.test_06_fired_access_prefixes_and_unused_output()
    for key in ("guest", "callers", "faults"):
        print(key, case.receipt[key])
    print("triangle cases", case.receipt["leaf"]["original_triangle_helper_cases"])

    # Use the installed body for the positive native case and retain the nine
    # historic negative controls and independent floating-point reference.
    unit = (GAME.parent / source.SOURCE).read_text()
    body = re.search(r"^void func_1510F820\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0]
    text = planar.native_harness()
    original = source.SELECTED.replace(source.FUNCTION, "selected")
    assert text.count(original) == 1
    text = '#include "cbfd_function_names.h"\n' + text.replace(original, body)
    text = re.sub(r"\bselected\b", "normalizePlanarDirection", text)
    exe = tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run(planar.native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe],
                       cwd=GAME.parent, input=text.encode(), check=True)
        subprocess.run([exe], timeout=120, check=True)
        print(opt, "passed", len(planar.controls()), "controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        exercise(Path(directory))
