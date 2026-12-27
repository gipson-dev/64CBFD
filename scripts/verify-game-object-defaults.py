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
    command, = [line for line in plan.splitlines() if f" -o {obj}.actor_defaults.compact " in line]
    args = shlex.split(next(part for part in command.split(" && ") if ".actor_defaults.compact" in part))
    raw = tmp / "game_83300.c.o.actor_defaults.compact"
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    subprocess.run(["python3", "-B", "../scripts/verify-game-math-pools.py",
                    tmp / "game_83300.c.o.compact", "--literal-object", f"D_8009962C={raw}"],
                   cwd=GAME, check=True)
    code, refs = payload(raw, name)
    refs = {i: [(kind, "D_8009962C" if n == ".rodata" else n) for kind, n in row]
            for i, row in refs.items()}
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
    assert not rows and code == padded
    case.fitted = case.raw
    assert case.words == case.retail == case.raw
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
    source = (GAME / "src/game/actor_defaults.c").read_text()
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
