"""Verify vertex job scheduling from fresh IDO output and US fixtures."""
import csv
import itertools
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15177A94"
SOURCE = "src/game/generated_1A48C0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1264 and len(refs) == len(bindings) == 24
    assert hashlib.sha256(code).hexdigest() == "610d7e51e9efb679bc206400e0ac5c1b2c09f086c0688656fdf0858ddc2b427c"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 4 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15177A94
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x1A4F44:0x1A5434]
    assert elf[pos:pos+1264] == retail
    truth = struct.unpack(">316I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert elf[pos + 1264:pos + 1276] == rom[0x1A5434:0x1A5440] == bytes(12)
    caller = elf_slot_offset(elf, 0x15019374, 8)
    assert elf[caller:caller+8] == rom[0x46824:0x4682C] == struct.pack(">II", 0x0D45DEA5, 0)

    # Compare the unpatched compiler output with the retail helper trace and both buffers.
    from tools.tests.test_game_vertex_jobs_match import engine
    candidate = engine(struct.pack(">316I", *bound_blob(code, refs, symbols)))
    reference = engine(retail)
    cases = itertools.product(range(3), range(8), range(2), range(2), range(4), (0, 1, 3))
    for case in cases:
        assert candidate(case) == reference(case), case
    print("316 words, 4 guards, 1152 paired vertex job cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "vertex.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
