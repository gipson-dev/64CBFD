#!/usr/bin/env python3
"""Verify phase and scale model creation against the guest model on both images."""
from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
import os
from unittest.mock import patch
os.environ["CBFD_PHASE_MODEL_INSTALLED"] = "1"
from tools.tests import game_phase_model_constructor_151b6010_match_guest as guest
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1E34C0.c.o": [("func_151B6010", 580, 4)],
}


def exercise(text, data, init):
    words = struct.unpack_from(">145I", text, guest.ENTRY - 0x15000000)
    code = {}
    for address, segment, base, count in ((guest.CREATE, text, 0x15000000, 15),
                                           (guest.COPY, init, 0x10001000, 11)):
        for i, word in enumerate(struct.unpack_from(f">{count}I", segment, address - base)):
            code[address + 4 * i] = word
    visited = set()
    with patch.object(guest, "providers", return_value=code):
        for count, case in enumerate(guest.cases(), 1):
            machine = guest.Machine(words, case).run().verify()
            visited.update(machine.visits)
    assert code.keys() <= visited
    print(count, "guest cases,", sum(guest.ENTRY + 4*i in visited for i in range(145)), "words visited")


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
    print("145 words, 4 relocations")
