"""Validate the direct tapered-resource constructor and its wrapper."""
import hashlib
import itertools
import re
import runpy
import struct
from pathlib import Path

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_tapered_resource_constructor_15156190_guest as g

TARGETS = {"build/src/game/generated_183640.c.o": [("func_15156190", 504, 2)]}


def exercise(text, init):
    def words(pc, n):
        return struct.unpack_from(">%dI" % n, text, pc - 0x15000000)

    constructor = words(g.ENTRY, 126)
    assert constructor[0] == 0x27BDFFB8
    connected = {}
    for va, code in ((g.ALLOC, words(g.ALLOC, 28)),
                     (g.ZERO, struct.unpack_from(">40I", init, 0x216F0))):
        connected.update({va+4*i: w for i, w in enumerate(code)})
    count = 0
    for kind, slot, outcome, mutation in itertools.product((0, 1, 255), (0, 255), (0, 1), (0, 1)):
        c = g.Case(kind=kind, slot=slot, outcome=outcome, mutation=mutation, seed=kind+slot)
        initial = g.fixture(c)
        expected, _, answer = g.reference(initial, c)
        if answer:
            expected[g.OUTPUT+1] = c.context & 255
            expected[g.OUTPUT+12] = c.slot & 255
        machine = g.Oracle(constructor, initial, c, connected=connected).run()
        assert machine.r[2] == answer and g.public(machine.memory) == g.public(expected)
        assert machine.f[20:] == machine.before_f[20:]
        count += 1
    wrapper = words(g.WRAPPER, 12)
    callbacks = {g.ENTRY+4*i: w for i, w in enumerate(constructor)}
    for kind, outcome, mutation in itertools.product((0, 1, 255), (0, 1), (0, 1)):
        c = g.Case(kind=kind, slot=255, context=0, extra=17, outcome=outcome, mutation=mutation)
        initial = g.fixture(c)
        expected, calls, _ = g.reference(initial, c)
        m = g.Oracle(wrapper, initial, c, entry=g.WRAPPER, connected=callbacks,
                     arguments=(g.INPUT, kind, 17)).run()
        assert m.calls == [(g.ENTRY, (g.INPUT, kind, 17, 255, 0)), *calls], m.calls
        assert g.public(m.memory) == g.public(expected)
        count += 1
    assert count == 36
    return constructor


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    assert hashlib.sha256(rom).hexdigest() == "f2ce85ad021adccf773bc62f847b4818bca5227bfdd5d14433231f8c663fd382"
    for word, expected in [(0x0C000000 | ((g.ENTRY >> 2) & 0x3FFFFFF),
                            [0xDFBD0, 0xE1250, 0x1810E8, 0x183850]),
                           (0x08000000 | ((g.ENTRY >> 2) & 0x3FFFFFF), []), (g.ENTRY, [])]:
        assert [m.start() for m in re.finditer(re.escape(struct.pack(">I", word)), rom)
                if m.start() % 4 == 0] == expected
    retail = rom[0x2D4B0:0x2275E0], rom[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".init"][1]
    assert linked == retail
    images = [("retail", exercise(*retail)), ("linked", exercise(*linked))]
    cases = list(g.corpus())
    for case in cases:
        g.compare(case, images)
    assert len(cases) == 352
    print("126 words, two relocations, four callers, 352 packet and 36 connected cases per image")
