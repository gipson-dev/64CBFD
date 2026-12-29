"""Check the current actor launch scan using the retail ROM and current Make profile."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools import experiments
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game_981E0.c"
NAME = "func_15071FDC"
ENTRY = 0x15071FDC


def verify(folder):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and obj + ".compact " in line]
    raw = folder / "selected-owner.o"
    assert command[-2:] == [obj + ".compact", SOURCE]
    command[-2] = str(raw.relative_to(GAME))
    subprocess.run(command, cwd=GAME, check=True)
    fitted = GAME / obj
    data, refs = payload(raw, NAME)
    code, bindings = payload(fitted, NAME)
    assert len(data) == len(code) == 456 and len(bindings) == 39 and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 456, 4)
               if data[i:i+4] != code[i:i+4] or refs.get(i) != bindings.get(i)]
    assert [i // 4 for i in offsets] == [102, 104, 105, 107, 108, 109]
    assert offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        for key, blob, relocs in (("expected", data, refs), ("replacement", code, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", blob, i)[0]
            assert row[key + "_relocations"] == (":".join(relocs[i][0]) if i in relocs else "-")
    elf = GAME / "build/conker.us.elf"
    symbols = {n: v[1] for _, n, v, _ in symbol_rows(elf.read_bytes()) if n}
    base, game = sections(elf)[".game"]
    original = (GAME / "conker.us.bin").read_bytes()[0x9F48C:0x9F48C+456]
    assert original == game[ENTRY-base:ENTRY-base+456]
    assert bound_blob(code, bindings, symbols) == list(struct.unpack(">114I", original))
    (folder / ("original-" + NAME + ".bin")).write_bytes(original)
    (folder / "selected-generic-owner.o").symlink_to(fitted)
    (folder / "proposed-structs.h").symlink_to(GAME / "include/structs.h")
    text = (GAME / SOURCE).read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start) + 2]

    def report(label, result):
        print(label, {k: result[k] for k in ("cases", "executions", "negative_controls",
              "coverage_words", "fault_prefix_executions") if k in result}, flush=True)
        return result

    # The archived proposal uses pinned historical objects. Feed the same
    # guest, caller and native oracles the independently checked live inputs.
    live = SimpleNamespace(
        R=ROOT, B=ROOT, O=folder, ENTRY=ENTRY, FN=NAME, symbols=lambda: symbols,
        U=lambda v: v & 0xFFFFFFFF, S=lambda v: ((v & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000,
        body=lambda: body, payload=payload, bound_blob=bound_blob, report=report,
        run=lambda args, cwd, log: subprocess.run(args, cwd=cwd, check=True))
    with patch.object(experiments, "game_actor_record_launch_15071fdc_compile", live, create=True):
        from tools.tests import game_actor_record_launch_15071fdc_guest as guest
        from tools.tests import game_actor_record_launch_15071fdc_native as native
        from tools.tests import game_actor_record_launch_15071fdc_caller as caller
        assert caller.main()["executions"] == 36
        assert native.main()["executions"] == 2994
        assert guest.main()["cases"] == 998


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir=GAME / "build") as directory:
        verify(Path(directory))
