"""Exercise the installed edge sampler and projected position callback with SDK32 fixtures."""
from pathlib import Path
import re
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_randomized_owner_edge_sampler_150b0a60_native as edge
from tools.tests import game_projected_position_15108e10_native as project

game = ROOT / 'conker/src/game'
source = (game / 'generated_DDB60.c').read_text()
body = re.search(r'^void func_150B0A60\([^;{}]*\) \{.*?^\}', source, re.M | re.S)[0]
with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as tmp, patch.object(edge.r, 'O', Path(tmp)):
    edge.exercise('f32 func_150ADA68(void);\nextern f32 D_8009F870;\n' + body, True)

source = (game / 'generated_135D00.c').read_text()
owner = re.search(r'^typedef u8 OwnerBytes135D00\[\];', source, re.M)[0]
with tempfile.TemporaryDirectory() as tmp, patch.object(project.p, 'O', Path(tmp)):
    (Path(tmp) / 'selected-source.c').write_text(source)
    assert 'f32 deltaY = projected.y - *height;' in project.body()
    with patch.object(project, 'HEADER', project.HEADER + '\n' + owner + '\n'):
        project.main()
