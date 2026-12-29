"""Verify the record maximum loops and the caller's two delay-slot arguments."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_record_maximum_scan import ENTRY, FUNCTION, ROM
from tools.tests import game_record_maximum_native as native
from tools.tests import game_record_maximum_oracle as model
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_record_maximum_match import CallerCode, CallerCut, Join, RecordMaximumMatchTests

SOURCE = "src/game/generated_49D30.c"


def verify(raw, fitted, ledger, source, tmp):
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(fitted, FUNCTION)
    assert len(code) == len(target) == 420 and len(refs) == len(bindings) == 18
    before, after = (struct.unpack(">105I", data) for data in (code, target))
    changes = [i for i in range(105) if before[i] != after[i] or refs.get(i*4) != bindings.get(i*4)]
    assert len(changes) == 39
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == FUNCTION]
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in changes]
    for row, i in zip(rows, changes):
        for field, words, reloc in (("expected", before, refs), ("replacement", after, bindings)):
            assert int(row[field], 0) == words[i]
            spec = ";".join(":".join(pair) for pair in reloc.get(i*4, [])) or "-"
            assert row[field + "_relocations"] == spec

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[FUNCTION] == ENTRY
    slot = elf_slot_offset(elf, ENTRY, 420)
    assert elf[slot:slot+420] == rom[ROM:ROM+420]
    test = RecordMaximumMatchTests()
    test.out = tmp
    test.truth = list(struct.unpack_from(">105I", rom, ROM))
    test.raw = list(bound_blob(code, refs, symbols))
    test.normalized = list(bound_blob(target, bindings, symbols))
    assert test.normalized == test.truth
    test.test_02_original_raw_C_normalized_all_words_and_signed_priority()
    test.test_03_guest_alias_gating_and_all_access_fault_prefixes()
    print(json.loads((tmp / "guest.json").read_text()))
    print(json.loads((tmp / "aliases-faults.json").read_text()))

    start = elf_slot_offset(elf, 0x1501D348, 1892)
    caller = rom[0x4A7F8:0x4AF5C]
    assert elf[start:start+1892] == caller
    cut = list(struct.unpack_from(">4I", caller, 0x1501D9C4 - 0x1501D348))
    assert cut == [0x0D407395, 0x02A02025, 0x0D408AE9, 0x02A02025]
    count = 0
    for case in model.cases():
        if case[1] > 30:
            continue
        slot = case[0]
        memory = model.fixture(case)
        expected = model.reference(memory, slot)
        for words in (test.truth, test.raw):
            helper = dict(zip(range(ENTRY, ENTRY + 420, 4), words))
            m = CallerCut(cut, memory, 0xDEADBEEF, helpers=helper, entry=0x1501D9C4)
            m.r[21] = slot
            m.code = CallerCode(m.code, m)
            sp = m.r[29]
            with test.assertRaises(Join):
                m.run()
            assert m.memory == expected and m.calls == [(ENTRY, (slot,)), (0x15022BA4, (slot,))]
            assert (m.r[21], m.r[29], m.r[31]) == (slot, sp, 0x1501D9D4)
        count += 1

    text = source.read_text()
    start = text.index("void " + FUNCTION + "(s32 slot) {")
    body = text[start:text.index("\n}", start)+2]
    driver, unit, exe = tmp / "driver.c", tmp / "scan.c", tmp / "scan"
    driver.write_text(native.program())
    variants = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    for control in native.controls(body).values():
        assert control != body
        variants.append(("-O2", control, 21))
    for opt, variant, status in variants:
        unit.write_text(native.HEADER + variant + "\n")
        subprocess.run([*native_command(opt), "-fno-strict-aliasing", unit, driver, "-o", exe],
                       cwd=GAME.parent, check=True)
        assert subprocess.run([exe]).returncode == status
    print(count, "caller cases,", sum(1 for _ in model.cases()), "native cases per profile,",
          len(variants) - 3, "controls")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if line.endswith(" -o " + obj + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "maximum.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / obj, GAME / "retail_word_patches.us.csv", GAME / SOURCE, tmp)
