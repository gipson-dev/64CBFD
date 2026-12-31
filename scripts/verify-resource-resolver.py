"""Check the resource resolver against fresh IDO output and US caller data."""
import csv
import hashlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.tests import game_resource_resolver_1510d0ec_oracle as guest
from tools.tests import game_resource_resolver_1510d0ec_native as native

NAME = "func_1510D0EC"
SOURCE = "src/game/generated_139FC0.c"
OWNER = "build/" + SOURCE + ".o"


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {OWNER}.compact " in line and "/cc -c " in line]
    assert cmd[-1] == SOURCE
    obj = folder / "raw.o"
    subprocess.run([*cmd[:-2], obj, SOURCE], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 648 and len(refs) == len(bindings) == 31
    assert hashlib.sha256(raw).hexdigest() == "7597e20b0c79124fb27f6dd655ebdff09d3c3d89234b265dba59d78640e35c22"
    changes = [i for i in range(0, 648, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert len(rows) == 49 and [int(row["offset"], 0) for row in rows] == changes
    for row, i in zip(rows, changes):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, code, rel in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, i)[0]
            assert row[key + "_relocations"] == ("|".join(":".join(p) for p in rel.get(i, [])) or "-")

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    start = guest.elf_slot_offset(elf, guest.ENTRY, 648)
    retail = rom[0x13A59C:0x13A824]
    assert retail == elf[start:start+648] == struct.pack(">162I", *guest.words(GAME / OWNER))
    words = guest.words(obj)
    visited = set()
    cases = list(guest.cases())
    for case in cases:
        initial = guest.fixture(case)
        machine = guest.Oracle(words, initial, case).run()
        guest.check(machine, initial, case)
        visited.update(machine.visits)
    assert len(cases) == 608 and len(visited) == 162
    native.out = folder
    native.selected = native.body((GAME / SOURCE).read_text(), NAME)
    native.main()
    print("113 direct words, 49 guards, 608 raw guest cases, all 162 words exercised")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
