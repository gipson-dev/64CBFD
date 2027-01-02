"""Check the current frustum routine against the US slot and Note 1368 oracles."""
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_view_frustum_planes as planes
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
SOURCE = "src/game_476D0.c"
NAME = "func_1501B22C"


def direct(tmp):
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.endswith(" -o " + target + ".compact " + SOURCE)]
    raw = tmp / "view.o"
    subprocess.run(args[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, funcs, refs = parse_object(raw)
    start = funcs[NAME]["value"]
    assert funcs[NAME]["size"] == 236
    reloc = {p-start: r for p, r in refs.items() if start <= p < start+236}
    assert len(reloc) == 10
    words = bound_blob(code[start:start+236], reloc, {
        "D_800BE628": planes.BASE, "D_80096900": planes.SCALE_H,
        "D_80096904": planes.SCALE_V, "cosf": planes.COS, "sinf": planes.SIN,
    })
    slot = struct.pack(">59I", *words) + bytes(8)
    for file in ("conker.us.bin", "build/conker.us.bin"):
        assert (GAME / file).read_bytes()[0x486DC:0x487D0] == slot
    assert "," + NAME + "," not in (GAME / "retail_word_patches.us.csv").read_text()
    return list(words) + [0, 0]


def native(tmp):
    # Generate the historical harness and exercise its original negative controls.
    fixture = planes.ViewFrustumPlaneTests()
    fixture.out = tmp
    fixture.test_06_native32_planes_helper_contracts_and_controls()
    template = (tmp / "native-O2.c").read_text()
    assert template.count(planes.source.BODY) == 1
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_1501B22C(s32 index) {")
    body = source[start:source.index("\n}", start)+2]
    src = tmp / "current.c"
    exe = tmp / "current"
    flags = "-m32 -std=c11 -msse2 -mfpmath=sse -mstackrealign -fno-strict-aliasing -fwrapv -fno-builtin -ffp-contract=off -ffreestanding -nostdlib -static -fno-pie -no-pie -fno-stack-protector -Wall -Wextra -Werror -Wno-misleading-indentation"
    for opt in ("-O0", "-O2", "-O3"):
        for negative in (False, True):
            candidate = body.replace("verticalSine = -verticalSine;", "") if negative else body
            src.write_text(template.replace(planes.source.BODY, candidate))
            subprocess.run(["cc", opt, *flags.split(), src, "-o", exe], check=True)
            assert subprocess.run([exe]).returncode == (2 if negative else 0)
    print("896 native cases and sign control per optimization passed", flush=True)


def guest(words):
    seen = set()
    stack = planes.machine.STACK

    def public(memory):
        return {a: v for a, v in memory.items() if not stack-0x600 <= a < stack+0x180}

    cases = 0
    for index, angles, alias, mode, seed, phase in itertools.product(
            (0, 1, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000), planes.ANGLES,
            range(3), range(4), range(8), (0, 8)):
        memory, view, args, _ = planes.fixture(index, *angles, alias, phase)
        expected, calls = planes.reference(memory, view, seed, mode)
        cpu = planes.PlaneOracle(words, memory, args, view, seed, mode, phase).run()
        assert cpu.calls == calls and public(cpu.memory) == public(expected)
        seen.update(cpu.visits)
        cases += 1
    assert seen == set(range(0x1501B22C, 0x1501B318, 4))
    print(cases, "guest cases passed, all 59 instructions reached")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        words = direct(tmp)
        native(tmp)
        guest(words)
