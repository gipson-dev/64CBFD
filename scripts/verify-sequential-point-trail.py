"""Check the sequential point emitter, its registry dispatch and its cleanup."""

import runpy
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler

from tools.tests import game_sequential_trail_emitter_151072bc_caller as caller
from tools.tests import game_sequential_trail_emitter_151072bc_models as g
from tools.tests import game_sequential_trail_emitter_151072bc_native as native

SRC = "src/game/generated_133190.c"


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".game"][1]
    rom = (GAME / "conker.us.bin").read_bytes()
    assert code == rom[0x2D4B0:0x2275E0]
    assert struct.unpack_from(">I", sections[".game_data"][1], 0x8A5E0 - 0x82B20) == (
        g.ENTRY,
    )
    assert struct.unpack_from(">I", rom, 0x22F0A0) == (g.ENTRY,)

    def words(addr, n):
        return struct.unpack_from(f">{n}I", code, addr - 0x15000000)

    body = words(g.ENTRY, 210)
    dispatch = words(caller.DISPATCH, 45)
    clean = words(caller.CLEAN, 6)
    seen = set()
    cases = list(g.corpus())
    for c in cases:
        q = g.Machine(body, c).run()
        q.verify()
        seen.update(pc for pc in q.visits if g.ENTRY <= pc < g.ENTRY + 840)
    assert len(seen) == 205
    releases = cleanups = 0
    for i in range(128):
        c = g.Case(
            active=i % 7 == 0,
            count=(0, 1, 2, 5)[i % 4],
            index=i // 4 % 4,
            allocated=i % 5 != 0,
            seed=i,
            phase=(i & 1) * 8,
            mutation=i // 2 % 64,
            rm=i // 9 % 4,
        )
        a = caller.Machine(dispatch, body, c, i).complete()
        for poison in (0, 0xFFFFFFFF):
            assert caller.observable(
                caller.Machine(dispatch, body, c, i, poison).complete()
            ) == caller.observable(a)
        releases += int(any(t == caller.RELEASE for t, _ in a.calls))
        if any(t == g.COPY for t, _ in a.calls):
            expected = dict(a.memory)
            g.put(expected, g.OWNER + 48, 0)
            q = g.Machine(
                clean, c, memory=a.memory, entry=caller.CLEAN, arguments=(g.RECORD,)
            ).run()
            assert g.public(q.memory, c) == g.public(expected, c)
            cleanups += 1
    assert releases and cleanups
    print(
        len(cases),
        "direct, 128 dispatch,",
        releases,
        "releases,",
        cleanups,
        "cleanups",
        flush=True,
    )


def host():
    s = (GAME / SRC).read_text()
    body = s[
        s.index("/* IDO draws heading") : s.index("\n}", s.index("void func_151072BC("))
        + 2
    ]
    inputs, expected, _ = native.wire()
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        root = Path(tmp)
        for suffix in ("c", "h"):
            shutil.copyfile(
                GAME.parent
                / f"tools/tests/fixtures/game_actor_corner_quad_1506e2cc_runtime.{suffix}",
                root / f"native_runtime.{suffix}",
            )
        (root / "cases.bin").write_bytes(inputs)
        (root / "contract.h").write_text(native.HEADER)
        for name, part in (
            ("providers", native.PROVIDERS),
            ("caller", native.CALLER),
            ("harness", native.HARNESS),
        ):
            (root / (name + ".c")).write_text('#include "contract.h"\n' + part)
        flags = "-m32 -msse2 -mfpmath=sse -std=gnu11 -ffreestanding -nostdlib -static -fno-pie -no-pie -fno-stack-protector -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32 -fstrict-aliasing -fno-builtin -fsanitize=undefined -fsanitize-undefined-trap-on-error -frounding-math -fno-fast-math -ffp-contract=off -Werror=lto-type-mismatch".split()

        def run(text, *opts):
            (root / "target.c").write_text(
                '#include "contract.h"\n#define memcpy N254_copy\n' + text
            )
            subprocess.run(
                [
                    "gcc",
                    *flags,
                    *opts,
                    "-I",
                    GAME / "include",
                    "-I",
                    GAME / "include/2.0L",
                    "target.c",
                    "providers.c",
                    "caller.c",
                    "harness.c",
                    "native_runtime.c",
                    "-o",
                    "run",
                ],
                cwd=root,
                check=True,
            )
            return subprocess.run(
                [root / "run", root / "cases.bin"],
                cwd=root,
                timeout=30,
                capture_output=True,
            )

        for opts in (("-O0",), ("-O2",), ("-O3",), ("-O2", "-flto")):
            q = run(body, *opts)
            assert q.returncode == 0 and q.stdout == expected, q.stderr[:300]
        swapped = body.replace(
            "u32 first = func_150ADA20();\n    u32 second = func_150ADA20();",
            "u32 second = func_150ADA20();\n    u32 first = func_150ADA20();",
        )
        wrong = run(swapped, "-O2")
        assert (
            swapped != body and wrong.returncode in (0, 42) and wrong.stdout != expected
        )
        print(
            "Native transcripts matched at O0, O2, O3 and LTO. Swapped draws rejected."
        )


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_151072BC", 840, 14)]})
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        g.p.O = Path(scratch)
        guest()
        host()
