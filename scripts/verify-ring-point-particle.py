"""Verify the unguarded ring emission callback using the live source and linked image."""

import itertools
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler

from tools.tests import game_ring_emitter_150c99b4_callers as caller
from tools.tests import game_ring_emitter_150c99b4_guest as g
from tools.tests import game_ring_emitter_150c99b4_native as native

SRC = "src/game/generated_F5800.c"


def guest():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(va, off, n):
        i = g.p.elf_slot_offset(elf, va, n)
        blob = elf[i : i + n]
        assert blob == rom[off : off + n]
        return list(struct.unpack(f">{n // 4}I", blob))

    ws = linked(g.ENTRY, 0xF6E64, 552)
    words = linked(caller.WINDOW, 0xF6168, 44)
    (slot,) = linked(caller.TABLE, 0x22D318, 4)
    assert slot == g.ENTRY
    for c in g.cases():
        g.check(ws, c)
    code = dict(zip(range(g.ENTRY, g.ENTRY + 552, 4), ws))
    count = 0
    for phase, angle, mode, outcome in itertools.product(
        (0, 8), (0, 127, 128, 255), (0, 7, 15), (0, 1)
    ):
        c = g.Case(
            phase=phase,
            angle=0xABCDEF00 | angle,
            mode=mode,
            outcome=outcome,
            point_override=g.STACK + phase + 0x74,
        )
        memory = g.fixture(c)
        g.put(memory, g.OWNER + 0x3C, 0, 1)
        g.put(memory, caller.TABLE, slot)
        m = g.Oracle(
            words,
            c,
            entry=caller.WINDOW,
            memory=dict(memory),
            arguments=(),
            connected=code,
        )
        m.r[16] = g.OWNER
        m.r[17] = c.angle
        m.r[23] = g.point(c)
        m.r[30] = caller.TABLE
        m.f[20] = c.unused_sine
        m.f[2] = c.unused_cosine
        m.before = m.r[:]
        m.before_f = m.f[:]
        wanted, calls, obs, fcsr = g.reference(memory, c)
        caller.run(m)
        expected = (g.OWNER, g.point(c), angle, c.unused_sine, c.unused_cosine)
        assert m.calls == [(g.ENTRY, expected), *calls]
        assert g.public(m.memory, c) == g.public(wanted, c)
        assert m.observations == obs and m.fcsr == fcsr
        assert (
            m.r[29] == g.STACK + phase
            and m.r[16:24] == m.before[16:24]
            and m.r[30] == m.before[30]
            and m.f[20:] == m.before_f[20:]
        )
        count += 1
    print(len(g.cases()), "guest cases,", count, "linked caller cases")


def host():
    # Use the shared fixture generator with the current owner instead of its historical snapshot.
    src = (GAME / SRC).read_text()
    begin = src.index("typedef struct {\n    u32 field00,field04;")
    end = src.index("\n}", src.index("void func_150C99B4(")) + 2
    with (
        patch.dict(native.p.MANIFEST, selected_source=src),
        patch.object(native, "selected", return_value=src[begin:end]),
    ):
        program, count = native.generate()
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"

        def run(text, opt):
            cmd = native.native_command(opt) + [
                "-frounding-math",
                "-fno-builtin",
                "-x",
                "c",
                "-",
                "-o",
                exe,
            ]
            subprocess.run(cmd, input=text, text=True, cwd=GAME.parent, check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(program, opt) == 0
        early = program.replace(
            "sample = func_150ADA68();\n        base = owner->growthRate;",
            "base = owner->growthRate;\n        sample = func_150ADA68();",
        )
        assert early != program and run(early, "-O2") == 42
    print(count, "native cases per profile, early growth-rate read rejected")


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_150C99B4", 552, 18)]})
    guest()
    host()
