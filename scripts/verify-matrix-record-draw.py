"""Compare the matrix batch renderer with its mutable-provider contract."""
import itertools
import shlex
import struct
import subprocess as sp
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from tools.tests import game_descriptor_record_draw_native as native
from tools.tests import game_descriptor_record_draw_oracle as g
from tools.tests.test_game_projected_packet_draw import native_command

root = Path("conker")
unit = "src/game/generated_1B5CC0.c"
source = (root / unit).read_text()
start = source.index("Gfx *func_151897A4(Gfx *cursor,")
body = source[start:source.index("\n}", start) + 2]
text, controls, count = native.program()
assert text.count(native.source.SELECTED) == 1
text = text.replace(native.source.SELECTED, body)
with tempfile.TemporaryDirectory(dir=root / "build") as tmp:
    folder = Path(tmp).relative_to(Path.cwd()) if Path(tmp).is_absolute() else Path(tmp)
    harness = folder / "batch.c"
    harness.write_text(text)
    for opt in ("-O0", "-O2", "-O3"):
        exe = folder / "batch"
        sp.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                "-Wno-unused-but-set-variable", harness, "-o", exe], check=True)
        sp.run([exe], check=True)
    print("native cases", count, "controls", len(controls), flush=True)
    obj = "build/" + unit + ".o"
    plan = sp.check_output(["make", "-Bn", obj], cwd=root, text=True)
    command = shlex.split(next(line for line in plan.splitlines() if " -o " + obj + ".compact " in line))
    raw = folder / "raw.o"
    command[command.index("-o") + 1] = str(raw.relative_to(root))
    sp.run(command, cwd=root, check=True)
    words = g.bound(raw)
    retail = list(struct.unpack_from(">71I", (root / "conker.us.bin").read_bytes(), 0x1B6C54))
    assert g.bound(root / obj) == retail
    # Guarded setup ends before the first callback. The loop itself must match.
    assert [i for i, (actual, expected) in enumerate(zip(words, retail))
            if actual != expected] == [24, 25, 27, 28, 30, 32, 33, 34, 35, 36, 37, 38]
    assert len(words) == len(retail)

    for n, case in enumerate(g.cases(), 1):
        initial = g.fixture(case)
        memory, calls, result, observations = g.reference(initial, case)
        for image in (words, retail):
            machine = g.Oracle(image, initial, case).run()
            assert (g.public(machine.memory, case), machine.calls, machine.r[2],
                    machine.observations) == (g.public(memory, case), calls, result, observations), case
    print("raw and retail cases", n)

    rom = (root / "conker.us.bin").read_bytes()
    assert struct.unpack_from(">I", rom, 0x232054)[0] == g.ENTRY
    visited = set()
    cases = itertools.product((0, 3), (0, 0x7FFF, 0x8000, 0xABCDFFFF),
                              (0, 15), (0, 8), (0, 1), (0, 1, 2), (False, True))
    for number, (size, view, mode, phase, group, nodes, other) in enumerate(cases, 1):
        case = g.Case(count=size, view=view, mode=mode, phase=phase)
        traces = []
        for image in (words, retail):
            machine = g.caller_machine(rom, image, case, nodes, other, group).run()
            visited.update(machine.visits)
            assert machine.pending_contract is None
            assert machine.completed_contracts == len(machine.caller_arguments)
            for args in machine.caller_arguments:
                assert args[1] in (g.DRAW, g.DRAW2)
                assert args[2] == g.u32(g.sign16(view))
            traces.append((g.public(machine.memory, case), machine.caller_arguments,
                           machine.calls, machine.r[2], machine.observations))
        assert traces[0] == traces[1], (case, group, nodes, other)
    assert set(range(g.PARENT, g.PARENT + 328, 4)) <= visited
    print("indirect caller cases", number)
