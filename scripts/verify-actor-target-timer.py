"""Check the unguarded actor timer, its script result and native side effects."""
import csv
import hashlib
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_target_timer_match as model

NAME = "func_1508D850"
ENTRY = 0x1508D850
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == 460 and len(refs) == 16
    assert code == output and refs == bindings
    assert hashlib.sha256(code).hexdigest() == "ab81695a5e81d361f6b34284a44efdfb16e96b19189fd380922d29e237d967cb"
    with table.open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        pos = elf_slot_offset(elf, addr, count * 4)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+4*count] == rom[start:start+4*count]
        return list(struct.unpack_from(f">{count}I", rom, start))

    case = model.ActorTargetTimerMatchTests()
    case.root, case.out, case.rom = GAME.parent, tmp, rom
    case.values = {"conker/conker.us.bin": rom}
    case.words = list(bound_blob(code, refs, symbols))
    case.normalized_words = list(bound_blob(output, bindings, symbols))
    case.retail = linked(ENTRY, 115)
    assert case.words == case.normalized_words == case.retail
    case.random = linked(model.oracle.RANDOM, 25)
    case.notify = linked(model.oracle.NOTIFY, 26)
    for address, count in [(0x150AE12C, 26), (0x1509DFC4, 262), (0x150ADFD8, 20)]:
        linked(address, count)
    case.cases = list(model.oracle.cases())
    recovery = model.recovery.ActorTargetTimerRecoveryTests
    recovery.test_02_complete_public_buffers_stores_callbacks_and_ABI(case)
    recovery.test_04_real_64bit_float_RNG_and_incidental_integer_result(case)
    recovery.test_05_real_notification_wrapper_and_fired_access_cuts(case)
    recovery.test_06_target_publication_alias_and_actual_returning_caller(case)
    case.test_02_literal_states_and_raw_entire_private_trace()
    case.test_03_actual_indirect_script_return_is_stored()
    case.test_11_backed_guest_target_width_and_shift_count()
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))

    # Only guest code can observe the incidental V0 on the fallthrough path.
    text = source.read_text()
    start = text.index("s32 " + NAME + "(s32 slot) {")
    body = text[start:text.index("\n}", start)+2]

    def run(candidate, opt="-O2", sanitize=False):
        unit, exe = tmp / "timer.c", tmp / "timer"
        unit.write_text(model.oracle.native_harness(candidate, case.cases))
        subprocess.run([*model.native_command(opt, sanitize), "-Wno-return-type", "-mstackrealign",
                        "-fno-strict-aliasing", unit, "-o", exe], cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=30).returncode

    for opt, sanitize in [("-O0", False), ("-O2", False), ("-O2", True)]:
        assert run(body, opt, sanitize) == 0
    controls = [
        ("threshold < timers[slot]", "threshold <= timers[slot]"),
        ("] < (s32)", "] <= (s32)"),
        ("D_800872E8[D_800E0BD0]", "(u8)D_800872E8[D_800E0BD0]"),
        ("if (timers[slot] == 0)", "if (((s32 *)((u8 *)D_800D23B0 + 0x29C))[slot] == 0)"),
        ("distance > 2000.0f", "distance >= 2000.0f"),
    ]
    for old, new in controls:
        assert body.count(old) == 1 and run(body.replace(old, new)) in (21, 23), old
    print(len(case.cases), "fixtures per native profile,", len(controls), "effective controls")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "timer.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
