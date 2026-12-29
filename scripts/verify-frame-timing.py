"""Verify frame timing scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15019F20"
SOURCE = "src/game_45B80.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 764 and len(refs) == 59 and len(bindings) == 62
    assert hashlib.sha256(code).hexdigest() == "06b4bade4aa6302dc38c8eb07b89f0ea30b8e5bd1ea90c38530fa3c27027e853"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 137 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15019F20
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x473D0:0x476CC]
    assert elf[pos:pos+764] == retail
    assert elf[pos+764:pos+768] == rom[0x476CC:0x476D0] == bytes(4)
    truth = struct.unpack(">191I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    from unittest.mock import patch
    from tools.tests import test_game_frame_timing_update as tests
    from tools.tests import game_frame_timing_oracle as model

    candidate = list(bound_blob(code, refs, symbols)) + [0]
    original = list(truth) + [0]
    count = 0
    for memory, mode, args in model.corpus():
        expected, calls, observations = model.reference(memory, mode)
        for phase in (0, 8):
            traces = []
            for words in (original, candidate):
                vm = model.TimingOracle(words, memory, mode, phase).run()
                assert model.public(vm.memory) == model.public(expected), (args, phase)
                assert vm.calls == calls and vm.observations == observations
                traces.append([event for event in vm.events if event[0] in ("R", "W")
                               and model.BASE <= event[1] < model.BASE + model.LENGTH])
            assert traces[0] == traces[1], (args, phase)
            count += 1
    assert count == 6860
    print(count, "cases with identical timing memory access order")

    check = tests.FrameTimingUpdateTests()
    check.root, check.rom = GAME.parent, rom
    check.truth, check.raw = original, candidate
    text = source.read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        check.out = Path(temp)
        check.padded = check.out / "timing.o"
        check.padded.write_bytes(fitted.read_bytes())
        check.test_06_actual53_word_caller_void_call_and_ignored_result()
        with patch.object(tests.source, "SELECTED", body):
            check.test_03_native32_O2_O0_UBSan_and_ten_effective_controls()
        for name in ("caller", "native"):
            print((check.out / (name + ".json")).read_text())


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "timing.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
