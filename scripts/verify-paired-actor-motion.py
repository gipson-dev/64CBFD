#!/usr/bin/env python3
"""Verify paired actor initialization against the guest model on both images."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
from tools.tests import game_paired_actor_initializer_151951e0_guest as guest
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1C1150.c.o": [("func_151951E0", 840, 13)],
}


def exercise(text, data, init):
    words = list(struct.unpack_from(">210I", text, guest.ENTRY - 0x15000000))
    values = (0, 1, 4, 5, 9, 10, 10921, 10922, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
    cases = [guest.Case(values=(v,) * 5, kind=k, angle=a, mode=mode, alias=alias, phase=phase)
             for v, k, a, mode, alias, phase in itertools.product(
                 values, (0, 255), (0, 65535), (0, 15), (0, 1), (0, 8))]
    cases.extend(guest.Case(kind=k, values=(k * 0x01010101,) * 5, angle=k * 257) for k in range(256))
    cases.extend(guest.Case(fcsr=v) for v in (4, 0x40, 0x1004, 0x10040))
    for case in cases:
        guest.check(words, case)
    print(len(cases), "actor cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("210 words, 13 relocations")
