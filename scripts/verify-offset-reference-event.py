#!/usr/bin/env python3
"""Check the tail reference event against the retail slot, guest model and native harness."""
import csv
from unittest.mock import patch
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
from tools.tests import test_game_offset_reference_event as event

GAME = ROOT / "conker"
ENTRY = 0x151BA468
NAME = "func_151BA468"
SOURCE = "src/game/generated_1E73B0.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 176)
    checks = event.OffsetReferenceEventTests()
    checks.receipt = {}
    checks.rom, checks.old = rom, elf
    checks.truth = list(struct.unpack(">44I", slot))
    checks.parent = list(struct.unpack(">23I", linked(event.PARENT, 92)))
    checks.helper = list(struct.unpack(">28I", linked(event.RELEASE, 112)))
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
    assert len(raw) == len(fitted) == 176
    assert refs == bindings == {80: [("R_MIPS_26", "func_1516972C")]}
    assert not guards and raw == fitted
    checks.words = list(bound_blob(fitted, bindings))
    checks.raw = list(bound_blob(raw, refs))
    assert checks.words == checks.raw == checks.truth
    assert checks.raw[35] == 0x55830005

    source = event.source
    unit = (GAME / SOURCE).read_text()
    start = unit.index("void " + NAME + "(")
    body = unit[start:unit.index("\n}", start) + 2]
    checks.values = {name: (ROOT / name).read_bytes() for name in
                     (source.CALLER_SOURCE, "conker/src/game_1944C0.c")}
    assert b"void func_151BA468(struct132 *, s32, u8);" in checks.values[source.CALLER_SOURCE]
    # The historical fixture upgrades the old declaration. The live caller already has it.
    with tempfile.TemporaryDirectory() as tmp, patch.dict(source.SELECTED, {NAME: body}), \
            patch.object(source, "caller_owner", lambda text: text):
        checks.out = Path(tmp)
        # The historical missing-second control uses the old signed comparison.
        variants = event.controls()
        variants["missing_second"] = body.replace(
            "*(u32 *)(packet + 4) == *(u32 *)&link->value", "0")
        assert len(set(variants.values())) == len(variants) == 11
        with patch.object(event, "controls", lambda: variants):
            checks.test_05_native32_actual_root_parent_release_and_defined_controls()
        print("native", checks.receipt, flush=True)
    checks.test_02_byte_commands_reference_object_tags_offsets_and_aliases()
    checks.test_03_actual_retained_release_chain_late_kind_and_mutation()
    checks.test_04_actual_complete_C_caller_and_original_kind_routing()
    checks.test_06_literal_fault_prefixes_and_ignored_packet_not_owner()
    print("passed", checks.receipt)


if __name__ == "__main__":
    verify()
