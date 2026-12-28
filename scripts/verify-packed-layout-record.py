"""Verify the compiler-only packed layout allocator and its 0x3C-byte record."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_packed_layout_record_allocator_match as model

OWNER = "build/src/game/generated_1C2C60.c.o"
NAME = "func_15195984"


def native(tmp, source):
    # Reuse the 32-bit bytewise oracle with the actual local type and body.
    start = source.index("PackedLayoutRecord15195984 *" + NAME)
    body = source[start:source.index("\n}", start) + 2]
    types = source[source.index("typedef struct {"):source.index("} PackedLayoutRecord15195984;")
                   + len("} PackedLayoutRecord15195984;")]
    harness = model.native_source

    def native_source(function):
        text = harness(function)
        assert text.count(", secondary0)") == 1
        return text.replace(", secondary0)", ", secondary)")

    # Retain all original mutations, expressed against the new loop.
    variants = model.controls()
    changes = {}
    for label, variant in variants.items():
        if label == "wrong-secondary-sentinel":
            changes[label] = body.replace("secondary[index] = -1", "secondary[index] = 0")
        else:
            edits = [(a, b) for a, b in zip(model.candidate.SELECTED.splitlines(),
                                             variant.splitlines()) if a != b]
            (old, new), = edits
            changes[label] = body.replace(old, new, 1)
    assert len(set(changes.values()) | {body}) == 10
    with patch.object(model.match, "BUILD", tmp), patch.object(
            model.candidate, "TYPES", "typedef unsigned short u16;\n" + types + "\n"), patch.object(
            model, "native_source", native_source):
        for opt in ("-O0", "-O2", "-O3"):
            model.run_native("positive" + opt, body, opt, 0)
        for label, mutant in changes.items():
            model.run_native(label, mutant, "-O2", 1)
    print("4096 native cases per profile and nine rejected controls")


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    assert args[-3] == "-o"
    obj = tmp / "layout.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    subprocess.run(["python3", "-B", "../tools/check_actor_ring_proximity_151987cc_pool.py",
                    obj, "--owner-manifest", "game_flamethrower_15198570_owner.json"],
                   cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert len(code) == 256 and refs == model.candidate.RETAIL_BINDINGS
    assert (code, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    entry, offset = 0x15195984, 0x1c2e34
    for pos, size in [(offset, 256), (0x1c3038 - 16, 28), (0x1c3394 - 16, 28)]:
        slot = elf_slot_offset(elf, entry + pos - offset, size)
        assert elf[slot:slot+size] == rom[pos:pos+size]
    addresses = {name: int(name.split("_")[1], 16) for pairs in refs.values() for _, name in pairs}
    direct = tuple(bound_blob(code, refs, addresses))
    assert direct == struct.unpack_from(">64I", rom, offset)
    test = model.GamePackedLayoutRecordAllocatorMatchTests()
    test.retail = direct
    receipts = {}
    test.receipt = receipts.__setitem__
    test.test_02_guest_packed_pairs_allocation_failure_and_all_words()
    test.test_04_callers_abi_and_active_root_fault_boundaries()
    print(receipts["guest-contract"], "faults", len(receipts["callers-and-faults"]["root_access_faults"]))
    native(tmp, (GAME / args[-1]).read_text())


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
