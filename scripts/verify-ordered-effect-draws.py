"""Check compiler slots and guest RNG order against independent effect models."""

from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler
from tools.tests import game_random_basis_position_oracle as basis
from tools.tests import game_actor_effect_selector_15070f60_match_guest as actor
from tools.tests import game_map_burst_emitter_1510558c_oracle as burst

TARGETS = {
    "build/src/game/generated_17CAF0.c.o": [("func_1514F808", 240, 3)],
    "build/src/game_981E0.c.o": [("func_15070F60", 720, 22)],
    "build/src/game_131F30.c.o": [("func_1510558C", 700, 36)],
}

if not __debug__:
    raise SystemExit("Enable Python assertions")
check_compiler(TARGETS)
read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
retail = (GAME / "conker.us.bin").read_bytes()
images = retail[0x2D4B0:0x2275E0], sections[".game"][1]
assert images[0] == images[1]


def streams(pc, count):
    return [
        struct.unpack_from(f">{count}I", image, pc - 0x15000000) for image in images
    ]


symbols = dict(integer=0x150ADA20, floating=0x150ADA68, direction=0x15143874)
programs = streams(basis.ENTRY, 60)
for count, case in enumerate(basis.cases(), 1):
    initial = basis.fixture(case)
    expected, calls, dest = basis.reference(initial, case, symbols)
    pair = [
        basis.Oracle(code, initial, case, symbols, basis.ENTRY).run()
        for code in programs
    ]
    for model in pair:
        assert basis.public(model.memory, case) == basis.public(expected, case)
        assert model.calls == calls and model.r[29] == basis.STACK + case.phase
        assert all(model.memory[dest + i] == expected[dest + i] for i in range(12))
    assert basis.state(pair[0]) == basis.state(pair[1])
print("Basis", count, flush=True)

programs = streams(actor.ENTRY, 180)
seen = set()
for count, case in enumerate(actor.corpus(), 1):
    pair = [actor.Machine(code, case) for code in programs]
    expected, calls, observations = actor.reference(
        case, actor.fixture(case), pair[0].before
    )
    for model in pair:
        model.run()
        assert model.memory == expected and model.calls == calls
        assert model.observations == observations and model.f[20:] == model.saved_f
    assert actor.full(pair[0]) == actor.full(pair[1])
    seen.update(pair[0].visits)
assert set(range(actor.ENTRY, actor.ENTRY + 720, 4)) <= seen
print("Actor", count, flush=True)
print("Burst", burst.guest_checks(*streams(burst.ENTRY, 175)))
