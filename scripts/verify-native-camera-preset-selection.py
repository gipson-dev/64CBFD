"""Exercise updateCameraPresetSelection with the SDK32 camera fixture."""
from pathlib import Path
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_camera_preset_15123568_native as fixture

if not __debug__:
    raise SystemExit("Enable Python assertions")
source = (ROOT / "conker/src/game_14FF90.c").read_text()
start = source.index("/* These unresolved camera words")
end = source.index("#undef CAMERA_PRESET_SHIFT14FF90", start)
selected = source[start:source.index("\n", end) + 1]
header = '#include "cbfd_function_names.h"\n' + fixture.match.HEADER
with tempfile.TemporaryDirectory() as tmp, patch.object(fixture.match, "SELECTED", selected), \
        patch.object(fixture.match, "HEADER", header):
    report = fixture.native_checks(Path(tmp))
    for row in report["profiles"]:
        exe = Path(tmp) / ("native" + row["profile"] + "-selected")
        symbols = subprocess.check_output(["nm", "--defined-only", exe], text=True)
        assert "updateCameraPresetSelection" in symbols.split()
        print(row)
