"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.game_below_height_effect_native import harness, cases


source = (ROOT / "conker/src/game/generated_1B6DB0.c").read_text()
body = re.search(r"^s32 func_15189EBC\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]
rom = (ROOT / "conker/conker.us.bin").read_bytes()
h = '#include "cbfd_function_names.h"\n' + harness(rom, body)
print(len(list(cases())), "cases per build")

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-math-errno", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
