"""Verify live IDO lighting output and replay the lighting dispatch fixtures."""
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_lighting_dispatch_match as lighting

NAME = "func_151462C8"
SOURCE = "src/game_16EE20.c"


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "lighting.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return data

    for call in (0x15132D6C, 0x1513CCB8, 0x1513DCA8, 0x15147CAC, 0x151576B4, 0x15158514):
        assert retail(call, 8)[:4] == bytes.fromhex("0d4518b2")

    # Reuse the behavior checks with the live compiler and fitted images.
    # The historical candidate tests expect two guards and are separate.
    case = lighting.GameLightingDispatchMatchTests()
    case.path = case.out = tmp
    case.retail = list(struct.unpack(">124I", retail(0x151462C8, 496)))
    for label, path in [("words", raw), ("normalized", GAME / obj)]:
        code, refs = payload(path, NAME)
        assert len(code) == 496 and len(refs) == 13
        assert (code, refs) == payload(raw, NAME)
        words = list(bound_blob(code, refs, symbols))
        assert words == case.retail
        setattr(case, label, words)

    source = (GAME / SOURCE).read_text()
    start = source.rindex("Gfx *func_151462C8(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(lighting.screen, "SELECTED", body):
        case.test_native_32bit_nine_input_words_and_complete_helper_arguments()
    case.test_lazy_resource_gates_and_unused_actor_position_storage()
    case.test_finite_binary32_truncation_and_all_slot_bytes()
    case.test_modes_actor_fallbacks_flags_narrowing_and_all_executable_words()
    for name in ("native", "gates", "floats", "guest"):
        report = json.loads((tmp / (name + ".json")).read_text())
        print(name, {k: v for k, v in report.items() if "cases" in k})


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
