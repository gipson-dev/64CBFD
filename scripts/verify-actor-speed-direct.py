"""Compare the unpatched actor speed update with the US image and movement oracle."""
from pathlib import Path
import csv
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_motion_approach_1505a3a8_oracle as guest


def check():
    root = ROOT / "conker"
    unit = "src/game_83300.c"
    obj = "build/" + unit + ".o"
    with (root / "retail_word_patches.us.csv").open() as ledger:
        assert not any(row["function"] == "func_1505A3A8" for row in csv.DictReader(ledger))

    plan = subprocess.check_output(["make", "-Bn", obj], cwd=root, text=True)
    lines = plan.replace("\\\n", " ").splitlines()
    command, = [shlex.split(line) for line in lines if "-o " + obj + ".compact " in line]
    assert command[-3:] == ["-o", obj + ".compact", "build/" + unit]
    with tempfile.TemporaryDirectory(dir=root / "build") as folder:
        raw = Path(folder).relative_to(root) / "motion.o"
        subprocess.run(command[:-3] + ["-I", "src", "-o", raw, unit], cwd=root, check=True)
        words = guest.words(root / raw)
        offset = guest.ENTRY - 0x15000000 + 0x2D4B0
        for path in ("conker.us.bin", "build/conker.us.bin"):
            image = (root / path).read_bytes()
            assert words == list(struct.unpack_from(">137I", image, offset)), path

        cases = guest.cases()
        for case in cases:
            machine = guest.Oracle(words, guest.fixture(case), case)
            machine.run()
            guest.check(machine, case)

        for low in (0, 0x7FFC, 0x8000, 0xFFFC):
            symbols = {name: 0x80300000 + low + i * 0x10000 for i, name in enumerate(guest.SYMS)}
            moved = guest.words(root / raw, symbols)
            water = guest.Case(water=1, slow=1, flags=1, extra=1, magnitude=100, target=0x41A00000)
            for case in (guest.Case(), water, guest.Case(alias=1)):
                machine = guest.Oracle(moved, guest.fixture(case, symbols), case,
                                       entry=guest.ENTRY + 0x4000, s=symbols)
                machine.run()
                guest.check(machine, case, symbols)
        print(f"Actor target speed: {len(words)} direct words, {len(cases)} guest cases, 12 rebases")


if __name__ == "__main__":
    check()
