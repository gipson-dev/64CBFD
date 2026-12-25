"""Compare createCrossingEffect with retail traces using the SDK32 ABI."""
from pathlib import Path
import runpy
import tempfile

if not __debug__:
    raise SystemExit("Enable Python assertions")
suite = runpy.run_path(str(Path(__file__).with_name("verify-crossing-effect.py")))
with tempfile.TemporaryDirectory(dir=suite["GAME"] / "build") as folder:
    suite["prepare"](Path(folder))
    from tools.tests import game_crossing_effect_150e5fd0_match_native as native
    native.main()
