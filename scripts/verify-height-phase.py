"""Verify the height callback with the live installer, dispatcher and native fixture."""
from itertools import product
from pathlib import Path
import runpy
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_phase_height_update_1511f788_callers as caller
from tools.tests import game_phase_height_update_1511f788_guest as guest
from tools.tests import game_phase_height_update_1511f788_native as native

SOURCE = "src/game/generated_142560.c"
OBJ = "build/" + SOURCE + ".o"


def verify():
    check_compiler({OBJ: [("func_1511F788", 420, 6)]})
    rom = (GAME / "conker.us.bin").read_bytes()
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    assert sections[".game"][1] == rom[0x2D4B0:0x2275E0]
    assert sections[".game_data"][1] == rom[0x2275E0:0x255880]
    code = guest.bound_blob(*guest.payload(GAME / OBJ, "func_1511F788"), guest.symbols())
    assert list(code) == list(struct.unpack_from(">105I", rom, 0x14CC38))
    seen = set()
    cases = guest.cases()
    for case in cases:
        seen.update(guest.check(code, case).visits)
    missing = set(range(guest.ENTRY, guest.ENTRY + 420, 4)) - seen
    assert missing == {guest.ENTRY + n for n in (0x5C, 0x6C, 0x70, 0x74)}

    table = rom[0x22D750:0x22DB80]
    assert struct.unpack_from(">3I", table, 65*12) == (guest.ENTRY, caller.ACTIVATE, 0)
    caller.installer(table)
    for mode in (0, 1, 2, 0xFFFFFFFF):
        caller.activation(list(struct.unpack_from(">8I", rom, 0x14CC18)), guest.Case(mode=mode))
    parent = list(struct.unpack_from(">127I", rom, 0x141304))
    seen.clear()
    children = 0
    rows = product(range(3), range(4), range(2), range(3), range(2))
    for i, (linear, group, gate, mode, active) in enumerate(rows):
        case = guest.Case(gate=gate, mode=mode, mutation=i%4, rm=i&3, phase=8*(i&1), seed=i)
        machine = caller.Connected(parent, code, case, linear, group, (i//3)%4, active).run().verify()
        seen.update(machine.visits)
        children += machine.children
    assert set(range(caller.PARENT, caller.PARENT + 508, 4)) <= seen
    for poison in (0, 0xFFFFFFFF, 0x80000000, 0x13579BDF):
        caller.Connected(parent, code, guest.Case(), 2, 3, 0, False, poison=poison).run().verify()
    print(len(cases), "guest cases,", i+1, "dispatcher cases,", children, "callbacks")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        result = native.main((GAME / SOURCE).read_text(), Path(tmp))
        assert result["source_installed"] and len(result["effective_controls"]) == 12


if __name__ == "__main__":
    verify()
