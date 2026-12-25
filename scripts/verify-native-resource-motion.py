"""Check installed resource motion against finite SDK32 vectors and mutations."""
import os
from pathlib import Path
import sys
import tempfile

if not __debug__:
    raise SystemExit("Enable Python assertions")
root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
os.environ["CBFD_CONSUMER_ROOT"] = str(root)
with tempfile.TemporaryDirectory() as out:
    os.environ["CBFD_RESOURCE_MOTION_OUTPUT"] = out
    from tools.tests import game_resource_motion_15157aa8_native as native
    assert native.report["source_installed"]
    assert set(native.profiles) == {"-O0", "-O2", "-O3"}
    for result in native.profiles.values():
        assert result == dict(cases=1728, negative_controls=5, UBSan=True)
    print("1728 cases and five controls at each of three optimization levels")
