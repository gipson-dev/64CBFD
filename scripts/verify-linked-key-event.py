"""Check the direct linked key event callback against retail and SDK32."""
import itertools
import json
from pathlib import Path
import re
import runpy
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_linked_event_callback_match as tests
from tools.tests.game_linked_event_callback_oracle import Case, Oracle, fixture, literal_state, symbols
from tools.tests.test_game_projected_packet_draw import native_command

OBJ = "build/src/game/generated_15F680.c.o"


def guest(tmp, rom, text):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line)
    args = shlex.split(command)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    check = tests.LinkedEventCallbackTests()
    check.out, check.rom = tmp, rom
    check.retail = list(struct.unpack_from(">72I", rom, 0x160A38))
    check.words = list(struct.unpack_from(">72I", text, 0x133588))
    check.raw = tests.match.bound_blob(*tests.match.function_blob(raw), symbols())
    assert check.raw == check.words == check.retail
    check.test_02_all_byte_events_flags_keys_tags_and_mutable_callbacks()
    check.test_04_original_float_helper_and_real_inner_table()
    check.test_05_class_slots_and_three_original_dispatch_windows()
    for label in ("guest", "helper", "callers"):
        print(label, json.loads((tmp / f"match-{label}.json").read_text())["cases_per_body"])
    count = cuts = 0
    for alias, event, match, tag, callback, mutation in itertools.product(
            range(6), (0, 27, 45, 1), range(3), (0x87, 0xA5), (0, 1), (0, 3, 12, 16)):
        check.compare(Case(alias=alias, event=event, match=match, tag=tag,
                           callback=callback, mutation=mutation))
        count += 1
    # The previous guarded test expected a different raw PC at some faults.
    # The direct build must now agree even on the fault PC and delay slot.
    for case in (Case(), Case(match=1), Case(event=0, match=2, tag=0x87),
                 Case(event=27, mutation=15), Case(alias=2, match=1)):
        initial = fixture(case)
        for cut in range(Oracle(check.retail, initial, case).run().all_accesses):
            states = []
            for program in (check.retail, check.words, check.raw):
                machine = Oracle(program, initial, case)
                machine.cut = cut
                with check.assertRaises(tests.AccessBoundary):
                    machine.run()
                states.append((literal_state(machine), machine.current_pc, machine.delay_of))
            assert states[0] == states[1] == states[2]
            cuts += 1
    print(count, "alias cases,", cuts, "fault boundaries")


def native(tmp):
    source = (GAME / "src/game/generated_15F680.c").read_text()
    body = re.search(r"^void func_15133588\([^;]*?\) \{.*?^}", source, re.M | re.S).group()
    controls = tests.native.controls

    def mutations():
        variants = controls()
        variants["wrong_first_update"] = body.replace("= keys[1];", "= keys[0];")
        return variants

    with patch.object(tests.native.source, "SELECTED", body), patch.object(
            tests.native, "controls", mutations):
        program, negatives, count = tests.native.program()
    path = tmp / "events.c"
    path.write_text(program)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "events"
        subprocess.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
        print(opt, count, "native cases,", len(negatives), "negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({OBJ: [("func_15133588", 288, 3)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(Path(folder), rom, text)
        native(Path(folder))
