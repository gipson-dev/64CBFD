"""Check direct descriptor setup and the remaining render-list guards."""
import csv
import shlex
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


OWNER = "build/src/game_1944C0.c.o"
# Entry, ROM offset, words, frame, remaining guards, direct setup offset.
ROUTINES = (
    (0x151674F8, 0x1949A8, 348, 144, 87, 0xAC),
    (0x15169070, 0x196520, 124, 88, 10, 0x8C),
)


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {OWNER}.compact " in line]
    fresh = folder / "lists.o"
    subprocess.run([*cmd[:-2], fresh, cmd[-1]], cwd=GAME, check=True)
    walker_cmd, = [shlex.split(line) for line in plan.splitlines()
                   if f" -o {OWNER}.paired.compact " in line]
    assert "-Wo,-regr,8" in walker_cmd
    walker = folder / "walker.o"
    subprocess.run([*walker_cmd[:-2], walker, walker_cmd[-1]], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["filename"] == "game_1944C0"]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for entry, offset, words, frame, count, setup in ROUTINES:
        name = f"func_{entry:08X}"
        raw, refs = payload(walker if entry == 0x15169070 else fresh, name)
        fitted, bindings = payload(GAME / OWNER, name)
        size = words * 4
        assert len(raw) == len(fitted) == size
        assert raw[:4] == (0x27BD0000 | (-frame & 0xFFFF)).to_bytes(4, "big")
        guards = [r for r in rows if r["function"] == name]
        changed = {i for i in range(0, size, 4)
                   if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
        assert len(changed) == len(guards) == count
        assert changed == {int(r["offset"], 0) for r in guards}
        assert changed.isdisjoint(range(setup, setup + 16, 4))
        for row in guards:
            i = int(row["offset"], 0)
            for field, code, relocs in (("expected", raw, refs),
                                        ("replacement", fitted, bindings)):
                assert int(row[field], 0) == int.from_bytes(code[i:i+4], "big")
                symbols = ";".join(":".join(pair) for pair in relocs.get(i, ()))
                assert (symbols or "-") == row[field + "_relocations"]
        start = elf_slot_offset(elf, entry, size)
        assert elf[start:start+size] == rom[offset:offset+size]
        print(f"{name} verified {words} words and {count} guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
