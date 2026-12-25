"""Check the installed constructor and forwarding wrapper with SDK32 vectors."""
from pathlib import Path
import os
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
os.environ["CBFD_PHASE_MODEL_INSTALLED"] = "1"
from tools.tests import game_phase_model_constructor_151b6010_match_native as fixture

if not __debug__:
    raise SystemExit("Enable Python assertions")
source = (ROOT / "conker/src/game/generated_1E34C0.c").read_text()
with tempfile.TemporaryDirectory() as tmp, patch.object(fixture, "O", Path(tmp)):
    root, service, harness, count = fixture.prepare(source, ROOT)
    for opt in ("-O0", "-O2", "-O3"):
        result = fixture.run_native(root, service, harness, "model" + opt, opt)
        assert result["exit_code"] == 0, result
        print(opt, count, "native cases")
