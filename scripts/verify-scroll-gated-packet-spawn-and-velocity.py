#!/usr/bin/env python3
"""Check preset scroll, player gating, spawn snapshots and owner velocity."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_F21D0.c.o": [("func_150C4E9C", 912, 16)],
    "build/src/game_16EE20.c.o": [("func_15143E94", 392, 13)],
    "build/src/game/generated_1D4E00.c.o": [("func_151A8B20", 460, 10)],
    "build/src/game/generated_1028F0.c.o": [("func_150D6CC4", 412, 8)],
}


def exercise(text, data, init):
    sys.path.insert(0, str(HERE.parent))
    from tools.tests import test_game_preset_scroll as scroll
    from tools.tests import test_game_actor_gated_packet_match as gated
    from tools.tests import game_spawn_allocator_151a8b20_behavior as spawn
    from tools.tests import game_owner_velocity_150d6cc4_oracle as velocity

    count = 0
    words = list(struct.unpack_from(">228I", text, 0xC4E9C))
    for n, row in enumerate(scroll.fixtures()):
        result, visits = scroll.simulate(words, row, 8*(n%2))
        other = 4*(1-row[1])
        assert result[3][other:other+4] == list(range(900, 904))
        count += 1
    words = list(struct.unpack_from(">98I", text, 0x143E94))
    for limit, health, ready, phase in itertools.product(range(256), (-1, 0, 3), (-1, 0, 3), (0, 8)):
        memory, case = gated.fixture(limit, health, ready, phase=phase)
        result, calls = gated.expected(memory, case)
        m = gated.PacketOracle(words, memory, case).run()
        assert (m.r[2], m.calls) == (result, calls)
        assert m.r[16:24] == m.before[16:24] and m.r[29] == m.before[29]
        count += 1
    words = list(struct.unpack_from(">115I", text, 0x1A8B20))
    for case in spawn.cases():
        initial = spawn.fixture(case)
        m = spawn.Oracle(words, initial, case)
        m.run()
        spawn.verify(m, initial, case)
        count += 1
    words = list(struct.unpack_from(">103I", text, 0xD6CC4))
    for args in itertools.product((0, 8), (0, 1), (0, 1), (0x3f000000, 0x3fa00000), (0, 1, 2),
                                  (0x3e800000, 0xbe800000), range(4), range(4)):
        case = velocity.Case(*args)
        initial = velocity.fixture(case)
        m = velocity.Machine(words, case, initial.copy()).run()
        valid = bool(case.target_word and case.identity)
        assert m.r[2] == int(valid)
        assert [pc for pc, _ in m.calls] == ([velocity.COPY, velocity.SCALE] if valid else [])
        if not valid:
            assert velocity.public(m.memory) == velocity.public(initial)
        elif case.vector < 2:
            step = 0.5 if case.mutation&1 else velocity.floating(case.dt)
            factor = 0.5 if case.mutation&1 else velocity.floating(case.factor)
            prev = [velocity.floating(velocity.read(initial, velocity.OWNER+88+4*i)) for i in range(3)]
            if case.mutation&1:
                prev[0] = 3
            current = prev[:]
            current[1] += 2*step
            accel = 0.5
            origin = [10, 20, 30]
            if case.mutation&2:
                step = accel = 1
                origin[0] = 50
            for i in range(3):
                v = current[i]*factor**case.count
                pos = origin[i]+prev[i]*step+(v-prev[i])*accel*step*step*0.5
                assert velocity.read(m.memory, velocity.OWNER+76+4*i) == velocity.bits(pos)
        count += 1
    print(count, "cases")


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
    print("544 words, 47 relocations")
