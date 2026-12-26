"""Check the actor initialization with the production recipe and the Note 2112 oracles."""
import csv
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_object_defaults_match as tests
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_1505F188"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)
    assert refs == bindings and len(refs) == 6
    assert len(code) == len(padded) == 272
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    case = tests.ObjectDefaultsTests()
    case.out = tmp
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.retail = list(struct.unpack_from(">68I", case.rom, tests.match.ROM))
    symbols = tests.model.symbols()
    case.raw = bound_blob(code, refs, symbols)
    case.words = bound_blob(padded, bindings, symbols)
    patched = bytearray(code)
    assert [int(r["offset"], 0)//4 for r in rows] == [11, 13, 19, 20, 21, 22, 38]
    for row in rows:
        offset = int(row["offset"], 0)
        old, new = int(row["expected"], 0), int(row["replacement"], 0)
        assert struct.unpack_from(">I", code, offset)[0] == old
        # MTC1 uses fs. LWC1 and SWC1 use ft.
        assert old ^ new == (2 << (11 if offset == 44 else 16))
        struct.pack_into(">I", patched, offset, new)
    case.fitted = bound_blob(patched, refs, symbols)
    assert case.words == case.retail == case.fitted and patched == padded
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, tests.match.ENTRY, 272)
    assert elf[pos:pos+272] == struct.pack(">68I", *case.retail)
    case.test_02_independent_byte_protocol_and_original_helpers()
    case.test_04_all_six_original_caller_contexts()
    for first, second in ((0x30010, 0x80099630), (0x8009962C, 0x3014C),
                          (0x30038, 0x30038), (0x8009962C, 0x30084), (0x30118, 0x30180)):
        rebased = dict(symbols, D_8009962C=first, D_80099630=second)
        images = [bound_blob(blob, refs, rebased) for blob in (padded, code)]
        for mutation in (0, 3):
            case.compare(tests.model.Case(mutation=mutation, component=False), s=rebased, images=images)
    for path in tmp.glob("*.json"):
        print(json.loads(path.read_text()))
    source = (GAME / "src/game_83300.c").read_text()
    start = source.index("void func_1505F188(struct127 *object) {")
    body = source[start:source.index("\n}", start)+2]
    witnesses = list(tests.model.cases())
    for opt in ("-O0", "-O2", "-O3"):
        for text in (body, body.replace("object->gravity = D_80099630;", "object->gravity = unit;")):
            path = tmp / "init.c"
            path.write_text(tests.native.source(text, witnesses))
            exe = tmp / "init"
            subprocess.run([*tests.native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                            path, "-o", exe], cwd=GAME.parent, check=True)
            result = subprocess.run([exe], timeout=30)
            assert result.returncode == 0 if text == body else result.returncode > 0
        print(opt, "cases", len(witnesses), "gravity control rejected")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
