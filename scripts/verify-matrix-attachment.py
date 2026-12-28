"""Verify the guard-free matrix attachment callback against the US build."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.experiments import game_matrix_effect_150c8730_packet as packet
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = packet.ROOT / "conker"
SOURCE = "src/game/generated_F5800.c"
NAME = "func_150C8730"


def verify(folder):
    # Supply the current symbol table to the historical test harness.
    elf = GAME / "build/conker.us.elf"
    baseline = folder / "baseline/conker/build"
    baseline.mkdir(parents=True)
    (baseline / elf.name).symlink_to(elf)
    packet.OUT = folder
    from tools.tests import game_matrix_effect_150c8730_guest as guest
    from tools.tests import game_matrix_effect_150c8730_caller as caller
    from tools.tests import game_matrix_effect_150c8730_native as native

    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and obj + ".compact " in line]
    raw = folder / "raw.o"
    assert command[-2:] == [obj + ".compact", SOURCE]
    command[-2] = str(raw)
    subprocess.run(command, cwd=GAME, check=True)
    data, refs = payload(raw, NAME)
    assert len(data) == 416 and len(refs) == 13
    assert (data, refs) == payload(GAME / obj, NAME)
    base, code = sections(elf)[".game"]
    linked = list(struct.unpack_from(">104I", code, guest.ENTRY - base))
    original = list(struct.unpack_from(">104I", guest.rom(), 0xF5BE0))
    programs = [original, bound_blob(data, refs, guest.m.symbol_table),
                bound_blob(*payload(GAME / obj, NAME), guest.m.symbol_table), linked]
    assert all(words == original for words in programs)
    source = (GAME / SOURCE).read_text()
    start = source.index("typedef struct { u8 reserved0[0x34]; Mtx *matrices;")
    (folder / "types.c").write_text(source[start:source.index("/* Construct the type-0x4E", start)])

    # The old proposal pinned a seven-guard source. Validate the live phase here.
    class Live:
        ROOT = packet.ROOT
        MANIFEST = {"source": "conker/" + SOURCE}

        @staticmethod
        def installed():
            return (GAME / SOURCE).read_text() == source

        @classmethod
        def prepare(cls):
            assert cls.installed()
            with (GAME / "retail_word_patches.us.csv").open() as stream:
                assert not any(r["function"] == NAME for r in csv.DictReader(stream))

    guest.streams = lambda: programs
    for suite in (guest, caller, native):
        suite.target_packet = Live
        suite.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
