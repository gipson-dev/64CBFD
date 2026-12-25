"""Reject swapped intensity and lifetime draws in the installed SDK32 effect."""
from pathlib import Path
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.game_ground_explosion_15103e40_native import native_checks

if not __debug__:
    raise SystemExit("Enable Python assertions")

source = (ROOT / "conker/src/game/generated_1312F0.c").read_text()
with tempfile.TemporaryDirectory() as tmp:
    result = native_checks(
        Path(tmp), sequenced_source='#include "cbfd_function_names.h"\n' + source
    )
    assert result["C_argument_order"] == "retail draw order"
    print(result["profiles"])
