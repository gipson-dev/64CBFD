"""Verify the surface animation callback's direct compiler output and linked slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, bind_literal_base, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

OWNER = "build/src/game_2062D0.c.o"
ENTRY = 0x151DA368
NAME = f"func_{ENTRY:08X}"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / (Path(OWNER).name + ".compact")
    subprocess.run([*args[:-2], obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fitted) == 208 * 4
    assert len(refs) == 27 and bind_literal_base(refs, "D_800AB488") == bindings
    assert refs[0xD0] == [("R_MIPS_26", "func_150ADA68")]
    assert code[0xCC:0xD8] == struct.pack(">III", 0xE6260030, 0x0C000000, 0)

    assert code == fitted
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for address, offset, size in [(ENTRY, ENTRY - 0x15000000 + 0x2D4B0, len(code)),
                                  (0x80089CB8 + 14 * 4, 0x22E7B0, 4)]:
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos + size] == rom[offset:offset + size]
    assert struct.unpack_from(">I", rom, 0x22E7B0)[0] == ENTRY
    print(f"{NAME} verified 208 words, 27 bindings, zero guards and callback slot 14")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
