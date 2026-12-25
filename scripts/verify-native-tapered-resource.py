"""Execute the installed createTaperedResource constructor on SDK32."""
import os
from pathlib import Path
import sys
import tempfile

if not __debug__:
    raise SystemExit("Enable Python assertions")
root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
os.environ["CBFD_CONSUMER_ROOT"] = str(root)
from tools.tests import game_tapered_resource_constructor_15156190_native as native

with tempfile.TemporaryDirectory(dir=root / "conker/build") as tmp:
    report = native.main(live_output=Path(tmp))
    assert report["source_installed"] and report["selected_executions"] == 912
    assert report["effective_C_controls"] == 5
    print("304 SDK32 cases per profile and five mutations")
