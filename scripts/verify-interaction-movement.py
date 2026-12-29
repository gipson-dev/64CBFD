"""Check the interaction running clip, direct caller and fitted US slot."""
import csv
from pathlib import Path
import shlex
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15064B94"
OBJECT = "build/src/game/generated_90840.c.o"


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

    assert linked(0x1504C2E0, 8) == bytes.fromhex("0d4192e5 e7ac002c")
    slot = linked(0x15064B94, 3784)
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    line, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    args = shlex.split(line)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "movement.o"
        source = Path(tmp) / "movement.c"
        pre, = [line for line in plan.splitlines() if line.endswith(" > " + args[-1])]
        source.write_bytes(subprocess.check_output(shlex.split(pre.split(" > ")[0]), cwd=GAME))
        subprocess.run([*args[:-2], obj, source], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(raw) == len(fitted) == 3784
    assert len(refs) == len(bindings) == 114
    assert sorted(refs.values()) == sorted(bindings.values())
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    # The branch reads t5. Both outcomes execute the clip assignment.
    assert raw[870*4:874*4] == slot[870*4:874*4]
    assert raw[873*4:874*4] == bytes.fromhex("2403004e")
    changed = {i for i in range(0, 3784, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert len(rows) == len(changed) == 49
    assert changed == {int(r["offset"], 0) for r in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert int.from_bytes(raw[i:i+4], "big") == int(row["expected"], 0)
        assert int.from_bytes(fitted[i:i+4], "big") == int(row["replacement"], 0)
        for relocs, key in ((refs, "expected_relocations"), (bindings, "replacement_relocations")):
            assert row[key] == (";".join(":".join(pair) for pair in relocs.get(i, [])) or "-")
    print("Interaction movement passed caller, running branch, 49 guards and 946 linked words.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    verify()
