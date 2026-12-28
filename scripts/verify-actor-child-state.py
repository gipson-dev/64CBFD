#!/usr/bin/env python3
"""Check the actor child state against the retail slot, guest model and native harness."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_child_state_finish_guard_match as oracle
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x1507FEA0
NAME = "func_1507FEA0"
SOURCE = "src/game/generated_AC030.c"


def guest(words):
    visits = set()

    def exercise(initial, swap, phase):
        expected, calls = oracle.reference(initial, swap)
        machine = oracle.ChildStateOracle(words, initial, swap, phase).run()
        assert oracle.public(machine.memory) == oracle.public(expected)
        assert machine.calls == calls and machine.r[29] == oracle.STACK + phase
        visits.update(machine.visits)

    for phase in (0, 8):
        for present, marker in ((False, 0), (True, 255)):
            exercise(oracle.fixture(present, marker, 1, 1, 0, 0xFFFE, 1, 1, phase), False, phase)
    cases = 4
    for countdown, mode, player, count, timer, tick, swap, phase in itertools.product(
            (0, 1), (0, 1, 2), (0, 1), (0, 0xFFFE, 0xFFFF), (0, 1, -1, 32767),
            (0, 1, 30, -1, -0x80000000, 0x7FFFFFFF), (False, True), (0, 8)):
        exercise(oracle.fixture(True, 0, countdown, mode, player, count, timer, tick, phase),
                 swap, phase)
        cases += 1
    assert set(range(ENTRY, ENTRY + 244, 4)) <= visits
    return cases


def native(source):
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    # Extend the existing native oracle with null and signed tick boundary cases.
    harness = oracle.native_harness("typedef unsigned int u32;\n" + body)
    harness = harness.replace("0xFFFF - tick", "(s32)(0xFFFFU - tick)")
    harness = harness.replace("(timer - tick)", "((u32)timer - tick)")
    anchor = "if (one(0xFF"
    assert harness.count(anchor) == 1
    harness = harness.replace(anchor, """
    func_1507FEA0(actor.bytes);
    if (finishes || resets) return 21;
    if (one(0, 255, 1, 0, 65535, 1, (-2147483647-1), 0)) return 22;
    if (one(0, 255, 1, 0, 65535, 1, 2147483647, 1)) return 23;
    """ + anchor)
    controls = [
        body.replace("tick - 1;", "tick;"),
        body.replace("0xFFFFU", "0xFFFEU"),
        body.replace("tick < timer", "tick <= timer"),
        body.replace("            child = *(u8 **)(actor + 0x31C);", ""),
    ]
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "test"
        for opt in ("-O0", "-O2", "-O3"):
            for i, variant in enumerate([body, *controls]):
                assert not i or variant != body
                subprocess.run([*native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                                "-x", "c", "-", "-o", exe], cwd=ROOT, check=True,
                               input=harness.replace(body, variant), text=True)
                status = subprocess.run([exe]).returncode
                assert status in (10, 11, 12, 13, 14, 15, 16, 20, 21, 22, 23) if i else status == 0


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 244)
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    for address, end, site in ((0x1502378C, 0x15023870, 0x50CD4),
                               (0x1504CB98, 0x150511E8, 0x7A50C)):
        linked(address, end - address)
        assert struct.unpack_from(">I", rom, site)[0] == jal
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 244 and refs == bindings and len(refs) == 8
    sites = [i for i in range(0, 244, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert len(sites) == 13 and sites == [int(row["offset"], 0) for row in guards]
    for offset, row in zip(sites, guards):
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, offset)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, offset)[0]
        assert offset not in refs and row["omit"] == "false" and not row["insert_after"]
    words = list(struct.unpack(">61I", slot))
    assert bound_blob(fitted, refs, elf_order=True) == words
    assert guest(words) == guest(bound_blob(raw, refs, elf_order=True)) == 3460
    native((GAME / SOURCE).read_text())
    print("3,460 cases each for retail and raw, 1,156 cases per native profile, four controls.")


if __name__ == "__main__":
    verify()
