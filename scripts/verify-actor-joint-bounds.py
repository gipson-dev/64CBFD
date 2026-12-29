"""Check the joint bounds fallback, direct caller and fitted US slot."""
import csv
from pathlib import Path
import shlex
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_1503A08C"
OBJECT = "build/src/game/generated_64120.c.o"


def verify():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def linked(addr, size):
        off = elf_slot_offset(elf, addr, size)
        pos = addr - 0x15000000 + 0x2D4B0
        slot = rom[pos:pos+size]
        assert len(slot) == size and elf[off:off+size] == slot
        return slot

    assert linked(0x1502BE14, 8) == bytes.fromhex("0d40e823 02002025")
    slot = linked(0x1503A08C, 1408)
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    line, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    args = shlex.split(line)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "bounds.o"
        subprocess.run([*args[:-2], obj, args[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(raw) == len(fitted) == 1408
    assert refs == bindings and len(refs) == 8
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    # Z endpoints use a0 and the two top-height stores use v1.
    for word in (335, 336, 338, 344, 345, 346):
        i = word * 4
        assert raw[i:i+4] == slot[i:i+4]
    changed = {i for i in range(0, 1408, 4) if raw[i:i+4] != fitted[i:i+4]}
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert len(rows) == len(changed) == 64
    assert changed == {int(r["offset"], 0) for r in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert int.from_bytes(raw[i:i+4], "big") == int(row["expected"], 0)
        assert int.from_bytes(fitted[i:i+4], "big") == int(row["replacement"], 0)
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
    print("Joint bounds passed caller, six direct words, 64 guards and 352 linked words.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    verify()
