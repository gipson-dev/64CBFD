#!/usr/bin/env python3
"""Verify the live group record dispatcher against the independent callback model."""
from pathlib import Path
import itertools
import runpy
import struct

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_group_record_actor_dispatch_oracle as model

TARGETS = {"build/src/game/generated_49D30.c.o": [("func_15022528", 280, 10)]}


def exercise(text):
    words = struct.unpack_from(">70I", text, 0x22528)
    lookup = dict(zip(range(0x15083E90, 0x15083FB0, 4), struct.unpack_from(">72I", text, 0x83E90)))
    seen = set()

    def compare(case, connected=None):
        initial = model.connected_fixture(case) if connected else model.fixture(case)
        cpu = model.Oracle(words, initial, case, connected=connected)
        before = cpu.r[:]
        memory, calls = model.reference(initial, case, before, connected=connected is not None)
        cpu.run()
        assert cpu.memory == memory and cpu.calls == calls, case
        assert all(cpu.r[i] == before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        seen.update(cpu.visits)

    for byte in range(256):
        compare(model.Case(count=byte, pattern=1, phase=8*(byte & 1)))
        compare(model.Case(actor_id=byte, count=3))
        compare(model.Case(actor_id=byte, count=1, phase=8*(byte & 1)), lookup)
    for group, mode, edge in itertools.product(range(3), range(7), (0, 1, 2, 256, 258, 65535)):
        for field in ("mask1", "mask2", "kind"):
            compare(model.Case(group=group, mode=mode, actor_id=2, **{field: edge}))
    assert set(range(0x15022528, 0x15022640, 4)) <= seen


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    linked = sections[".game"][1]
    assert retail == linked
    jal = struct.pack(">I", 0x0C000000 | (0x15022528 >> 2 & 0x03FFFFFF))
    assert [i for i in range(0, len(retail), 4) if retail[i:i+4] == jal] == [0x1DA64]
    for image in (retail, linked):
        exercise(image)
    print("70 words, 10 relocations, 1146 cases per image including 256 with the actual lookup")
