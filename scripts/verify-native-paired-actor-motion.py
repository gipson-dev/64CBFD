"""Run the installed paired actor initializer against SDK32 boundary vectors."""
from pathlib import Path
import re
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_paired_actor_initializer_151951e0_native as fixture

source = (ROOT / "conker/src/game/generated_1C1150.c").read_text()
body = re.search(r"^void func_151951E0\(u8 \*actor\) \{.*?^\}", source, re.M | re.S)[0]
with tempfile.TemporaryDirectory() as tmp, patch.object(fixture, "out", Path(tmp)):
    fixture.exercise(body, True)
