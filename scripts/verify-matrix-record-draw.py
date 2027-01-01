"""Compare the matrix batch renderer with its mutable-provider contract."""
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
    for n, case in enumerate(g.cases(), 1):
        initial = g.fixture(case)
        memory, calls, result, observations = g.reference(initial, case)
        for image in (words, retail):
            machine = g.Oracle(image, initial, case).run()
            assert (g.public(machine.memory, case), machine.calls, machine.r[2],
                    machine.observations) == (g.public(memory, case), calls, result, observations), case
    print("raw and retail cases", n)
