"""Verify the unguarded route snap against the US image and route models."""
import csv
from itertools import product
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_route_snap as suite

source = suite.source
UNIT = "src/game/generated_B3020.c"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    preprocess, = [line.split(" > ")[0] for line in plan.splitlines() if f" > build/{UNIT}" in line]
    unit = tmp / "route.c"
    unit.write_bytes(subprocess.check_output(shlex.split(preprocess), cwd=GAME))
    raw = tmp / "route.o"
    subprocess.run([*cmd[:-2], raw, unit], cwd=GAME, check=True)
    code, refs = payload(raw, source.FUNCTION)
    fitted, bindings = payload(GAME / obj, source.FUNCTION)
    assert len(code) == 472 and code == fitted and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert all(row["function"] != source.FUNCTION for row in csv.DictReader(f))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    test = suite.ActorRouteSnapTests()
    test.root = GAME.parent
    test.out = tmp
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.truth = struct.unpack_from(">118I", test.rom, source.ROM)
    test.words = list(bound_blob(code, refs, symbols, elf_order=True))
    test.fixed = list(bound_blob(fitted, bindings, symbols, elf_order=True))
    assert test.words == test.fixed == list(test.truth)
    test.helpers = {}
    for entry, count in {**suite.HELPERS, source.ENTRY: 118}.items():
        at = elf_slot_offset(elf, entry, count*4)
        offset = entry - 0x14FD2B50
        assert elf[at:at+count*4] == test.rom[offset:offset+count*4]
        if entry != source.ENTRY:
            words = struct.unpack_from(f">{count}I", test.rom, offset)
            test.helpers.update(zip(range(entry, entry+count*4, 4), words))

    owner = (GAME / UNIT).read_text()
    (tmp / "before-00").write_text(owner)
    (tmp / "before-01").write_bytes(elf)
    start = owner.index("void " + source.FUNCTION + "(u8 *actor) {")
    body = owner[start:owner.index("\n}", start)+2]
    with patch.object(source, "SELECTED", body):
        controls = suite.controls()
        link = "neighbors[i + 9] * 0x10 + 0xE] == 4"
        controls["wrong-type"] = body.replace(link, link[:-1] + "3")
        controls["first-class"] = body.replace(link, link + " && kind == 0")
        assert all(value != body for value in controls.values())
        with patch.object(suite, "controls", return_value=controls):
            test.test_02_native32_O2_O0_UBSan_all_angles_and_controls()
    print(json.loads((tmp / "native.json").read_text()), flush=True)
    test.test_06_original_retained_parent_window_and_complete_parent_slot()
    print(json.loads((tmp / "caller.json").read_text()), flush=True)
    seen = set()
    count = 0
    for p in suite.corpus():
        memory, args = suite.fixture(p)
        models = test.compare(memory, args, p[4], (count & 1)*8)
        seen.update(models[0].visits)
        count += 1
    for steps, angle in product((0, 1, 2, 7), (0, 0x8000, 0xFFFF)):
        memory, args = suite.fixture((0, steps, -1, 0, angle, 0x43360B61, 0), 1)
        test.compare(memory, args, angle)
        count += 1
    print(count, "guest cases", len(set(range(source.ENTRY, source.ENTRY+472, 4)) & seen),
          "target words visited", flush=True)
    test.test_05_fault_prefixes_and_conversion_fail_closed()
    print(json.loads((tmp / "faults.json").read_text()))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
