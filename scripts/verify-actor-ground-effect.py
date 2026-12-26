"""Check the direct actor ground-effect callback and its registry entry."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_actor_ground_effect_callback_match as ground
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def guest(text):
    words = list(struct.unpack_from(">64I", text, 0x1AB1C4))
    seen = set()
    count = 0
    for case, phase in itertools.product(ground.cases(), (0, 8)):
        initial = ground.fixture(case, phase)
        expected, calls = ground.reference(initial, case, phase)
        model = ground.GroundEffectOracle(words, initial, case, phase).run()
        assert ground.public(model.memory, phase) == ground.public(expected, phase)
        assert model.calls == calls and model.r[2] == 0x76543210
        seen.update(model.visits)
        count += 1
    # The original branch bypasses the duplicate load at +0x58.
    assert words[0x58 // 4] == 0xC6100018
    assert set(range(0x151AB1C4, 0x151AB2C4, 4)) - seen == {0x151AB21C}
    assert count == 256
    print(count, "MIPS cases")


def native(tmp):
    source = (GAME / "src/game/generated_1D6E80.c").read_text()
    body = re.search(r"^void func_151AB1C4\([^;]*?\) \{.*?^}", source, re.M | re.S).group()
    with patch.object(ground.candidate, "MATCHED", body):
        controls = ground.controls()
    tests = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    tests.extend(("-O2", control, 1) for control in controls.values())
    for opt, function, expected in tests:
        program = ground.native_source(function).replace("int main(void)", "static int run(void)")
        exe = tmp / "ground"
        subprocess.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        "-xc", "-", "-o", exe], cwd=GAME.parent,
                       input=(program + START).encode(), check=True)
        assert subprocess.run([exe], timeout=30).returncode == expected
    print("256 native32 cases at O0, O2 and O3,", len(controls), "negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_1D6E80.c.o": [("func_151AB1C4", 256, 6)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    assert struct.unpack_from(">I", data, 0x8AFD0 - 0x82B20 + 15 * 4)[0] == 0x151AB1C4
    # func_15158D2C loads the selected handler, passes the record and calls it.
    assert struct.unpack_from(">4I", text, 0x158F58) == (0x8F390000, 0x02202025, 0x0320F809, 0)
    guest(rom[0x2D4B0:0x2275E0])
    guest(text)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
