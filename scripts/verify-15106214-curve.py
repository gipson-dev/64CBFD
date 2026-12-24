#!/usr/bin/env python3
"""Check the production cubic trail builder without word patches."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_map_trail_curve_15106214_recovery as curve
from tools.tests import game_map_trail_curve_15106214_native as native
from tools.tests import game_map_trail_curve_15106214_oracle as guest


def check_native(work, source, body):
    controls = [
        ("points[2].x * b2", "points[1].x * b2"),
        ("== 0)", "== 7)"),
        ("parameter += step;", "parameter += record->reciprocal;"),
    ]
    executable = work / "curve"
    for old, new in [("", ""), *controls]:
        if old:
            assert body.count(old) == 1
        # The historical harness reads types from the pre-recovery snapshot.
        with patch.object(curve, "source", return_value=(source, source)):
            text, count = native.harness(body.replace(old, new))
        for opt in (["-O2"] if old else ["-O0", "-O2", "-O3"]):
            cmd = native.native_command(opt) + ["-x", "c", "-", "-o", str(executable)]
            subprocess.run(cmd, input=text, text=True, cwd=ROOT, check=True)
            result = subprocess.run([executable], timeout=15)
            if old:
                assert result.returncode > 0, (old, result.returncode)
                print("Rejected mutation of", old)
            else:
                result.check_returncode()
                print(opt, count, "native cases passed")


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    assert curve.ROOT == ROOT
    game = ROOT / "conker"
    with (game / "retail_word_patches.us.csv").open(newline="") as stream:
        assert all(row["function"] != curve.FUNCTION for row in csv.DictReader(stream))
    source = (ROOT / curve.SOURCE).read_text()
    start = source.index("void func_15106214(MapTrailRecord133190 *record) {")
    body = source[start:source.index("\n}", start) + 2]
    print("Direct callers", curve.caller_census()["callers"])
    with tempfile.TemporaryDirectory(dir=game / "build") as temp:
        work = Path(temp)
        obj, diagnostics = curve.compile_owner(ROOT, work, source, "owner")
        if diagnostics:
            sys.stderr.write(diagnostics)
        raw, refs = curve.payload(obj, curve.FUNCTION)
        words = curve.bind(raw, refs)
        retail = struct.unpack_from(">168I", (game / "conker.us.bin").read_bytes(), curve.ROM)
        assert len(refs) == 10 and tuple(words) == retail
        report = guest.run(words, retail)
        assert report["visited_words"] == [168, 168] and report["cases"] == 320
        print("168 words match without guards.", report)
        check_native(work, source, body)


if __name__ == "__main__":
    main()
