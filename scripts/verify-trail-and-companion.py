"""Recheck twin trails and companion presets using live IDO, linked and retail bytes.

The companion oracle imports the frozen n310 experiment, including its baseline
ELF and owner recipe. The executable inputs below come from the current build.
"""

import runpy
import shlex
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler

from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_twin_trails import TwinTrailTests, replay

TARGETS = {
    "build/src/game/generated_11C2B0.c.o": [("func_150EEF80", 1036, 19)],
    "build/src/game/generated_209B50.c.o": [("func_151DC6A0", 540, 17)],
}


def verify(out):
    check_compiler(TARGETS)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read(elf)
    game = sections[".game"][1]
    rom = (GAME / "conker.us.bin").read_bytes()
    assert game == rom[0x2D4B0:0x2275E0]
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    plan = subprocess.check_output(
        ["make", "-Bn", *TARGETS], cwd=GAME, text=True
    ).splitlines()
    streams = {}
    for obj, [(name, size, _)] in TARGETS.items():
        addr = int(name[5:], 16) - 0x15000000
        args = shlex.split(
            next(l for l in plan if "/cc -c " in l and f" -o {obj}.compact " in l)
        )
        raw = out / (name + ".o")
        subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
        truth = struct.unpack_from(f">{size // 4}I", rom, 0x2D4B0 + addr)
        words = [truth] + [
            tuple(bound_blob(*payload(path, name), symbols))
            for path in (raw, GAME / obj)
        ]
        assert words[0] == words[1] == words[2]
        streams[name] = words
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TwinTrailTests)
    assert unittest.TextTestRunner().run(suite).wasSuccessful()
    for stream in streams["func_150EEF80"][1:]:
        assert replay(stream, rom) == (TwinTrailTests.seen, TwinTrailTests.records)

    from tools.tests import game_companion_presets_151dc6a0_match_callers as callers
    from tools.tests import game_companion_presets_151dc6a0_match_guest as guest
    from tools.tests import game_companion_presets_151dc6a0_match_native as native

    (out / "candidate-v20.c").write_bytes(
        (GAME / "src/game/generated_209B50.c").read_bytes()
    )
    (out / "func_151DC8BC-original-v13.bin").write_bytes(
        game[0x1DC8BC : 0x1DC8BC + 192]
    )
    for module in (guest, callers, native):
        with (
            patch.object(module, "O", out),
            patch.object(module, "streams", lambda: streams["func_151DC6A0"]),
        ):
            module.main()


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
