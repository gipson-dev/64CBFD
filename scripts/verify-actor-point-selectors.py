"""Replay both actor height selectors using the current IDO and native source."""
import csv
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import test_game_actor_point_selector_pair_guard_match as pair

match = pair.match


def verify(tmp):
    source = GAME.parent / match.SOURCE
    ledger = GAME / "retail_word_patches.us.csv"
    fitted = GAME.parent / match.OBJECT
    target = fitted.relative_to(GAME).as_posix()
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and " -o " + target + ".compact " in line]
    compact = tmp / "selectors.o"
    subprocess.run(cmd[:-2] + [compact, source.relative_to(GAME)], cwd=GAME, check=True)
    with ledger.open(newline="") as f:
        assert not any(r["function"] in match.TARGETS for r in csv.DictReader(f))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    text = source.read_text()
    bodies = {}
    for name, spec in match.TARGETS.items():
        start, end = match.function_span(text, name)
        bodies[name] = text[start:end]
        raw, refs = payload(compact, name)
        assert len(raw) == 248 and len(refs) == 3
        assert (raw, refs) == payload(fitted, name)
        assert struct.unpack_from(">I", raw)[0] == 0x27BDFFC8
        body = struct.pack(">62I", *pair.linked(compact, name, name + "-actual"))
        at = elf_slot_offset(elf, spec["entry"], len(body))
        assert elf[at:at+248] == body == rom[spec["rom"]:spec["rom"]+248]

        jal = struct.pack(">I", 0x0C000000 | (spec["entry"] >> 2 & 0x03FFFFFF))
        assert [m.start() for m in re.finditer(re.escape(jal), rom)
                if m.start() % 4 == 0] == [spec["call_rom"]]
        call = spec["call_rom"]
        site = elf_slot_offset(elf, call - 0x2D4B0 + 0x15000000 - 4, 12)
        assert elf[site:site+12] == rom[call-4:call+8] == bytes.fromhex("27a60028") + jal + bytes.fromhex("afa70024")

    # Reuse the historical input corpus, with today's compact and fitted
    # objects in place of its archived pre- and post-patch candidates.
    suite = pair.ActorPointSelectorPairTests()
    suite.output = tmp
    suite.compact = compact
    suite.guarded = dict.fromkeys(match.TARGETS, fitted)
    with patch.object(match, "selected_body", bodies.__getitem__):
        suite.test_03_native32_semantics_and_six_effective_controls()
    print("2,048 native cases and six controls per profile passed", flush=True)
    suite.test_02_guest_semantics_aliases_and_rebases()
    print("9,152 guest cases and 96 rebased cases passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        with patch.object(match, "BUILD", directory):
            verify(Path(directory))
