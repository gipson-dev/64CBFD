"""Check the direct recorded-input step and its live controller polling gate."""
import csv
import itertools
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_recorded_input_step as model

OWNER = "build/src/game/generated_20A990.c.o"
NAME = "func_151DD8C0"


def check_window(rom, compiled):
    # The archived test also asserts that the parent is a stub. It now polls
    # controllers, so exercise the actual linked gate against the reference.
    window = list(struct.unpack_from(">15I", rom, model.WINDOW_ROM))
    connected = {model.source.ENTRY + 4*i: word for i, word in enumerate(compiled)}
    modes = {(a, b) for x in range(256) for a, b in ((x, 0), (0, x), (x, 2), (2, x))}
    for count, ((a, b), index, phase) in enumerate(
            itertools.product(sorted(modes), (0, 499), (0, 8)), 1):
        initial, _ = model.fixture(model.Case(index=index))
        model.put(initial, 0x800E0B94, a, 1)
        model.put(initial, 0x800E0B95, b, 1)
        active = a == 2 or b == 2
        expected = model.reference(initial) if active else dict(initial)
        if active:
            model.put(expected, model.STACK + phase + 0x54, 1)
        cpu = model.InputOracle(window, initial, phase, model.WINDOW, connected)
        cpu.r[10] = 7
        cpu.code = model.WindowCode(cpu.code, cpu)
        try:
            cpu.run()
        except model.WindowBoundary:
            pass
        else:
            raise AssertionError("missed caller boundary")
        assert cpu.memory == expected and cpu.r[9] == int(active) and cpu.r[10] == 7
        assert cpu.calls == ([(model.source.ENTRY, ())] if active else [])
    print("Controller gate cases", count)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    assert args[-3] == "-o"
    obj = tmp / "input.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert len(code) == 172 and len(refs) == 12
    assert (code, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, offset, size in [(model.source.ENTRY, 0x20ad70, 176),
                                  (model.WINDOW, model.WINDOW_ROM, 60)]:
        slot = elf_slot_offset(elf, address, size)
        assert elf[slot:slot+size] == rom[offset:offset+size]
    jal = struct.pack(">I", 0x0c000000 | (model.source.ENTRY >> 2 & 0x03ffffff))
    assert [m.start() for m in re.finditer(re.escape(jal), rom) if m.start() % 4 == 0] == [0x493b4]
    test = model.RecordedInputTests()
    test.out, test.receipt = tmp, {}
    test.truth = list(struct.unpack_from(">43I", rom, 0x20ad70))
    direct = list(bound_blob(code, refs, model.SYMBOLS))
    fitted = list(bound_blob(*payload(GAME / OWNER, NAME), model.SYMBOLS))
    linked = list(struct.unpack_from(">43I", elf, elf_slot_offset(elf, model.source.ENTRY, 172)))
    assert direct == fitted == linked == test.truth
    test.images = [direct, fitted, linked]
    test.test_02_signed_ticks_buttons_all_stick_bytes_and_eight_alias_layouts()
    test.test_05_fired_literal_access_prefixes_preserve_complete_fitted_state()
    check_window(rom, direct)

    # Adapt the four mutations whose expressions changed during scheduling.
    source = (GAME / args[-1]).read_text()
    lo, hi = model.source.function_span(source, NAME)
    body = source[lo:hi]
    with patch.dict(model.source.SELECTED, {NAME: body}):
        controls = model.controls()
        controls.update(drop_start=body.replace("0x1000", "0"),
                        wrong_button_field=body.replace("record->buttons", "record->ticks"),
                        wrong_timestamp=body.replace("ticks = record->ticks", "ticks = record[1].ticks"),
                        missing_gap_clear=body.replace("D_800E0BD2 = 0;", ""))
        assert len(set(controls.values())) == 12
        with patch.object(model, "controls", return_value=controls):
            test.test_04_native32_wrapping_integer_arithmetic_and_defined_controls()
    print(test.receipt)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
