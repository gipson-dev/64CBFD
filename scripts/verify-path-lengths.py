"""Verify cumulative path length scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.experiments.game_actor_classifier_candidates import sections

NAME = "func_15020388"
SOURCE = "src/game/generated_49D30.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1264 and len(refs) == len(bindings) == 13
    assert hashlib.sha256(code).hexdigest() == "8943fb4223c3fe0659608efea7bdf7d431cf66630f73dadd1f1449a6db10889d"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 134 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15020388
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x4D838:0x4DD28]
    assert elf[pos:pos+1264] == retail
    truth = struct.unpack(">316I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    # IDO uses the first three float literals for the parameter step.
    pool = sections(raw)[".rodata"][1]
    assert pool[:12] == struct.pack(">3f", 0.01, 0.01, 0.01)
    address = 0x800969E0
    literal = elf_slot_offset(elf, address, 12)
    assert elf[literal:literal+12] == pool[:12]
    symbols[".rodata"] = address
    original = bound_blob(code, refs, symbols)
    assert sum(a != b for a, b in zip(original, truth)) == 131
    assert sum(row["expected"] == row["replacement"] for row in rows) == 3
    print("316 fitted words, 131 modifying guards and 3 relocation-only checks verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "lengths.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
