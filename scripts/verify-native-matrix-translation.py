"""Run the complete matrix vector suite against the installed translation routine."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.tests import test_game_matrix_translation_recovery as recovery

source = (ROOT / "conker/src/game_16EE20.c").read_text()
body = re.search(r"^void func_15142314\([^;{}]*\) \{.*?^\}", source, re.S | re.M)[0]


class InstalledTranslation(recovery.GameMatrixTranslationRecoveryTests):
    def run_host(self, code):
        # Reuse the historical vectors and independent reference, replacing only the target.
        original = recovery.screen.SELECTED
        assert self.fixture.count(original) == 1
        self.harness = ('#include "cbfd_function_names.h"\n' + self.fixture.replace(original, body)
                        + "\nint run(void) {\nif (bits(-0.0f) != 0x80000000u) return 5;\n" + code + "\nreturn 0;\n}\n" + START)

    def receipt(self, name, record):
        assert name == "native" and record["cases"] == 66816


suite = InstalledTranslation()
suite.test_actual_native_32bit_body_with_wrapped_indices_and_complete_alias_storage()
h = suite.harness

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-math-errno", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
