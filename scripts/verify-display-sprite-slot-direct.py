"""Check the installed camera sprite producer against retail and its fill loop."""
import contextlib
import csv
import hashlib
import io
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_display_sprite_slot_15179600_callers as parent
from tools.tests import game_display_sprite_slot_15179600_guest as guest
from tools.tests import game_display_sprite_slot_15179600_native as native

C = ROOT / "conker"
NAME = "func_15179600"
OWNER = "src/game/generated_1A6360.c"


def direct(out):
    target = "build/" + OWNER + ".o"
    with (C / "retail_word_patches.us.csv").open() as ledger:
        assert all(r["function"] != NAME for r in csv.DictReader(ledger))
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.startswith("../ido/") and target + ".compact " in line]
    obj = out / "sprite.o"
    cmd[cmd.index(target + ".compact")] = str(obj)
    subprocess.run(cmd, cwd=C, check=True)
    raw = guest.payload(obj, NAME)
    assert raw == guest.payload(C / target, NAME)
    words = list(guest.bound_blob(*raw, guest.symbols(), elf_order=True))
    rom = (C / "conker.us.bin").read_bytes()
    retail = list(struct.unpack_from(">108I", rom, 0x1A6AB0))
    elf = (C / "build/conker.us.elf").read_bytes()
    start = guest.elf_slot_offset(elf, guest.ENTRY, 432)
    assert words == retail == list(struct.unpack_from(">108I", elf, start))
    return retail, words


def check_guest(streams):
    seen = set()
    cases = guest.cases()
    for case in cases:
        a, b = [guest.check(words, case) for words in streams]
        assert guest.state(a) == guest.state(b)
        seen.update(pc for pc in a.visits if guest.ENTRY <= pc < guest.ENTRY + 432)
    count = 0
    for case in (guest.Case(), guest.Case(randomize=0, outcome=0),
                 guest.Case(mutation=7, phase=8)):
        full = guest.Machine(streams[0], case).run()
        for cut in range(full.all_accesses):
            states = []
            for words in streams:
                m = guest.Machine(words, case)
                m.cut = cut
                try:
                    m.run()
                except guest.AccessBoundary:
                    states.append(guest.state(m))
                else:
                    raise AssertionError("missing access fault")
            assert states[0] == states[1]
            count += 1
    assert (len(cases), len(seen), count) == (856, 108, 127)
    print(len(cases), "guest cases,", count, "fault prefixes", flush=True)


def check_parent(words):
    code, _, matches = parent.retained()
    assert matches
    children = 0
    matrix = itertools.product((0, 1, 298, 299, 300), (0, 1), range(4),
                               (0, 10), (0, 2), (0, 3))
    for n, (before, outcome, mutation, timer, ticks, rm) in enumerate(matrix, 1):
        case = guest.Case(outcome=outcome, mutation=mutation, rm=rm,
                          phase=8 * (rm & 1), seed=n - 1)
        model = parent.Connected(code, words, case, before, timer, ticks).run().verify()
        children += model.child_count
    assert (n, children) == (320, 944)
    print(n, "fill-loop cases,", children, "sprite calls", flush=True)


def main():
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        out = Path(folder)
        # The historical models read helper bytes and dispatcher labels here.
        (out / "baseline").mkdir()
        (out / "baseline/conker").symlink_to(C, target_is_directory=True)
        guest.o = parent.o = native.o = out
        streams = direct(out)
        check_guest(streams)
        check_parent(streams[1])
        owner = C / OWNER
        src = owner.read_text()
        (out / "selected-owner.c").write_text(src)
        current = dict(selected_source=src, selected_sha256=hashlib.sha256(owner.read_bytes()).hexdigest())
        with patch.dict(native.target_packet.MANIFEST, current), contextlib.redirect_stdout(io.StringIO()):
            report = native.main()
        assert report["source_installed"] and len(report["effective_controls"]) == 11
        print(report["cases_per_profile"], "native cases per profile, 11 controls")


if __name__ == "__main__":
    main()
