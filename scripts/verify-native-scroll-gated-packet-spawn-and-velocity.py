"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

import unittest
import struct
from unittest.mock import patch
from tools.tests import game_owner_velocity_150d6cc4_native as velocity
from tools.tests import test_game_actor_gated_packet_match as gated
from tools.tests import test_game_preset_scroll as scroll

if not __debug__:
    raise SystemExit("Enable Python assertions")
src = ROOT / "conker/src"
rom = (ROOT / "conker/conker.us.bin").read_bytes()


def body(unit, name):
    return re.search(r"^[\w *]+func_" + name + r"\([^;{]*\) \{.*?^\}",
                     (src / unit).read_text(), re.M | re.S).group()


class PacketFixture(gated.GameActorGatedPacketMatchTests):
    def run_host(self, test):
        h = self.fixture + "int run(void) {\n" + test + "\nreturn 0;\n}\n" + START
        exe = self.output / "packet"
        for opt in ("-O0", "-O2", "-O3"):
            sp.run(native_command(opt)+["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
                   cwd=ROOT, input=h.encode(), check=True)
            sp.run([exe], check=True)


with tempfile.TemporaryDirectory() as tmp:
    fixture = PacketFixture()
    fixture.output = Path(tmp)
    with patch.object(gated.screen, "SELECTED", body("game_16EE20.c", "15143E94")):
        fixture.test_native_32_bit_packet_fields_counts_arguments_and_live_callbacks()
    print("Player packet passed", flush=True)
    words = list(struct.unpack_from(">103I", rom, 0x2D4B0+0xD6CC4))
    print(velocity.check_source(body("game/generated_1028F0.c", "150D6CC4"), words, Path(tmp)), flush=True)

suite = unittest.defaultTestLoader.loadTestsFromTestCase(scroll.PresetScrollTests)
result = unittest.TextTestRunner().run(suite)
assert result.wasSuccessful() and result.testsRun == 2 and not result.skipped
sp.run([sys.executable, "-B", "-m", "tools.tests.game_spawn_allocator_151a8b20_native", "--current"],
       cwd=ROOT, check=True)
