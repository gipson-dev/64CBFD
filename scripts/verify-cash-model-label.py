"""Verify the cash constructor's frame, scheduling, branch targets and retail slot."""
import argparse
import csv
import os
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_151D6BFC"
ENTRY = 0x151D6BFC
CALL = 0x150997E8
BASE = 0x14FD2B50
SOURCE = "src/game/generated_203E20.c"
OBJ = "build/" + SOURCE + ".o"


def stream(path, count):
    code, refs = payload(path, NAME)
    assert len(code) == count * 4 and len(refs) == 9
    return [(w, tuple(refs.get(i*4, ()))) for i, w in enumerate(struct.unpack(f">{count}I", code))]


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    obj = tmp / "cash.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    raw = stream(obj, 152)
    fitted = stream(GAME / OBJ, 153)
    assert raw[0] == (0x27BDFF58, ()) and raw[120] == (0x03030019, ())
    expected = raw.copy()
    # Actor load and text address, then the actor store and fade constant.
    for i in (87, 90):
        expected[i], expected[i+1] = raw[i+1], raw[i]
    # Retail has one NOP after the quotient store. Correct only branches crossing it.
    assert raw[127] == (0xAFA80044, ())
    expected.insert(128, (0, ()))
    for i, target in ((104, 130), (112, 131), (116, 131), (118, 131)):
        word, refs = raw[i]
        assert not refs and word >> 26 == 4 and i+1+(word & 65535) == target
        expected[i] = (word+1, ())
    assert expected == fitted
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [row for row in csv.DictReader(f) if row["function"] == NAME]
    assert [int(r["offset"], 0)//4 for r in rows] == [87, 88, 90, 91, 104, 112, 116, 118, 127]
    for row in rows:
        offset = int(row["offset"], 0)
        assert not offset % 4 and row["omit"] == "false"
        i = offset//4
        for field, words in (("expected", raw), ("replacement", fitted)):
            word, refs = words[i]
            assert int(row[field], 0) == word
            assert row[field+"_relocations"] == ("+".join(k+":"+v for k, v in refs) or "-")
        assert (row["insert_after"], row["insert_after_relocations"]) == (
            ("0x0", "-") if i == 127 else ("", ""))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: fields[1] for _, n, fields, _ in symbol_rows(elf)}
    pos = elf_slot_offset(elf, ENTRY, 612)
    retail = rom[ENTRY-BASE:ENTRY-BASE+612]
    bound = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    assert retail == elf[pos:pos+612] == struct.pack(">153I", *bound)
    call = struct.pack(">II", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF), 0x24060001)
    pos = elf_slot_offset(elf, CALL, 8)
    assert elf[pos:pos+8] == rom[CALL-BASE:CALL-BASE+8] == call
    assert [p for p in range(0x2D4B0, 0x2275E0, 4) if rom[p:p+4] == call[:4]] == [CALL-BASE]
    print("Cash model and label verified across 153 words, 9 relocations and 9 guards")
    return struct.unpack(">153I", retail), tuple(bound_blob(*payload(obj, NAME), symbols))


def replay(tmp, retail, compiled):
    """Use the optional frozen provider fixtures from Working Note 2955."""
    bank = GAME / "build/game-next-function-151d6bfc-n313-private"
    os.environ["CBFD_CASH_LABEL_CONSTRUCTOR_151D6BFC_OUT"] = str(bank.resolve())
    from tools.tests import game_cash_label_constructor_151d6bfc_match_guest as guest
    from tools.tests import game_cash_label_constructor_151d6bfc_match_native as native

    seen = set()
    cases = list(guest.corpus())
    for case in cases:
        # Both frames now use retail addresses. No pointer adjustment is needed.
        a, b = [guest.Machine(words, case, raw=False).run().verify()
                for words in (retail, compiled)]
        assert guest.semantic(a) == guest.semantic(b), case
        seen.update(pc for pc in a.visits if ENTRY <= pc < ENTRY+612)
    assert len(seen) == 153 and len(cases) == 132
    print("132 guest cases covered all 153 retail instructions")
    native.O = tmp
    (tmp / "candidate-v18.c").write_bytes((GAME / SOURCE).read_bytes())
    native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    parser = argparse.ArgumentParser()
    parser.add_argument("--providers", action="store_true", help="also run Note 2955 provider tests")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        pair = verify(tmp)
        if args.providers:
            replay(tmp, *pair)
