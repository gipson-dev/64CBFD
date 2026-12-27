"""Verify the direct selector-mask match, connected caller and portable shifts."""
import ast
import itertools
import os
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_185560.c"
OBJ = f"build/{OWNER}.o"


def guest():
    os.environ["SELECTOR_CANDIDATE"] = str(GAME / OBJ)
    from tools.tests import game_selector_mask_1515942c_common as g

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for addr, offset, size in [(g.entry, 0x1868DC, 360), (0x1507F128, 0xAC5D8, 28),
                               (g.HELPER, 0x17C190, 92)]:
        start = elf_slot_offset(elf, addr, size)
        assert elf[start:start + size] == rom[offset:offset + size]
    words = g.programs["candidate"]
    assert list(words) == g.programs["retail"]
    visited = set()

    def check(case):
        machine = g.Oracle(words, g.fixture(case), case).run()
        assert machine.r[2] == g.result(case) and len(machine.calls) == 1
        visited.update(machine.visits)

    values = (-32768, -33, -1, 0, 1, 2, 31, 32, 32767)
    for i in range(1024):
        args = tuple(values[((i >> (2*j)) + i*(j+1)) % len(values)] for j in range(5))
        fields = tuple((i*(13+2*j) + j*31) & 255 for j in range(5))
        for found, mutate in itertools.product((False, True), (0, 1)):
            check(g.Scenario(args, fields, found, mutate))
    for bits in range(32):
        args = tuple(-1 if bits & (1 << j) else j for j in range(5))
        check(g.Scenario(args, (0, 1, 2, 3, 4), True))
    assert set(range(g.entry, g.entry + 360, 4)) <= visited
    # This module executes both streams through the caller and real lookup.
    from tools.tests import game_selector_mask_1515942c_caller as caller
    assert caller.count == 512 and caller.diff == 0


def native(tmp):
    # Read the two C literals without running the historical build at import.
    path = GAME.parent / "tools/tests/game_selector_mask_1515942c_native.py"
    parts = {n.targets[0].id: ast.literal_eval(n.value) for n in ast.parse(path.read_text()).body
             if isinstance(n, ast.Assign) and isinstance(n.targets[0], ast.Name)
             and n.targets[0].id in ("prefix", "harness")}
    source = (GAME / OWNER).read_text()
    body = source[source.index("/* SLLV masks"):source.index("#undef SELECTOR_BIT")]
    path = tmp / "selector.c"
    exe = tmp / "selector"

    def run(text, opt, alias):
        path.write_text(parts["prefix"] + text + parts["harness"] + START)
        subprocess.run(native_command(opt) + ["-mstackrealign", alias, "-o", exe, path], check=True)
        return subprocess.run([exe]).returncode

    for alias in ("-fstrict-aliasing", "-fno-strict-aliasing"):
        for opt in ("-O0", "-O2", "-O3"):
            assert run(body, opt, alias) == 0
        assert run(body.replace("& 31", "& 15"), "-O2", alias) == 42


if __name__ == "__main__":
    check_compiler({OBJ: [("func_1515942C", 360, 1)]})
    guest()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
    print("4128 guest cases, all 90 words, 512 caller cases, 328960 native cases x 6 and two controls passed")
