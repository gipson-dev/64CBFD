#!/usr/bin/env python3
"""Check the actor attachment positions against the retail slot, guest model and native harness."""
import csv
import hashlib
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
from tools.tests import test_game_actor_attachment_phase_match as oracle
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x1502F3C8
NAME = "func_1502F3C8"
SOURCE = "src/game/generated_58F80.c"


def exercise(words, source):
    suite = oracle.GameActorAttachmentPhaseMatchTests
    suite.setUpClass()
    try:
        tests = suite("test_native_reference_full_records_and_live_mutations")
        tests.words = words
        tests.test_all_reference_bytes_joint_extension_and_reserved_slot()
        tests.test_float_order_nan_signed_zero_and_fresh_callback_bound()
        tests.test_live_next_actor_eligibility_after_transform()
        tests.test_actual_transform_zero_table_path_consumes_all_five_arguments()
        tests.test_actual_caller_selector_dispatcher_and_phase_connected()

        start = source.index("void " + NAME + "(void) {")
        body = source[start:source.index("\n}", start) + 2]
        # The mock transform uses the attachment view of the same actor bank.
        assert tests.fixture.count(oracle.screen.SELECTED) == 1
        tests.fixture = tests.fixture.replace(
            oracle.screen.SELECTED, "typedef ActorAttachment58F80 ActorCopy58F80;\n" + body)
        tests.test_native_reference_full_records_and_live_mutations()
        code = (tests.path / (tests._testMethodName + ".c")).read_text()
        assert body in code
        exe = tests.path / "attachment"
        for opt in ("-O0", "-O2", "-O3"):
            for variant, expected in ((body, 0),
                                      (body.replace("y < boundY", "y > boundY"), 4),
                                      (body.replace("actor->joint);", "0);"), 3)):
                subprocess.run([*native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                                "-Wno-unused-function", "-x", "c", "-", "-o", exe],
                               cwd=ROOT, text=True, input=code.replace(body, variant), check=True)
                assert subprocess.run([exe]).returncode == expected, (opt, expected)
    finally:
        suite.doClassCleanups()


def verify_triangle(obj, retail):
    name = "func_1502F490"
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), name)
    assert len(raw) == len(fitted) == 1208 and len(refs) == len(bindings) == 9
    assert hashlib.sha256(raw).hexdigest() == "fe725ffecdc97e1c7aee231e3d578e8ecf492f2c97fb7fdc35d6cd2873928647"
    sites = [i for i in range(0, len(raw), 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    assert len(rows) == 42 and sites == [int(row["offset"], 0) for row in rows]
    for i, row in zip(sites, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, data, table in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, i)[0]
            label = "|".join(":".join(pair) for pair in table.get(i, []))
            assert row[key + "_relocations"] == (label or "-")
    assert struct.pack(">302I", *bound_blob(fitted, bindings, elf_order=True)) == retail
    print("Joint triangle transfer: 260 direct words, 42 guards, nine relocation sites")


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 200)
    for address, size in ((0x1502BEE4, 704), (0x1502BD84, 352),
                          (0x1503F964, 140)):
        linked(address, size)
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
        verify_triangle(GAME / obj, linked(0x1502F490, 1208))

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 200 and len(refs) == len(bindings) == 7
    sites = [i for i in range(0, 200, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert sites == [24, 28, 32, 128, 132, 152, 164]
    assert sites == [int(row["offset"], 0) for row in guards]
    for offset, row in zip(sites, guards):
        for key, code, relocs in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, offset)[0]
            symbol = ":".join(relocs[offset][0]) if offset in relocs else "-"
            assert row[key + "_relocations"] == symbol
        assert row["omit"] == "false" and not row["insert_after"]
    assert bound_blob(fitted, bindings, elf_order=True) == list(struct.unpack(">50I", slot))
    for base in (0x800CC2D0, 0x80206FF0, 0x8030FFF0):
        layout = dict(D_800CC2D0=base, D_800D121C=base + 25 * 0x32C, func_1502F490=0x1502F490)
        for code, relocs in ((raw, refs), (fitted, bindings)):
            moved = bound_blob(code, relocs, layout, elf_order=True)
            high = {word >> 16 & 31: (word & 65535) << 16 for word in moved[6:9]}
            for index, address in ((9, layout["D_800D121C"]), (10, base), (11, base)):
                word = moved[index]
                assert high[word >> 21 & 31] + ((word & 65535) ^ 32768) - 32768 == address
    exercise(bound_blob(raw, refs, elf_order=True), (GAME / SOURCE).read_text())
    print("Actor attachment phase, connected calls and 82,944 native cases per profile passed.")


if __name__ == "__main__":
    verify()
