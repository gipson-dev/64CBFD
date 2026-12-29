"""Check slot transfer scheduling, private storage and callback order."""
from dataclasses import astuple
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
from tools.tests import test_game_slot_state_transfer_layout as model

NAME = "func_1508E89C"
ENTRY = 0x1508E89C
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 756 and len(refs) == len(bindings) == 26
    assert hashlib.sha256(code).hexdigest() == "532b7f08660ce87055dbe0ba2182198050678d0cfe91938cb6fa6cccf5e0c10b"

    # Rename the two short-lived mask registers and move the OR before the store.
    words = list(struct.unpack(">189I", code))
    words[19] ^= (25 ^ 11) << 16
    words[23] ^= (25 ^ 11) << 21
    words[26], words[27] = words[27] ^ ((12 ^ 25) << 11), words[26]
    words[29] ^= (12 ^ 25) << 16
    # Move both halves of the actor base together with their bindings.
    order = [143, 145, 142, 141, 146, 144]
    words[141:147] = [words[i] for i in order]
    assert struct.pack(">189I", *words) == output
    moved = dict(refs)
    moved[141*4] = moved.pop(143*4)
    moved[142*4] = moved.pop(145*4)
    assert moved == bindings

    def describe(entries):
        return ";".join(f"{kind}:{name}" for kind, name in entries) or "-"

    with table.open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert [int(row["offset"], 0) for row in rows] == [
        4*i for i in (19, 23, 26, 27, 29, *range(141, 147))]
    for row in rows:
        offset = int(row["offset"], 0)
        assert not row["insert_after"] and row["omit"] == "false"
        assert int(row["expected"], 0) == struct.unpack_from(">I", code, offset)[0]
        assert int(row["replacement"], 0) == words[offset//4]
        assert row["expected_relocations"] == describe(refs.get(offset, []))
        assert row["replacement_relocations"] == describe(bindings.get(offset, []))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        pos = elf_slot_offset(elf, addr, count * 4)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+4*count] == rom[start:start+4*count]
        return list(struct.unpack_from(f">{count}I", rom, start))

    truth = linked(ENTRY, 189)
    linked(0x1509E14C, 3)
    fitted_words = list(bound_blob(output, bindings, symbols))
    assert fitted_words == truth
    raw_words = list(bound_blob(code, refs, symbols))
    cases = list(model.oracle.cases())
    for suite, program in [(model.SlotTransferLayoutTests(), fitted_words),
                           (model.recovery.GameSlotStateTransferRecoveryTests(), raw_words)]:
        suite.root, suite.out = GAME.parent, tmp
        suite.words, suite.retail, suite.cases = program, truth, cases
        suite.values = {"conker/conker.us.bin": rom}
        if program is fitted_words:
            suite.test_02_literal_state_and_independent_public_reference()
            suite.test_03_every_sampled_access_cut_fires_and_has_identical_state()
            suite.test_11_actual_caller_window_with_normalized_complete_body()
        else:
            suite.test_02_independent_public_algorithm_and_provider_mutations()
            suite.test_03_guest_only_modular_slots_and_computed_null_guards()
            suite.test_07_actual_three_word_caller_window()
    for case in cases:
        for phase in (0, 8):
            a, b = [suite.model(words, case, phase).run() for words in (truth, raw_words)]
            assert (a.memory, a.events, a.private) == (b.memory, b.events, b.private)
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))

    text = source.read_text()
    start = text.index("s32 " + NAME + "(s32 destinationSlot,")
    body = text[start:text.index("\n}", start)+2]
    native(tmp, cases, body)


def native(tmp, cases, body):
    oracle = model.oracle
    rows = []

    def fmt(values):
        return ",".join("0x%Xu" % oracle.u32(v) for v in values)

    for case in cases:
        memory, args = oracle.fixture(case)
        observed = oracle.observation(*oracle.reference(memory, args, case), case)
        assert len(observed) == 71
        rows.append("{{%s},{%s}}" % (fmt(astuple(case)), fmt(observed)))
    harness = model.recovery.NATIVE.replace("ROWS", ",\n".join(rows))
    # The production helper now takes opaque actor pointers.
    harness = harness.replace("func_15062800(u8 *source,u8 *destination){",
        "func_15062800(struct struct127 *a,struct struct127 *b){\n"
        "    u8 *source=(u8 *)a,*destination=(u8 *)b;")
    harness = "struct struct127;\ntypedef struct { unsigned char bytes[0x32C]; } SlotTransferActor;\n" + harness
    controls = [
        ("D_800D18A0 |= 1U << sourceSlot;", "D_800D18A0 |= destinationBit;"),
        ("= savedHalfword;", "= savedHalfword ^ 1;"),
        ("(destination + 0x318), destination);",
         "(destination + 0x318), ((SlotTransferActor *)D_800CC2D0)[sourceSlot].bytes);"),
    ]
    runs = [("-O0", False, body, 0), ("-O2", False, body, 0), ("-O2", True, body, 0)]
    for old, new in controls:
        assert body.count(old) == 1
        runs.append(("-O2", True, body.replace(old, new), 21))
    unit, exe = tmp / "slot.c", tmp / "slot"
    for opt, sanitize, candidate, expected in runs:
        unit.write_text(harness.replace("SOURCE_BODY", candidate))
        subprocess.run([*model.recovery.native_command(opt, sanitize), "-mstackrealign",
                        "-fno-strict-aliasing", unit, "-o", exe], cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=30).returncode == expected
    print(len(cases), "fixtures per native profile and three effective controls")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "transfer.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
