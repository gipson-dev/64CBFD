"""Check the palette initializer's ordered accesses, caller and US slot."""
import csv
from pathlib import Path
import shlex
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15000940"
OBJECT = "build/src/game_2DDF0.c.o"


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

    assert linked(0x1500076C, 8) == bytes.fromhex("0d400250 e4263670")
    slot = linked(0x15000940, 380)
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    line, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    args = shlex.split(line)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "palette.o"
        subprocess.run([*args[:-2], obj, args[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(raw) == len(fitted) == 380
    assert len(refs) == len(bindings) == 26
    assert sorted(refs.values()) == sorted(bindings.values())
    from tools.tests.game_palette_state_15000940_symbolic import execute
    before, after = execute(raw, refs), execute(fitted, bindings)
    assert before["trace"] == after["trace"] and len(before["trace"]) == 130
    assert before["branches"] == after["branches"] and len(before["branches"]) == 16
    assert set(before["visits"]) == set(after["visits"]) == set(range(95))
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    changed = {i for i in range(0, 380, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    # The selector cursor restores words 12, 13 and most of the first
    # two address calculations. Word 84 now needs a register guard.
    direct = {*range(14), 15, 16, *range(22, 26), 27, *range(29, 35),
              67, 68, 69, 80, 81, *range(85, 95)}
    assert changed == {4 * i for i in range(95) if i not in direct}
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert len(rows) == len(changed) == 53
    assert changed == {int(r["offset"], 0) for r in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert int.from_bytes(raw[i:i+4], "big") == int(row["expected"], 0)
        assert int.from_bytes(fitted[i:i+4], "big") == int(row["replacement"], 0)
        for key, mapping in (("expected", refs), ("replacement", bindings)):
            relocation = ";".join(f"{kind}:{name}" for kind, name in mapping.get(i, []))
            assert row[key + "_relocations"] == (relocation or "-")
    print("Palette initializer passed caller, symbolic trace, 53 guards and 95 linked words.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    verify()
