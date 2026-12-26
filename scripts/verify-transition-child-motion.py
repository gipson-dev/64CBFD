"""Verify the direct child motion match, including the retail two-NaN case."""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_transition_child_motion_native as native
from tools.tests import game_transition_child_motion_oracle as model
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_transition_child_motion import ChildMotionTests


def guest(rom, linked, tmp):
    check = ChildMotionTests("test_05_original_kind13_callback_window")
    check.out = tmp
    check.rom = rom
    check.truth = list(struct.unpack_from(">48I", rom, 0xFD110))
    words = list(struct.unpack_from(">48I", linked, 0xCFC60))
    check.images = (None, words)
    assert words == check.truth
    check.test_05_original_kind13_callback_window()
    visited = set()
    cases = list(model.cases())
    memory, args = model.fixture(5)
    model.put(memory, args[0]+0x74, 0x7FC12345)
    model.put(memory, args[0]+0x78, 0x7FC54321)
    cases.append((memory, args, 0))
    for memory, args, phase in cases:
        expected = model.reference(memory, args)
        retail = model.MotionOracle(check.truth, memory, args, phase).run()
        actual = model.MotionOracle(words, memory, args, phase).run()
        assert retail.memory == actual.memory == expected
        assert retail.r[2] == actual.r[2] == 1
        assert model.state(retail) == model.state(actual)
        visited.update(actual.visits)
    assert set(range(0x150CFC60, 0x150CFD20, 4)) <= visited
    print(len(cases), "motion cases and 16 paired dispatch cases")


def native_checks(tmp):
    source = (GAME / "src/game/generated_FC5F0.c").read_text()
    body = re.search(r"^s32 func_150CFC60\(.*?^}", source, re.M | re.S).group()
    paths = [tmp / name for name in ("motion.c", "caller.c", "driver.c")]
    for path, content in zip(paths, (native.HEADER+body, native.CALLER, native.DRIVER)):
        path.write_text(content+"\n")
    for opt, alias in (("-O0", 0), ("-O0", 1), ("-O0", 2), ("-O2", 0), ("-O3", 0)):
        exe = tmp / "motion"
        subprocess.run([*native_command(opt), "-mstackrealign", "-malign-double",
                        "-DCLOCK_ALIAS="+str(alias), *paths, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
        print(opt, alias, "360 native motion cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_FC5F0.c.o": [("func_150CFC60", 192, 6)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    assert struct.unpack_from(">I", data, 0x8ACFC-0x82B20)[0] == 0x150CFC60
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(rom, text, Path(folder))
        native_checks(Path(folder))
