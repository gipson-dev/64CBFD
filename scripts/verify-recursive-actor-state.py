"""Exercise the unguarded recursive actor dispatcher and all three caller windows."""

import runpy
import struct
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler

from tools.tests import game_actor_state_dispatch_1506045c_callers as callers
from tools.tests import game_actor_state_dispatch_1506045c_native as native
from tools.tests import game_actor_state_dispatch_1506045c_oracle as guest

SOURCE = GAME / "src/game_83300.c"
OBJECT = "build/src/game_83300.c.o"


def verify_guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    rom = (GAME / "conker.us.bin").read_bytes()
    assert code == rom[0x2D4B0:0x2275E0]
    offset = guest.ENTRY - 0x15000000
    words = guest.words(guest.out / "selected.o")
    assert tuple(words) == struct.unpack_from(">199I", code, offset)
    # The historical test expected a different register at word 131.
    # All words now agree, so run the common stream against the independent model.
    coverage = set()
    cases = guest.cases()
    for c in cases:
        machine = guest.Oracle(words, guest.fixture(c), c)
        machine.run()
        guest.check(machine, c)
        coverage.update(machine.visits)
    assert set(range(guest.ENTRY, guest.ENTRY + 796, 4)) <= coverage
    assert len(cases) == 3384
    print(len(cases), "recursive dispatcher cases, all 199 words covered", flush=True)
    trace = callers.main()
    assert (
        trace["full_state_and_access_trace_pairs"] == 600
        and sum(trace["window_coverage"].values()) == 22
    )


def main():
    check_compiler({OBJECT: [("func_1506045C", 796, 14)]})
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        guest.out = Path(tmp)
        (guest.out / "selected.o").write_bytes((GAME / OBJECT).read_bytes())
        (guest.out / "selected-source.c").write_bytes(SOURCE.read_bytes())
        verify_guest()
        report = native.main()
        assert set(report["profiles"]) == {"-O0", "-O2", "-O3"}
        assert all(
            p["cases"] == len([c for c in guest.cases() if c.identity <= 26])
            for p in report["profiles"].values()
        )


if __name__ == "__main__":
    main()
