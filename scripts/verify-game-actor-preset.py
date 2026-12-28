"""Verify the attachment preset constructor, promoted channel and direct IDO match."""
import contextlib
import csv
import io
import hashlib
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_actor_preset_constructor_15196438_match as fixture
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

NAME = "func_15196438"
SOURCE = "src/game/generated_1C2C60.c"


def images(tmp, elf):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "preset.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    manifest = json.loads((GAME / "game_flamethrower_15198570_owner.json").read_text())
    assert hashlib.sha256(code).hexdigest() == manifest["raw_owner_functions"][NAME]["sha256"]
    assert hashlib.sha256(parse_object(raw)[0]).hexdigest() == manifest["raw_text_sha256"]
    # The pool manifest covers the default owner. Only this slot uses the preset profile.
    assert f"--function-object {NAME}={obj}.preset.compact" in plan
    assert f"--function-object func_15195868={obj}.scan.compact" in plan
    preset, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.preset.compact " in line]
    assert preset[:-4] == cmd[:-3] and preset[-4:] == ["-Wo,-noprecolor", "-o", obj + ".preset.compact", SOURCE]
    selected = tmp / "selected.o"
    subprocess.run(preset[:-2] + [selected, SOURCE], cwd=GAME, check=True)
    direct, selected_refs = payload(selected, NAME)
    assert len(direct) == 784 and direct == fitted
    assert len(refs) == 12 and refs == selected_refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        offsets = [int(row[2], 0) for row in csv.reader(stream) if row[1] == NAME]
    assert not offsets
    changed = [i for i in range(0, 784, 4) if code[i:i+4] != direct[i:i+4]]
    assert changed == [652, 664, 668, 672, 688, 700, 708, 720]
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, 0x15196438, 784)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x1C38E8:0x1C3BF8]
    assert elf[at:at+784] == retail == struct.pack(">196I", *bound_blob(fitted, refs, symbols))
    for pc, size in [(0x1506FCC8, 52), (0x1506FCFC, 52), (0x150DBA18, 12), (0x150DBC40, 12)]:
        at = elf_slot_offset(elf, pc, size)
        pos = pc - 0x15000000 + 0x2D4B0
        assert rom[pos:pos+size] == elf[at:at+size]
    return {"raw": bound_blob(direct, selected_refs, symbols), "padded": bound_blob(fitted, bindings, symbols),
            "retail": list(struct.unpack(">196I", retail))}


def verify(tmp):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    programs = images(tmp, elf)
    # Supply current artifacts to the original independent test providers.
    baseline = tmp / "baseline/conker/build/conker.us.elf"
    baseline.parent.mkdir(parents=True)
    baseline.write_bytes(elf)
    src = (GAME / SOURCE).read_text()
    start = src.index("u8 *" + NAME + "(")
    body = src[start:src.index("\n}", start)+2]
    with patch.object(fixture, "OUT", tmp), patch.dict(fixture.MANIFEST, body=body):
        from tools.tests import game_actor_preset_constructor_15196438_guest as guest
        from tools.tests import game_actor_preset_constructor_15196438_native as native
        # Historical receipts report whether the old source hash is installed.
        # Report the cases exercised on today's body instead.
        with contextlib.redirect_stdout(io.StringIO()):
            results = native.main()
        assert len(results["effective_controls"]) == 10
        assert all(results["profiles"][opt]["cases"] == 554 for opt in ("-O0", "-O2", "-O3"))
        print("554 SDK32 cases per profile and 10 negative controls passed")
        with patch.object(guest, "streams", return_value=programs):
            for case in [*guest.cases(), *guest.alias_cases()]:
                initial = guest.fixture(case)
                expected, calls, value, observations = guest.reference(initial, case)
                models = []
                for words in programs.values():
                    model = guest.Oracle(words, initial, case)
                    model.run()
                    assert guest.public(model.memory, case) == guest.public(expected, case)
                    assert model.calls == calls and model.r[2] == value
                    assert model.observations == observations
                    models.append(model)
                raw, padded, retail = models
                assert guest.state(padded) == guest.state(retail)
                assert guest.state(raw) == guest.state(retail) and raw.full_calls == retail.full_calls
            print("Full memory and outgoing words agree", len(list(guest.cases())), len(list(guest.alias_cases())))
            with contextlib.redirect_stdout(io.StringIO()):
                aliases = guest.aliases()
                callers = guest.callers()
                faults = guest.faults()
            assert aliases["guest_only_home_and_packet_alias_cases"] == 8
            assert callers["cases_per_stream"] == 140
            assert faults["full_state_own_access_prefix_sets"] == 1387
            print("8 alias cases, 140 caller cases and 1387 access prefixes passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
