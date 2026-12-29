"""Check the interaction movement selector, direct caller and fitted US slot."""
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
    line, = [line for line in plan.splitlines() if f" -o {OBJECT}.interaction_movement.compact " in line]
    args = shlex.split(line)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "movement.o"
        subprocess.run([*args[:-2], obj, args[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(raw) == len(fitted) == 3784
    assert len(refs) == len(bindings) == 114
    assert raw == fitted
    assert {i: [(kind, "D_80099868" if symbol == ".rodata" else symbol)
                for kind, symbol in rows] for i, rows in refs.items()} == bindings
    symbols[".rodata"] = 0x80099868
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(raw, refs, symbols)) == slot
    assert rom[0x23E328:0x23E340] == bytes.fromhex(
        "3e99999a 3e99999a 3e99999a 3e4ccccd 3e99999a 3f266666")
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    # The branch reads t5. Both outcomes execute the clip assignment.
    assert raw[870*4:874*4] == slot[870*4:874*4]
    assert raw[873*4:874*4] == bytes.fromhex("2403004e")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        assert not any(r["function"] == NAME for r in csv.DictReader(ledger))
    print("Interaction movement passed caller, six constants and all 946 direct words.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    verify()
