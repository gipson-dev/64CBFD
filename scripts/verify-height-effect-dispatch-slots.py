#!/usr/bin/env python3
"""Verify height effects and the masked dispatch window at 0x15158F40."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler
sys.path.insert(0, str(HERE.parent))
from tools.tests import game_height_effect_probe_oracle as three
from tools.tests import game_height_effect_four_probe_oracle as four
from tools.tests import game_height_effect_next_probe_oracle as next_four


TARGETS = {
    "build/src/game/generated_1D6E80.c.o": [("func_151A99D0", 212, 4), ("func_151A9FC8", 212, 4), ("func_151AA09C", 212, 4)],
}


def exercise(text, data, init):
    from tools.tests.test_game_character_effect_pair import WindowCode, WindowBoundary
    window = struct.unpack_from(">10I", text, 0x158F40)
    mask, table = 0xB0000, 0x8008AFD0
    count = 0
    for index, oracle in ((0, three), (6, four), (7, next_four)):
        entry = oracle.ENTRY
        assert struct.unpack_from(">I", data, table+4*index-0x80082B20)[0] == entry
        words = list(struct.unpack_from(">53I", text, entry-0x15000000))
        threshold = oracle.value(oracle.THRESHOLD)
        tops = (oracle.bits(threshold-1), oracle.THRESHOLD, oracle.bits(threshold+1),
                0x7FC12345, 0x7F800000, 0xFF800000)
        for top, y, outcome, mode, identity, phase in itertools.product(
                tops, (oracle.bits(-150.), oracle.bits(200.), 0x7FC12345),
                (0, 1, 0xFFFFFFFF), (0, 1, 2, 7), (0, 255), (0, 8)):
            c = oracle.Case(top=top, y=y, outcome=outcome, mode=mode, identity=identity, phase=phase)
            initial = oracle.fixture(c)
            wanted, calls = oracle.reference(initial, c)
            m = oracle.Oracle(words, initial, c).run()
            assert (oracle.public(m.memory), m.calls) == (oracle.public(wanted), calls)
            assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
            count += 1

        class Caller(oracle.Oracle):
            def record_call(self, target):
                if target == entry:
                    self.calls.append((target, tuple(self.arguments(1))))
                else:
                    super().record_call(target)

        for outcome, mode, passed, top, phase in itertools.product(
                (0, 1), (0, 7), (False, True), (tops[0], tops[2]), (0, 8)):
            c = oracle.Case(outcome=outcome, mode=mode, top=top, phase=phase)
            initial = oracle.fixture(c)
            oracle.put(initial, mask+4, 0xA5 if passed else 0)
            oracle.put(initial, table+4*index, entry)
            wanted, calls = (initial, [])
            if passed:
                wanted, calls = oracle.reference(initial, c)
                calls.insert(0, (entry, (oracle.OWNER,)))
            code = {entry+4*i: w for i, w in enumerate(words)}
            code.update({0x15158F68: 0, 0x15158F6C: 0})
            m = Caller(window, initial, c, entry=0x15158F40, connected=code)
            m.r[4], m.r[3], m.r[17], m.r[18], m.r[22], m.r[16] = mask, index, oracle.OWNER, 0xA5, table, 3
            m.before = m.r[:]
            m.code = WindowCode(m.code, m)
            m.code.ends = (0x15158F68, 0x15158F6C)
            try:
                m.run()
            except WindowBoundary:
                pass
            else:
                raise AssertionError("missing dispatch boundary")
            assert (oracle.public(m.memory), m.calls) == (oracle.public(wanted), calls)
            assert (m.r[17], m.r[18], m.r[22], m.r[16]) == (oracle.OWNER, 0xA5, table, 3 if passed else 4)
            count += 1
    print(count, "height effect and dispatch cases")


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
    print("159 words, 12 relocations")
