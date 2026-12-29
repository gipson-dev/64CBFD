"""Replay route setup from the current IDO build through the US caller and helpers."""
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
from tools.tests import test_game_route_record_setup as model
from tools.tests.test_game_route_record_reload import RouteRecordReloadTests

NAME = "func_150870D0"
ENTRY = 0x150870D0
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == 640 and len(output) == 640 and len(refs) == len(bindings) == 26
    assert hashlib.sha256(code).hexdigest() == "6e15559fd0bccbaf400ed47de6811c4354fa1958736f449604edd9f188bdfc95"
    with table.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0)//4 for r in rows] == [
        35, 70, 71, 72, 73, 74, 75, 76, 82, 83, 84, 117, 118, 125, 128]
    # The seed load and the selected byte store now issue in retail order.
    assert code[126*4:128*4] == output[126*4:128*4]
    for index in (125, 128):
        assert (struct.unpack_from(">I", code, index*4)[0] ^
                struct.unpack_from(">I", output, index*4)[0]) == (23 ^ 30) << 16
    replay = bytearray(code)
    moved = dict(refs)

    def describe(records):
        return ";".join(f"{kind}:{symbol}" for kind, symbol in records) or "-"

    for row in rows:
        offset = int(row["offset"], 0)
        assert row["omit"] == "false" and not row["insert_after"]
        assert struct.unpack_from(">I", code, offset)[0] == int(row["expected"], 0)
        assert row["expected_relocations"] == describe(moved.pop(offset, []))
        assert row["replacement_relocations"] == describe(bindings.get(offset, []))
        if offset in bindings:
            moved[offset] = bindings[offset]
        struct.pack_into(">I", replay, offset, int(row["replacement"], 0))
    assert replay == output and moved == bindings

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        pos = elf_slot_offset(elf, addr, count * 4)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+4*count] == rom[start:start+4*count]
        return list(struct.unpack_from(f">{count}I", rom, start))

    case = RouteRecordReloadTests()
    case.root, case.out = GAME.parent, tmp
    case.values = {"conker/conker.us.bin": rom, "conker/build/conker.us.elf": elf}
    case.words = list(bound_blob(code, refs, symbols))
    case.normal = list(bound_blob(output, bindings, symbols))
    case.truth = linked(ENTRY, 160)
    assert case.normal == case.truth
    linked(0x1509E1B0, 6)
    case.helpers = {}
    for addr, count in model.HELPERS.items():
        case.helpers.update(zip(range(addr, addr+count*4, 4), linked(addr, count)))
    case.test_01_full_semantic_cases_real_helpers_and_saved_ABI()
    case.test_05_whole_Game_call_scan_and_three_argument_window()
    case.test_10_normalized_full_states_prefixes_return_restore_and_join_controls()
    for path in sorted(tmp.glob("*.json")):
        evidence = json.loads(path.read_text())
        # Historical harness metadata describes its private experiment.
        for key in ("production_installed", "matching_credit"):
            evidence.pop(key, None)
        print(path.stem, evidence)

    text = source.read_text()
    start = text.index("void " + NAME + "(s32 key,")
    body = text[start:text.index("\n}", start)+2]
    harness, count = model.native_text(text, body)
    controls = [
        ("func_15086D48(key)", "func_15086D48(0)"),
        ("(s32)((u32)playerCount", "(u8)((u32)playerCount"),
        ("i >= D_8008FD90", "i >= (u8)D_8008FD90"),
        ("i < D_800D2398", "i < playerCount"),
        ("offset += 0x84;", "offset += 0x80;"),
    ]
    runs = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    for old, new in controls:
        assert body.count(old) == 1
        runs.append(("-O2", body.replace(old, new), 23))
    for opt, candidate, status in runs:
        unit = tmp / "native.c"
        exe = tmp / "native"
        unit.write_text(harness.replace(body, candidate, 1))
        subprocess.run([*model.base.native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                        unit, "-o", exe], cwd=GAME.parent, check=True)
        result = subprocess.run([exe], capture_output=True, timeout=30)
        assert (result.returncode, result.stdout, result.stderr) == (status, b"", b"")
    print(count, "cases per native profile and five effective controls")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "route.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
