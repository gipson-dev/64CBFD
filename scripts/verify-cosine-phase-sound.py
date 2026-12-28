"""Replay the direct cosine phase callback and both indirect dispatch windows."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import test_game_cosine_phase_sound_match as model
from tools.tests.test_game_view_list_setup import ViewListSetupTests

NAME = "func_1510ADD8"
OWNER = "build/src/game/generated_137ED0.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    assert args[-3] == "-o"
    obj = tmp / "motion.o"
    subprocess.run(args[:-2] + [obj.relative_to(GAME), args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert (code, refs) == payload(GAME / OWNER, NAME)
    assert len(code) == 264 and len(refs) == 11
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    class CurrentMotion(model.GameCosinePhaseSoundMatchTests):
        root = GAME.parent
        out = tmp

        def receipt(self, name, values):
            print(name, values, flush=True)

    test = CurrentMotion()
    test.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, offset, size in [(0x1510add8, 0x138288, 264), (0x1509ebbc, 0xcc06c, 88),
                                  (0x15113ee0, 0x141390, 28), (0x15113fb8, 0x141468, 36)]:
        slot = elf_slot_offset(elf, address, size)
        assert elf[slot:slot+size] == test.rom[offset:offset+size]
    test.original = ViewListSetupTests.original.__func__(
        CurrentMotion, "original-motion", (GAME.parent / model.match.ASM).read_text(), NAME)
    test.prepared = {"qualified_compact": obj, "qualified_owner": GAME / OWNER}
    test.retail = list(struct.unpack_from(">66I", test.rom, 0x138288))
    test.raw = test.link(obj, "raw")
    test.fitted = test.link(GAME / OWNER, "fitted")
    assert test.raw == test.fitted == test.retail
    test.test_02_phase_ticks_flags_crossings_and_live_provider_mutations()
    test.test_03_constant_aliases_homes_and_period_capture()
    test.test_04_original_cosine_and_sound_flag4_path()
    test.test_05_original_installer_and_both_void_dispatch_windows()
    test.test_06_literal_fault_prefixes()
    test.test_07_GNU_rebases_including_relocated_LO16_read()

    # Adapt the two period mutations to the current branch-local snapshot.
    source = (GAME / args[-1]).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(model.candidate, "SELECTED", body):
        controls = model.controls()
        controls["wrong_second_threshold"] = body.replace("period <=", "period <")
        controls["stale_period"] = body.replace(
            "            *(f32 *)(state + 0x80) -= period;\n            *(s32 *)(state + 0x7C) = 0;",
            "            *(s32 *)(state + 0x7C) = 0;\n            *(f32 *)(state + 0x80) -= D_800A26B8;")
        assert len(set(controls.values()) | {body}) == len(controls) + 1
        with patch.object(model, "controls", return_value=controls), patch.object(
                model.candidate, "source_with", lambda mutant: source.replace(body, mutant)):
            test.test_08_native32_typed_calls_and_effective_controls()
            test.test_09_actual_IDO_controls_and_period_alias_counterexample()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir=GAME / "build") as directory:
        verify(Path(directory))
