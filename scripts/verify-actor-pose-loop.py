"""Verify the actor pose matrix row loop, its two callers and remaining guards."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload

sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

ENTRY = 0x1502DF38
NAME = "func_1502DF38"
OBJ = "build/src/game/generated_58F80.c.o"


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OBJ}.compact " in line]
    raw = folder / "pose.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(code) == len(fitted) == 1340 and len(refs) == len(bindings) == 27
    assert code[:4] == bytes.fromhex("27bdff38")
    assert code[0x380:0x3A0] == fitted[0x380:0x3A0]
    changes = [i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [row for row in csv.DictReader(ledger) if row["function"] == NAME]
    assert len(rows) == 34 and changes == [int(row["offset"], 0) for row in rows]
    for i, row in zip(changes, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, data, table in (("expected", code, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, i)[0]
            assert row[key + "_relocations"] == (",".join(":".join(r) for r in table.get(i, [])) or "-")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for pc, size in ((ENTRY, 1340), (0x1502BDA8, 12), (0x1502BE08, 12)):
        off = elf_slot_offset(elf, pc, size)
        start = pc - 0x15000000 + 0x2D4B0
        assert elf[off:off+size] == rom[start:start+size]
        if pc != ENTRY:
            assert struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)) in elf[off:off+size]
    print("335 words, 27 relocation sites, 34 remaining guards and both callers checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
