"""Verify the two optional callback records against retail, raw IDO and padded code."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments import game_init_callback_1500ffcc_match as match
from tools.tests import game_init_callback_1500ffcc_allocator_integration as allocators
from tools.tests import game_init_callback_1500ffcc_callers as callers
from tools.tests import game_init_callback_1500ffcc_connected as connected
from tools.tests import game_init_callback_1500ffcc_native as native
from tools.tests import game_init_callback_1500ffcc_oracle as guest

OBJ = "build/src/game/generated_3D2E0.c.o"


def verify(tmp):
    check_compiler({OBJ: [(match.NAME, 316, 18)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "independent-selected.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_bytes()
    assert b"void func_1500FE30(void)" in source
    (tmp / "selected-source.c").write_bytes(source)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    frozen = tmp / "frozen/conker/build/conker.us.elf"
    frozen.parent.mkdir(parents=True)
    frozen.write_bytes(elf)
    rom = (GAME / "conker.us.bin").read_bytes()
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read(elf)
    assert sections[".game"][1] == rom[0x2D4B0:0x2275E0]
    assert sections[".game_data"][1] == rom[0x2275E0:0x255880]
    assert struct.unpack_from(">I", rom, 0x2275E0 + callers.TABLE - 0x80082B20 + 12*4)[0] == match.ENTRY
    assert rom[match.ROM + 316:match.ROM + 324] == bytes(8)

    # The old fixtures request a third, normalized stream. Supply the real padded
    # object only after comparing the complete body and every relocation.
    def padded(code, refs):
        result = match.payload(GAME / OBJ)
        assert result == (code, refs)
        return result

    # Historical fixture summaries have hardcoded pre-installation status fields.
    with patch.object(match, "out", tmp), patch.object(match, "normalize", padded), \
            redirect_stdout(StringIO()):
        result = guest.main()
        assert result["retail_words_visited"] == 79 and result["cases"] == 16
        assert callers.main()["cases"] == 8
        assert connected.main()["cases"] == 16
        assert allocators.main()["cases"] == 16
        profiles = native.main()["profiles"]
        assert set(profiles) == {"-O0", "-O2", "-O3"}
        assert all(row == dict(cases=16, negative_controls=9, UBSan=True)
                   for row in profiles.values())


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
    print("Callback record initialization matches all 79 words. 56 guest cases per stream, 16 native cases and 9 controls per profile.")
