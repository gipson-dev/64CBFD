"""Verify direct actor byte selection against the US slot and Note 2231 models."""
from pathlib import Path
import itertools
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_actor_selection_15075650_oracle as guest
from tools.tests import game_actor_selection_15075650_native as native
from tools.tests.game_actor_selection_15075650_caller import CallerOracle, WRAPPERS
from tools.experiments.game_actor_selection_15075650_match import ROM

GAME = ROOT / "conker"
SOURCE = "src/game_A28B0.c"
NAME = "func_15075650"


def direct(tmp):
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.endswith(" -o " + target + ".compact " + SOURCE)]
    obj = tmp / "raw.o"
    subprocess.run(args[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    words = guest.words(obj)
    data = struct.pack(">141I", *words)
    for name in ("conker.us.bin", "build/conker.us.bin"):
        assert (GAME / name).read_bytes()[ROM:ROM+564] == data
    assert "," + NAME + "," not in (GAME / "retail_word_patches.us.csv").read_text()
    return words


def callers(words):
    retail = (GAME / "conker.us.bin").read_bytes()
    image = (GAME / "build/conker.us.bin").read_bytes()
    jal = struct.pack(">I", 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF))
    assert [i for i in range(0, len(image)-3, 4) if image[i:i+4] == jal] == [
        offset+8 for _, offset, _ in WRAPPERS]
    count = 0
    for entry, offset, status in WRAPPERS:
        assert image[offset:offset+44] == retail[offset:offset+44]
        wrapper = list(struct.unpack_from(">11I", image, offset))
        for mode, mutation, phase, real in itertools.product(
                (0, 254, 255), (0, 1, 2, 4, 8, 15), (0, 8), (False, True)):
            case = guest.replace(guest.Case(), mode=mode, mutation=mutation, phase=phase, real=real)
            connected = dict(zip(range(guest.ENTRY, guest.ENTRY+564, 4), words))
            connected.update(guest.helper_code(case))
            cpu = CallerOracle(wrapper, guest.fixture(case), case, entry=entry, connected=connected)
            cpu.root_calls = 0
            cpu.r[29] = guest.STACK+phase+24
            cpu.before = cpu.r[:]
            saved_f = cpu.f[:]
            cpu.run()
            assert cpu.root_calls == 1
            expected, calls, observations, trap = guest.reference(cpu.root_initial, case)
            assert not trap
            expected[guest.read(expected, guest.SYMS["D_800D154C"])+0x223] = status
            assert (guest.public(cpu.memory), cpu.calls, cpu.observations) == (
                guest.public(expected), calls, observations)
            assert cpu.r[16:24] == cpu.before[16:24] and cpu.r[28:] == cpu.before[28:]
            assert cpu.f[20:] == saved_f[20:]
            count += 1
    print(count, "caller cases passed", flush=True)


def replay(words):
    count = traps = 0
    seen = set()
    for case in guest.cases():
        expect_trap = guest.reference(guest.fixture(case), case)[3]
        for pattern in range(3 if expect_trap else 1):
            cpu = guest.Oracle(words, guest.fixture(case), case,
                               connected=guest.helper_code(case), zero_pattern=pattern)
            trapped = False
            try:
                cpu.run()
            except guest.TrapBoundary:
                trapped = True
            guest.check(cpu, case, trapped=trapped)
            seen.update(cpu.visits)
            count += 1
            traps += int(trapped)
    missed = [i for i in range(141) if guest.ENTRY+4*i not in seen]
    assert missed == [84, 87, 88, 89, 111, 112, 113], missed
    print(count, "MIPS cases passed including", traps, "trap prefixes")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        code = direct(tmp)
        callers(code)
        native.out = tmp
        shutil.copyfile(GAME / SOURCE, tmp / "final-owner.c")
        native.main()
        replay(code)
