"""Check direct route control point code generation, aliases and callers."""
import csv
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_route_vector_integration import (
    RouteVectorIntegrationTests, SITES, WINDOWS, parent, previous, source, vector,
)
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
UNIT = "src/game/generated_B3020.c"


def payload(path):
    text, functions, refs = parse_object(path)
    fn = functions[source.FUNCTION]
    start = fn["value"]
    end = start + fn["size"]
    return text[start:end], {i-start: v for i, v in refs.items() if start <= i < end}


def native(out, body):
    cases = list(itertools.product((0, 5, 15), (0, 2, 18, 242), (0,),
                                   (0x3F000000, 0xBF000000), range(6)))
    header = vector.NATIVE.replace("ROWS", ",\n".join(map(vector.native_case, cases)))
    cached = body.replace("f32 deltaZ;", "f32 deltaZ, speed;").replace(
        "            xOutput[slot] = deltaX", "            speed = *(f32 *)record;\n            xOutput[slot] = deltaX")
    controls = {
        "unsigned": body.replace("*(s16 *)", "*(u16 *)"),
        "narrow": body.replace("deltaX = (f32)(", "deltaX = (f32)(s16)("),
        "cached": cached.replace("deltaZ * *(f32 *)record", "deltaZ * speed"),
    }
    for name, variant in {"-O0": body, "-O2": body, **controls}.items():
        path = out / (name + ".c")
        path.write_text(header + variant)
        exe = path.with_suffix("")
        cmd = vector.native_command("-O0" if name == "-O0" else "-O2")
        subprocess.run([*cmd, "-fno-strict-aliasing", "-mstackrealign", path, "-o", exe],
                       cwd=ROOT, check=True)
        result = subprocess.run([exe], capture_output=True)
        assert result.returncode == (23 if name in controls else 0), (name, result)
        assert not result.stdout and not result.stderr
    print("Native cases per profile", len(cases) + 65536, flush=True)


def verify(out):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True).splitlines()
    pre = next(line for line in plan if line.endswith(" > build/" + UNIT))
    unit = out / "owner.c"
    with unit.open("wb") as stream:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    fitted = payload(GAME / obj)
    cmd = next(shlex.split(line) for line in plan
               if "/cc -c " in line and obj + ".compact " in line)
    test = RouteVectorIntegrationTests()
    test.root, test.out, test.installed = ROOT, out, True
    test.obj = out / "raw.o"
    subprocess.run(cmd[:-2] + [test.obj, unit], cwd=GAME, check=True)
    test.raw, test.bindings = payload(test.obj)
    assert len(test.raw) == 332 and len(test.bindings) == 2
    assert (test.raw, test.bindings) == fitted
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert not any(row["function"] == source.FUNCTION for row in csv.DictReader(f))
    original = previous.assembly.ViewListSetupTests.original.__func__(
        test, "original-vector", (GAME / "asm/B3020.s").read_text(), source.FUNCTION)
    assert payload(original) == fitted
    test.normalized, test.moved = fitted
    test.words = previous.layout.relocate(test.raw, test.bindings, {"D_800D2350": vector.GLOBAL})
    test.image = (GAME / "build/conker.us.elf").read_bytes()
    test.rom = (GAME / "conker.us.bin").read_bytes()

    def linked(entry, length):
        start = source.prior.elf_slot_offset(test.image, entry, length)
        data = test.image[start:start+length]
        assert data == test.rom[entry-0x14FD2B50:entry-0x14FD2B50+length]
        return data

    test.normal = list(struct.unpack(">83I", linked(source.ENTRY, 332)))
    test.truth = list(struct.unpack_from(">83I", test.rom, source.ROM))
    assert test.words == test.normal == test.truth
    opcode = 0x0C000000 | ((source.ENTRY >> 2) & 0x3FFFFFF)
    sites = []
    with (GAME / "retail_layout.us.txt").open() as f:
        for row in csv.DictReader(f):
            if row["section"] == "game":
                for pc in range(int(row["address"], 0), int(row["end"], 0), 4):
                    if struct.unpack_from(">I", test.rom, pc-0x14FD2B50)[0] == opcode:
                        sites.append(pc)
    assert tuple(sites) == SITES
    for entry, stop in WINDOWS:
        linked(entry, stop-entry+4)
    test.helpers = {}
    for entry, count in parent.HELPERS.items():
        if entry != source.ENTRY:
            body = struct.unpack(">%dI" % count, linked(entry, count*4))
            test.helpers.update(zip(range(entry, entry+count*4, 4), body))

    owner = (GAME / UNIT).read_text()
    start = owner.index("void " + source.FUNCTION + "(u8 *record")
    native(out, owner[start:owner.index("\n}", start)+2])
    test.test_02_full_memory_and_access_order()
    test.test_03_fired_memory_prefixes()
    test.test_08_independent_rebases()
    test.test_11_complete_live_C_caller_with_real_linked_helpers()
    test.test_12_four_retail_only_windows_real_delay_slots_and_consumers()
    for result in sorted(out.glob("*.json")):
        print(result.name, result.read_text().strip())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
