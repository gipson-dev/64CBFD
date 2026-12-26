"""Verify the linked actor scale timer against the retail callback and native driver."""

import json
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_actor_scale_timer import (
    NATIVE,
    ScaleTimerTests,
    native_command,
    source,
)

SRC = "src/game/generated_11FF10.c"


def main():
    check_compiler({"build/" + SRC + ".o": [(source.FUNCTION, 360, 5)]})
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    assert struct.unpack_from(">I", rom, 0x22E810)[0] == source.ENTRY
    with tempfile.TemporaryDirectory(dir="/tmp") as temp:
        out = Path(temp)
        # Reuse the oracle with today's linked instructions instead of its historical build.
        test = ScaleTimerTests()
        test.out = out
        test.truth = struct.unpack_from(">90I", rom, source.ROM)
        test.images = [struct.unpack_from(">90I", code, source.ENTRY - 0x15000000)]
        test.test_02_gates_conversion_boundaries_and_aliases()
        print(json.loads((out / "semantics.json").read_text()))
        text = (GAME / SRC).read_text()
        start = text.index("s32 func_150F3214(u8 *actor) {")
        body = text[start : text.index("\n}", start) + 2]
        driver = out / "driver.c"
        driver.write_text("#include <ultra64.h>\n" + NATIVE)
        for opt in ("-O0", "-O2"):
            for mutant in (False, True):
                candidate = (
                    body.replace(" * elapsed * elapsed", " * elapsed")
                    if mutant
                    else body
                )
                assert (candidate != body) == mutant
                path = out / "timer.c"
                path.write_text(
                    "#include <ultra64.h>\n" + source.TYPE + candidate + "\n"
                )
                exe = out / "timer"
                subprocess.run(
                    native_command(opt)
                    + [
                        "-mstackrealign",
                        "-fno-builtin",
                        str(path),
                        str(driver),
                        "-o",
                        str(exe),
                    ],
                    cwd=GAME.parent,
                    check=True,
                )
                result = subprocess.run([str(exe)])
                assert (result.returncode != 0) == mutant
        print("Native timer and linear decay control passed at -O0 and -O2")


if __name__ == "__main__":
    main()
