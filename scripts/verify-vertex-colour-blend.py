"""Check the vertex colour blend, both wrappers and the remaining guards."""
import csv
import shlex
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


OWNER = "build/src/game/generated_1A0E60.c.o"
# The caller slots immediately follow the 172-word blend.
ROUTINES = (
    (0x151739B0, 172, 60),
    (0x15173C60, 12, 0),
    (0x15173C90, 28, 0),
)


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {OWNER}.compact " in line]
    fresh = folder / "blend.o"
    subprocess.run([*cmd[:-2], fresh, cmd[-1]], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["filename"] == "generated_1A0E60"]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for entry, words, count in ROUTINES:
        offset = entry - 0x15000000 + 0x2D4B0
        name = f"func_{entry:08X}"
        raw, refs = payload(fresh, name)
        fitted, bindings = payload(GAME / OWNER, name)
        size = words * 4
        # The last wrapper has a separate alignment word in the image.
        assert len(raw) == len(fitted) == size - (4 if entry == 0x15173C90 else 0)
        if entry == 0x151739B0:
            assert raw[:4] == bytes.fromhex('27bdffc0')
        guards = [r for r in rows if r["function"] == name]
        changed = {i for i in range(0, size, 4)
                   if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
        assert len(changed) == len(guards) == count
        assert changed == {int(r["offset"], 0) for r in guards}
        if entry == 0x151739B0:
            for index in (74, 79, 96, 97, 98, 102, 107, 130, 136, 144):
                assert index * 4 not in changed
        for row in guards:
            i = int(row["offset"], 0)
            for field, code, relocs in (("expected", raw, refs),
                                        ("replacement", fitted, bindings)):
                assert int(row[field], 0) == int.from_bytes(code[i:i+4], "big")
                symbols = ";".join(":".join(pair) for pair in relocs.get(i, ()))
                assert (symbols or "-") == row[field + "_relocations"]
        start = elf_slot_offset(elf, entry, size)
        assert elf[start:start+size] == rom[offset:offset+size]
        if entry == 0x15173C90:
            assert elf[start+size-4:start+size] == bytes(4)
        print(f"{name} verified {words} slot words and {count} guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
