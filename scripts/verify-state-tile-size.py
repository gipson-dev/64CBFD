"""Verify the direct first-tile-size match and guest and native behavior."""
import csv
from dataclasses import replace
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests import game_state_command_update_150f5a54_callers as caller
from tools.tests import game_state_command_update_150f5a54_guest as guest
from tools.tests import game_state_command_update_150f5a54_native as native
from tools.tests import game_state_command_update_150f5a54_reference as model

GAME = ROOT / "conker"
NAME = "func_150F5A54"
OWNER = "build/src/game/generated_1228D0.c.o"


def check_guest(streams, table, window):
    rows = model.cases()
    seen = set()
    for case in rows:
        expected, _, status, trace = model.reference(model.fixture(case), case)
        machines = [model.Oracle(words, case).run() for words in streams]
        first = machines[0]
        assert all(guest.state(m) == guest.state(first) for m in machines[1:])
        assert model.public(first.memory) == expected and first.fcsr == status
        assert not first.calls and first.r[2] == 0
        assert [e for e in first.trace if not model.STACK-1024 <= e[1] < model.STACK+2048] == trace
        seen.update(first.visits)
    assert seen == {model.ENTRY + 4*i for i in range(109) if i not in (7, 52, 62, 84, 86)}
    print("Guest cases", len(rows), "access cuts", guest.run_faults(streams),
          "sparse runs", guest.sparse(streams), "storage faults", guest.required_faults(streams))

    # Exercise the actual dispatch and return instructions around the indirect call.
    cases = rows[::5]
    for seed, case in enumerate(cases):
        case = replace(case, seed=seed)
        initial = model.fixture(case)
        node, actor, *_ = model.addresses(case)
        initial[node+7] = 21
        initial.update({caller.TABLE+i: value for i, value in enumerate(table)})
        model.put(initial, model.STACK+case.phase+0x2C8, 0x90000)
        expected = model.reference(initial, case)[0]
        for words in streams:
            m = caller.run(caller.Oracle(window, words, case, initial))
            assert m.return_hits == 1 and m.r[18] == 0 and m.boundary == caller.CONTINUE
            assert m.calls == [(model.ENTRY, (node, actor))] and model.public(m.memory) == expected
            assert m.r[29] == model.STACK+case.phase and m.f[20:] == m.before_f[20:]
            assert all(m.r[j] == m.before[j] for j in (*range(16, 24), 28, 29, 30))
    print("Caller cases", len(cases))


def check_native(tmp, source, retail):
    (tmp / "original-function.bin").write_bytes(retail)
    with patch.object(native, "O", tmp):
        count = native.vectors()
    start, end = native.function_span(source, NAME)
    body = source[start:end]
    (tmp / "native-types.h").write_text('#include <ultra64.h>\ns32 func_150F5A54(u8 *, u8 *);\n')
    driver = tmp / "driver.c"
    driver.write_text('#include "native-types.h"\n#include "native-vectors.h"\n' + native.HARNESS)
    controls = [
        ("remaining = 1", "remaining = 2"),
        ("coordinate = 2", "coordinate = 3"),
        ("84.0f", "83.0f"),
        ("58.0f * factor", "57.0f * factor"),
        ("factor = 1.0f - factor", "factor = factor - 1.0f"),
        ("coordinate & 0xFFF", "coordinate & 0xF"),
        ("source == NULL", "source != NULL"),
        ("== 5", "== 4"),
        ("*(s32 *)(node + 0x38) = 1", "*(s32 *)(node + 0x38) = 2"),
        ("*(s32 *)(node + 0x38) = 2", "*(s32 *)(node + 0x38) = 1"),
    ]
    trials = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    for old, new in controls:
        assert old in body
        trials.append(("-O2", body.replace(old, new), 42))
    for opt, code, expected in trials:
        unit = tmp / "tile.c"
        unit.write_text('#include "native-types.h"\n' + code + '\n')
        binary = tmp / "tile"
        subprocess.run(native.command(opt) + [str(unit), str(driver), "-o", str(binary)], cwd=ROOT, check=True)
        assert subprocess.run([binary], cwd=tmp, timeout=30).returncode == expected
    print("Native cases per profile", count, "controls", len(controls))


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "tile.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert not refs and not bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x122F04:0x1230B8]
    at = elf_slot_offset(elf, model.ENTRY, 436)
    assert raw == fitted == elf[at:at+436] == retail
    table = rom[0x228C80:0x228CEC]
    at = elf_slot_offset(elf, caller.TABLE, 108)
    assert table == elf[at:at+108] and struct.unpack_from(">I", table, 84)[0] == model.ENTRY
    offset = 0x5D918 + caller.START - 0x15030468
    window = list(struct.unpack_from(">17I", rom, offset))
    check_guest([list(struct.unpack(">109I", x)) for x in (retail, raw, fitted)], table, window)
    check_native(tmp, (GAME / cmd[-1]).read_text(), retail)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
