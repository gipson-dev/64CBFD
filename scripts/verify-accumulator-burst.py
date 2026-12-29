"""Replay the accumulator burst against the current US compiler and fitted objects."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.check_accumulator_burst_1515b21c_pool import verify
from tools.tests import game_accumulator_burst_1515b21c_guest as guest

GAME = ROOT / "conker"
SOURCE = "src/game/generated_188440.c"
OBJECT = "build/" + SOURCE + ".o"


def main():
    plan = subprocess.check_output(
        ["make", "-Bn", OBJECT], cwd=GAME, text=True
    ).splitlines()
    command, = [shlex.split(line) for line in plan
                if "/cc -c " in line and line.endswith(" " + SOURCE)]
    assert command[-3:] == ["-o", OBJECT + ".compact", SOURCE]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in guest.r.symbol_rows(elf) if name}
    symbols[".rodata"] = 0x800A6438
    start = 0x2D4B0 + guest.ENTRY - 0x15000000
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(start)
        retail = struct.unpack(">246I", stream.read(984))

    def bound(path):
        code, refs = guest.r.payload(path, guest.r.FN)
        return tuple(guest.r.bound_blob(code, refs, symbols))

    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "burst.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        verify(target)
        raw = bound(target)
    fitted = bound(GAME / OBJECT)
    assert fitted == retail and len(raw) == len(retail)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(r["offset"], 0) for r in csv.DictReader(stream)
                  if r["function"] == guest.r.FN}
    direct = [*range(41, 53), 54, *range(62, 71), *range(78, 85)]
    assert len(guards) == 101
    assert all(i * 4 not in guards and raw[i] == retail[i] for i in direct)
    programs = [("retail", retail), ("raw", raw), ("fitted", fitted)]
    cases = list(guest.corpus())
    for case in cases:
        guest.compare(case, programs)
    print(f"{len(cases)} cases across three streams, {len(guards)} guard rows, "
          f"{len(direct)} protected direct words, all 246 fitted words exact")


if __name__ == "__main__":
    main()
