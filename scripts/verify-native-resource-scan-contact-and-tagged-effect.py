"""Run the current resource scan, plane callback and tagged effect through SDK32 fixtures."""
import re
from pathlib import Path
import hashlib
import os
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_tagged_resource_constructor_15011d60_guest as tagged
from tools.tests import game_record_plane_callback_151319c4_oracle as plane


def resource_table(data, directory):
    offset = tagged.RESOURCE_TABLE - 0x80082B20
    window = data[offset:offset+320]
    assert hashlib.sha256(window).hexdigest() == "c639f9e73aaed37fe4b810207cf0df2322fd12a9de2f11f8f0c5e440a26d0b91"
    (directory / "resource-table-window.bin").write_bytes(window)

from tools.experiments import game_record_plane_callback_151319c4_match as core
from tools.tests import game_tagged_resource_constructor_15011d60_native as constructor


def installed(unit, name):
    source = (ROOT / "conker/src" / (unit + ".c")).read_text()
    return re.search(r"^s32 " + name + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0]


with tempfile.TemporaryDirectory() as tmp:
    directory = Path(tmp)
    with patch.object(core, "SELECTED", installed("game/generated_15D730", "func_151319C4")):
        print(plane.native(core, directory), flush=True)
    with patch.object(constructor.r, "O", directory):
        resource_table((ROOT / "conker/conker.us.bin").read_bytes()[0x2275E0:], directory)
        constructor.exercise(installed("game_3F1F0", "func_15011D60"), True)

    os.environ.update(CBFD_CONSUMER_ROOT=str(ROOT), CBFD_RESOURCE_HIT_OUT=tmp)
    from tools.tests import game_actor_resource_hit_scan_151becb8_native as scan
    (directory / "selected-source.c").write_bytes((ROOT / scan.p.SRC).read_bytes())
    scan.main(installed=True)
