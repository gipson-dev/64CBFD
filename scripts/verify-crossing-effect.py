"""Check the guard-free crossing constructor and its sole direct caller."""
import hashlib
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler

ROOT = GAME.parent
UNIT = "src/game/generated_113480.c"
OBJ = "build/" + UNIT + ".o"
NAME = "func_150E5FD0"


def prepare(out):
    os.environ["CBFD_CROSSING_EFFECT_150E5FD0_OUT"] = str(out)
    os.environ["CBFD_CROSSING_EFFECT_INSTALLED"] = "1"
    os.environ["CBFD_CONSUMER_ROOT"] = str(ROOT)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert hashlib.sha256(rom).hexdigest() == "f2ce85ad021adccf773bc62f847b4818bca5227bfdd5d14433231f8c663fd382"
    parts = {"target": (0x113480, 152), "func_15145C90": (0x173140, 16),
             "func_15144A74": (0x171F24, 13), "func_150ADA20": (0xDAED0, 18),
             "func_1513D524": (0x16A9D4, 28), "memcpy": (0x22EC0, 11)}
    for label, (offset, words) in parts.items():
        (out / f"original-{label}.bin").write_bytes(rom[offset:offset + words*4])
    census = {}
    for label, word in (("JAL", 0x0D4397F4), ("tail_J", 0x094397F4), ("pointer_literal", 0x150E5FD0)):
        census[label] = [hex(m.start()) for m in re.finditer(re.escape(struct.pack(">I", word)), rom)
                         if m.start() % 4 == 0]
    assert census == dict(JAL=["0x11421c"], tail_J=[], pointer_literal=[])
    (out / "preparation-v3.json").write_text(json.dumps({"census": census}))
    shutil.copyfile(GAME / UNIT, out / "selected-v12.c")
    shutil.copyfile(GAME / OBJ, out / "selected-v12-generated.o")


def guest(out):
    from tools.tests import game_crossing_effect_150e5fd0_match_guest as oracle
    from tools.tests import game_crossing_effect_150e5fd0_match_caller as caller
    check_compiler({OBJ: [(NAME, 608, 7)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        raw = Path(tmp) / "raw.o"
        subprocess.run([*args[:-2], raw, UNIT], cwd=GAME, check=True)
        shutil.copyfile(raw, oracle.RAW)
    retail, compiled, padded = oracle.streams()
    assert retail == compiled == padded and retail[0] == 0x27BDFF10
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for va, size, offset in [(0x150E5FD0, 608, 0x113480), (0x150E6B84, 688, 0x114034)]:
        pos = oracle.elf_slot_offset(elf, va, size)
        with (GAME / "conker.us.bin").open("rb") as rom:
            rom.seek(offset)
            assert elf[pos:pos+size] == rom.read(size)
    oracle.main()
    caller.main()
    print("152 direct words, 7 relocations, 1375 guest cases and 256 caller cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir=GAME / "build") as folder:
        prepare(Path(folder))
        guest(Path(folder))
