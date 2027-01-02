"""Verify the codec profile's raw frame dispatch and exercise the installed C."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import test_game_codec_frame_dispatch as dispatch

UNIT = "src/game_221290.c"
KEY = "func_151F86B0"


def direct(root, tmp):
    with (root / "retail_word_patches.us.csv").open() as ledger:
        assert not any(row["function"] == KEY for row in csv.DictReader(ledger))
    obj = tmp / "codec.o"
    target = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=root, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.endswith(" -o " + target + ".codec.compact " + UNIT)]
    subprocess.run(args[:-2] + [obj, UNIT], cwd=root, check=True)
    raw, functions, refs = parse_object(obj)
    start = functions[KEY]["value"]
    assert functions[KEY]["size"] == 436
    bindings = {i-start: v for i, v in refs.items() if start <= i < start+436}
    assert len(bindings) == 8
    symbols = {"strlen": dispatch.STRLEN, "func_151F8088": dispatch.HEADER,
               "D_800E0E04": dispatch.STATUS, "D_800E0E00": dispatch.NOTIFIER}
    words = bound_blob(raw[start:start+436], bindings, symbols)
    offset = dispatch.ENTRY - 0x15000000 + 0x2D4B0
    retail = list(struct.unpack_from(">112I", (root / "conker.us.bin").read_bytes(), offset))
    assert words + [0]*3 == retail
    assert (root / "build/conker.us.bin").read_bytes()[offset:offset+448] == struct.pack(">112I", *retail)
    return words, retail


def check(tmp):
    root = ROOT / "conker"
    words, retail = direct(root, tmp)
    source = (root / UNIT).read_text()
    start = source.index("s32 " + KEY + "(void *decoder, void **outputBuffer, s32 *bufferCount) {")
    body = source[start:source.index("\n}", start)+2]
    case = dispatch.CodecFrameDispatchTests()
    case.out = tmp
    case.retail = retail
    case.qualified_words = lambda: words + [0]*3
    case.receipt = lambda name, **values: print(name, values, flush=True)
    with patch.object(dispatch.source, "BODY", body):
        case.test_06_native32_aliases_metadata_and_callback_controls()
    case.test_03_mips_statuses_output_aliases_metadata_and_live_callbacks()
    case.test_04_every_fired_root_memory_prefix()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        check(Path(folder))
