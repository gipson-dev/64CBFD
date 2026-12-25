#!/usr/bin/env python3
"""Verify camera preset selection against the guest model on both images."""
from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
from tools.tests import game_camera_preset_15123568_oracle as guest
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game_14FF90.c.o": [("func_15123568", 360, 7)],
}


def exercise(text, data, init):
    words = struct.unpack_from(">90I", text, guest.ENTRY - 0x15000000)
    visited = set()
    for count, case in enumerate(guest.cases(), 1):
        initial = guest.fixture(case)
        machine = guest.Oracle(words, initial, case).run()
        guest.check(machine, initial, case)
        visited.update(machine.visits)
    missing = [i for i in range(90) if guest.ENTRY + i * 4 not in visited]
    assert missing == [27, 37], missing

    for entry in (0x15122F40, 0x1512819C):
        window = struct.unpack_from(">2I", text, entry - 0x15000000)
        assert window[0] == 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF)
        for case in (guest.Case(), guest.Case(kind=4), guest.Case(cooldown=20), guest.Case(preset=1)):
            initial = guest.fixture(case)
            connected = dict(zip(range(guest.ENTRY, guest.ENTRY + 360, 4), words))
            connected[entry + 8] = 0
            machine = guest.Oracle(window, initial, case, entry=entry, connected=connected)
            machine.r[16] = machine.before[16] = case.address
            machine.code = guest.WindowCode(machine.code, machine)
            machine.code.ends = {entry + 8}
            try:
                machine.run()
                raise AssertionError("Caller did not return to its continuation")
            except guest.WindowBoundary:
                pass
            expected, calls = guest.reference(initial, case)
            assert guest.public(machine.memory) == guest.public(expected)
            assert machine.calls == [(guest.ENTRY, (case.address,))] + calls
    print(count, "preset cases and eight caller checks")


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
    print("90 words, 7 relocations")
