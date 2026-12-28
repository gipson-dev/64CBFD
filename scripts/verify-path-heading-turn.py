"""Verify script opcode 0x9D and its direct compiler match."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_path_heading_turn_match as checks
from tools.tests import game_path_heading_turn_oracle as g

GAME = ROOT / "conker"
UNIT = "src/game_A28B0.c"
NAME = "func_15077F64"
ENTRY = 0x15077F64


def native(folder):
    source = (GAME / UNIT).read_text()
    start = source.index("void func_15077F64(void) {")
    body = source[start:source.index("\n}", start) + 2]
    variants = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    for old, new in [
        ("row--;", "row++;"),
        ("row * 10] < distance", "row * 10] <= distance"),
        ("(u8)-magnitude", "magnitude"),
        (">> 8", ">> 7"),
        ("->unk250", "->unk24F"),
        ("= D_800D1891;", "= D_800D1890;"),
        ("magnitude, row);", "magnitude, D_800D1890 - 1);"),
    ]:
        assert body.count(old) == 1
        variants.append(("-O2", body.replace(old, new), 1))
    exe = folder / "native"
    for opt, variant, negative in variants:
        subprocess.run([*checks.native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        "-x", "c", "-", "-o", exe], cwd=ROOT, text=True,
                       input=checks.native.source(variant), check=True)
        status = subprocess.run([exe], timeout=60).returncode
        assert status in ((10, 11) if negative else (0,)), (opt, status, variant)
    print("SDK32 passed 1310720 cases per profile and seven controls.", flush=True)


def aliases(suite, raw, fitted):
    for alias, mode, mutation, phase in product((1, 2, 3, 4), (0, 1, 255), (0, 7, 8), (0, 8)):
        case = g.Case(alias=alias, mode=mode, angle=0x8000, threshold=0, mutation=mutation, phase=phase)
        symbols = g.symbols()
        home = g.STACK + phase - 40 + 30
        if alias == 2:
            symbols["D_800D154C"] = g.ACTOR + 0x78
        elif alias == 3:
            symbols["D_80099A3C"] = home - ((mode - 1) & 255) * 10
        elif alias == 4:
            symbols["D_800D1891"] = home
        initial = g.fixture(case, symbols)
        if alias == 2:
            # Writing the heading replaces the high half of the actor pointer.
            actor = case.angle << 16
            initial.update({actor + i: (i * 13 + 89) & 255 for i in range(0x340)})
            g.put(initial, actor + 0x76, case.current, 2)
        images = [bound_blob(*data, symbols, elf_order=True) for data in (fitted, raw)]
        assert images[0] == images[1]
        suite.compare(case, symbols, initial, images=images)
    print("72 alias cases passed.", flush=True)


def verify(folder):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and obj + ".compact " in line)
    compact = folder / "raw.o"
    subprocess.run(cmd[:-2] + [compact, UNIT], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    raw, fitted = payload(compact, NAME), payload(GAME / obj, NAME)
    assert raw == fitted and len(raw[0]) == 272 and len(raw[1]) == 14
    suite = checks.PathHeadingTurnTests()
    suite.out = folder
    suite.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, start, size):
        offset = elf_slot_offset(elf, address, size)
        data = elf[offset:offset+size]
        assert data == suite.rom[start:start+size]
        return data

    assert linked(g.DISPATCH + 157 * 4, 0x22B1F0 + 157 * 4, 4) == struct.pack(">I", ENTRY)
    linked(0x1507BD00, 0xA91B0, 116)
    suite.retail = list(struct.unpack_from(">68I", suite.rom, 0xA5414))
    suite.raw = bound_blob(*raw, elf_order=True)
    suite.fitted = bound_blob(*fitted, elf_order=True)
    suite.words = list(struct.unpack(">68I", linked(ENTRY, 0xA5414, 272)))
    assert suite.raw == suite.fitted == suite.words == suite.retail
    suite.receipt = lambda name, **values: print(name, values, flush=True)
    suite.test_02_independent_guest_contract_and_coverage()
    suite.test_03_both_original_helpers_and_FP_control()
    suite.test_05_original_dispatch_and_discarded_return()
    aliases(suite, raw, fitted)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        native(Path(temp))
        verify(Path(temp))
