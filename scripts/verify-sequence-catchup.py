"""Check the selected sequence catch-up object, its prologue and live slot transitions."""
import csv
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_sequence_catchup_oracle as model
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_sequence_catchup_match import SequenceCatchupTests

NAME = "func_1501E2F8"
OWNER = "build/src/game/generated_49D30.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    unit = OWNER + ".catchup.compact"
    assert plan.count("--function-object " + NAME + "=" + unit) == 1
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + unit + " " in line]
    assert "-O2" in args and "-g3" not in args and args[-3] == "-o"
    obj = tmp / "catchup.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fitted) == 264 and len(refs) == len(bindings) == 14
    assert code[:4] == bytes.fromhex("27bdffc8")

    # Move each instruction with its own binding. All helper calls stay in place.
    order = [0, 1, 2, 3, 4, 7, 8, 9, 10, 5, 6, 11, 18, 14, 15, 16, 17, 12, 13]
    order.extend(range(19, 66))
    assert sorted(order) == list(range(66))
    assert b"".join(code[4*i:4*i+4] for i in order) == fitted
    assert {4*i: refs[4*j] for i, j in enumerate(order) if 4*j in refs} == bindings
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [
        4*i for i, j in enumerate(order) if i != j]
    for row in rows:
        pos = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, pos)[0] == int(row["expected"], 0)
        assert struct.unpack_from(">I", fitted, pos)[0] == int(row["replacement"], 0)
        for label, reloc in (("expected", refs), ("replacement", bindings)):
            value = ";".join(":".join(pair) for pair in reloc.get(pos, ())) or "-"
            assert row[label + "_relocations"] == value

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    slot = elf_slot_offset(elf, model.ENTRY, 264)
    assert elf[slot:slot+264] == rom[0x4b7a8:0x4b8b0]
    jal = struct.pack(">I", 0x0c000000 | (model.ENTRY >> 2 & 0x03ffffff))
    assert [m.start() for m in re.finditer(re.escape(jal), rom) if m.start() % 4 == 0] == [0x466a0]
    call = elf_slot_offset(elf, 0x466a0 + 0x14fd2b50 - 4, 12)
    assert elf[call:call+12] == rom[0x4669c:0x466a8]
    suite = SequenceCatchupTests()
    suite.out = tmp
    suite.raw = bound_blob(code, refs, model.symbols())
    suite.words = bound_blob(fitted, bindings, model.symbols())
    suite.retail = list(struct.unpack_from(">66I", rom, 0x4b7a8))
    assert suite.words == suite.retail
    suite.test_02_signed_gates_live_transitions_and_slot_zero_restart()
    suite.test_03_all_active_and_flag_bytes()
    for low in (0, 0x7ffc, 0x8000, 0xfffc):
        symbols = model.symbols()
        for i, key in enumerate(sorted(k for k in symbols if k.startswith("D_"))):
            symbols[key] = 0x80200000 + (i << 16) + low
        raw = bound_blob(code, refs, symbols)
        linked = bound_blob(fitted, bindings, symbols)
        assert [raw[j] for j in order] == linked
        for case in (model.Case(), model.Case(slot=1, mode=6), model.Case(flag=255)):
            suite.contract(raw, case, s=symbols)
            suite.contract(linked, case, s=symbols)
    print("66 words, 13 guards, 576 guest cases, 2048 byte gates and four rebases passed", flush=True)
    return (GAME / args[-1]).read_text()


def native(tmp, source):
    body = re.search(r"^void func_1501E2F8\(s32 slot\) \{.*?^}", source, re.M | re.S)[0]
    assert body in model.candidate.SELECTED
    tests = [(body, opt, 0) for opt in ("-O0", "-O2", "-O3")]
    tests.extend((variant, "-O2", 1) for variant in model.controls().values())
    for text, opt, status in tests:
        driver = tmp / "native.c"
        exe = tmp / "native"
        driver.write_text(model.native_source(text))
        subprocess.run(native_command(opt) + ["-mstackrealign", driver, "-o", exe],
                       cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=10).returncode == status
    print("Direct and typed native calls passed at three profiles, 11 controls detected")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        native(Path(directory), verify(Path(directory)))
