#!/usr/bin/env python3
"""Check the current effect ramps against retail and replay the callback tests."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_effect_lifetime_growth_match as growth
from tools.tests import test_game_threshold_record_update_151a24a8_match as colour

GAME = ROOT / "conker"
SOURCE = Path("src/game/generated_1CC440.c")


def check(module, suite, words, slots, raw, temp, rom, elf):
    name = module.match.FUNCTION
    entry = module.match.ENTRY
    source = (GAME / SOURCE).read_text()
    start = source.index("void " + name + "(")
    body = source[start:source.index("\n}", start) + 2]
    obj = GAME / "build" / (str(SOURCE) + ".o")
    before, refs = payload(raw, name)
    after, fitted_refs = payload(obj, name)
    assert refs == fitted_refs == module.match.BINDINGS
    assert len(before) == len(after) == 4 * words
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert sorted(int(r["offset"], 0) for r in rows) == [4 * i for i in slots]
    expected = bytearray(before)
    for row in rows:
        offset = int(row["offset"], 0)
        word = struct.unpack_from(">I", before, offset)[0]
        assert word == int(row["expected"], 0) and word & 0xFC00FFFF == 0x19
        swapped = (word & 0x1F0000) << 5 | (word & 0x3E00000) >> 5 | 0x19
        assert swapped == int(row["replacement"], 0)
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"]
        struct.pack_into(">I", expected, offset, swapped)
    assert expected == after
    offset = elf_slot_offset(elf, entry, len(after))
    retail = rom[module.match.ROM:module.match.ROM + len(after)]
    assert elf[offset:offset + len(after)] == retail

    # Use the existing semantic tests with today's objects and C body.
    # Their historical setUpClass builds a different guard ledger.
    case = suite()
    case.out = temp / name
    case.out.mkdir()
    case.rom = rom
    case.table = struct.unpack_from(">22I", rom, module.TABLE_ROM)
    symbols = {"D_800BE9E4": module.STEP}
    case.raw = list(bound_blob(before, refs, symbols))
    case.fitted = list(bound_blob(after, refs, symbols))
    case.retail = list(struct.unpack(">%dI" % (len(after) // 4), retail))
    assert case.fitted == case.retail
    with patch.object(module.candidate, "SELECTED", body):
        case.test_02_signed_boundaries_gate_priority_wrapping_and_all_words()
        case.test_03_live_step_aliases_and_repeated_sentinel_updates()
        case.test_04_native32_all_timer_bits_and_typed_callback_controls()
        case.test_05_both_original_callback_windows_all_registry_slots()
        case.test_06_literal_private_fault_prefixes_and_inactive_global()
    print(name, "passed with two operand swaps", flush=True)



def check_curve(raw, temp, rom, elf):
    from tools.tests import game_effect_curve_callback_151a175c_oracle as guest
    from tools.tests import game_effect_curve_callback_151a175c_callers as callers
    from tools.tests import game_effect_curve_callback_151a175c_native as native

    name = "func_151A175C"
    before, refs = payload(raw, name)
    after, fitted_refs = payload(GAME / "build" / (str(SOURCE) + ".o"), name)
    assert refs == fitted_refs and len(before) == len(after) == 384
    assert before[58*4:59*4] == after[58*4:59*4]
    assert before[75*4:76*4] == after[75*4:76*4] == bytes.fromhex("84830038")
    changes = {i for i in range(0, 384, 4) if before[i:i+4] != after[i:i+4]}
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert len(rows) == len(changes) == 35
    for row in rows:
        offset = int(row["offset"], 0)
        changes.remove(offset)
        assert int(row["expected"], 0) == struct.unpack_from(">I", before, offset)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", after, offset)[0]
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"]

    symbols = {"D_800BE9E4": 0x800BE9E4}
    candidate = list(bound_blob(before, refs, symbols))
    fitted = list(bound_blob(after, fitted_refs, symbols))
    retail = list(struct.unpack_from(">96I", rom, 0x1CEC0C))
    offset = elf_slot_offset(elf, guest.ENTRY, 384)
    assert fitted == retail == list(struct.unpack_from(">96I", elf, offset))
    seen = set()
    cases = guest.cases()
    assert len(cases) == 392
    for case in cases:
        machines = []
        for words in (retail, candidate, fitted):
            m = guest.Oracle(words, case)
            m.run()
            assert guest.public(m.memory) == guest.public(guest.reference(case, m.initial))
            assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
            assert m.f[20:] == m.before_f[20:]
            machines.append(m)
        original, _, linked = machines
        assert (original.memory, original.r, original.f, original.trace) == (
            linked.memory, linked.r, linked.f, linked.trace)
        seen.update(original.visits)
    assert set(range(guest.ENTRY, guest.ENTRY + 384, 4)) <= seen
    (temp / "selected-source.c").write_bytes((GAME / SOURCE).read_bytes())
    (temp / "independent-selected.o").write_bytes(raw.read_bytes())
    with patch.object(guest, "out", temp), patch.object(native, "out", temp):
        dispatch = callers.main()
        assert dispatch["cases"] == 784
        profiles = native.main()["profiles"]
        assert set(profiles) == {"-O0", "-O2", "-O3"}
        assert all(p["cases"] == 392 and p["negative_controls"] == 13
                   and p["UBSan"] for p in profiles.values())


def main():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        temp = Path(folder)
        raw = temp / "effects.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", raw, SOURCE],
                       cwd=GAME, check=True)
        check_curve(raw, temp, rom, elf)
        check(colour, colour.ThresholdRecordTests, 78, (31, 62), raw, temp, rom, elf)
        check(growth, growth.GameEffectLifetimeGrowthMatchTests, 67, (31, 60), raw, temp, rom, elf)


if __name__ == "__main__":
    main()
