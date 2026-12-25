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

from tools.tests import game_height_effect_probe_oracle as three
from tools.tests import game_height_effect_four_probe_oracle as four
from tools.tests import game_height_effect_next_probe_oracle as next_four

if not __debug__:
    raise SystemExit("Enable Python assertions")
source = (ROOT / "conker/src/game/generated_1D6E80.c").read_text()
header = source[:source.index("void func_1516972C")]
for oracle in (three, four, next_four):
    start = source.index("void " + oracle.F + "(")
    body = source[source.rindex("/* Probe", 0, start):source.index("\n}", start)+2]
    h = oracle.native_harness(header + body)
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "height"
        for opt in ("-O0", "-O2", "-O3"):
            sp.run(native_command(opt) + ["-fno-strict-aliasing", "-xc", "-", "-o", exe],
                   cwd=ROOT, input=h.encode(), check=True)
            sp.run([exe], check=True)
            print(oracle.F, opt, "passed")
