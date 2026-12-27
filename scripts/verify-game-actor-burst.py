"""Verify the actor burst from fresh IDO code, production and retail."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
import itertools

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_actor_burst_150bbb5c_oracle as guest
from tools.tests import game_actor_burst_150bbb5c_native as native


def verify(tmp):
    name = "func_150BBB5C"
    obj = "build/src/game/generated_E8C10.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "burst.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 2348 and len(refs) == 58
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, guest.ENTRY, 2348)
    linked = struct.unpack_from(">587I", elf, pos)
    retail = struct.unpack_from(">587I", rom, 0xE900C)
    assert words == linked == retail

    cases = [guest.Case(*args) for args in itertools.product(range(16), range(4), (0, 1), (0, 8))]
    cases.extend(guest.Case(seed, pattern, 1, 0, gate)
                 for seed in (0, 15) for pattern in range(4) for gate in (0, 1))
    cases.extend(guest.Case(actor=0, gate=gate) for gate in (0, 2))
    visited = set()
    for case in cases:
        initial = guest.fixture(case)
        expected = guest.reference(initial, case)
        machine = guest.Oracle(words, initial, case).run()
        assert (guest.public(machine.memory), machine.calls, machine.obs) == expected
        assert all(machine.r[i] == v for i, v in machine.saved.items())
        assert tuple(machine.f[20:]) == machine.saved_fp
        visited.update(machine.visits)
    print(len(cases), "guest cases,", len(visited), "words visited", flush=True)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("s32 func_150BBB5C(")
    body = source[start:source.index("\n}", start)+2]
    declarations = (GAME / "include/game/actor_emitter.h").read_text()
    declarations += "\n" + source[source.index("extern f32 D_8009FEA8"):start]
    rows, _, fixture = native.build_fixture(tmp)
    template = Path(native.__file__).with_suffix(".c.in").read_text()
    # The installed mark includes four more trailing bytes than the early fixture.
    template = template.replace("BurstSpriteE8C10", "BurstMark").replace("textureIndex", "mode")
    template = template.replace("sizeof(BurstMark)==168", "sizeof(BurstMark)==172")
    # Match the current trail and sound prototypes in the fixture callbacks.
    trail = next(line for line in template.splitlines() if line.startswith("u8 *func_151DA6F8("))
    template = template.replace(trail, trail.replace("u8 ", "s32 ").replace("s32 *func_", "u8 *func_"))
    template = template.replace("s32 volume,s32 pitch,s32 flags", "u16 volume,s16 pitch,u8 flags")
    template = template.replace("s32 x,s32 y,s32 z,s32 minimum,s32 maximum",
                                "s16 x,s16 y,s16 z,s16 minimum,s16 maximum")
    test = tmp / "burst.c"
    test.write_text(template.replace("@DECLARATIONS@", declarations).replace("@BODY@", body))
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("burst" + opt)
        subprocess.run(native.native_command(opt) + [
            "-Wno-return-type", "-Wno-unused-variable", "-fstrict-aliasing", "-fno-fast-math", "-fno-builtin",
            test, fixture, "-o", exe], check=True, cwd=GAME.parent)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, len(rows), "native cases")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
