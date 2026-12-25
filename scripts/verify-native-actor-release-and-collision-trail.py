"""Run the installed actor release and burst factory against the reference transcripts."""
from pathlib import Path
import json
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_burst_factory_15107700_native as factory
from tools.tests.test_game_actor_release import ActorRelease

ActorRelease().test_release()
print("1536 actor release cases passed")
source = (ROOT / "conker/src/game/generated_133190.c").read_text()
with tempfile.TemporaryDirectory() as tmp, patch.object(factory.p, "O", Path(tmp)):
    (Path(tmp) / "selected-source.c").write_text(source)
    assert "s32 enabled = duration" in factory.body()
    factory.main()
    report = json.loads((Path(tmp) / "native-qualification.json").read_text())
    assert report["executions"] == 4096
