"""Check the turn selector with the production recipe and the Note 2090 oracles."""
import csv
import hashlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_turn_animation_select_match as oracle


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15056A00"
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
    assert refs == bindings == oracle.match.BINDINGS
    assert len(code) == len(padded) == 264
    changes = {i for i in range(0, 264, 4) if code[i:i+4] != padded[i:i+4]}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert len(rows) == 9 and changes == {int(r["offset"], 0) for r in rows}
    assert code[128:132] == bytes.fromhex("010fc021")

    case = oracle.GameTurnAnimationSelectMatchTests()
    case.out = tmp
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.retail = list(struct.unpack_from(">66I", case.rom, oracle.match.ROM))
    case.raw = bound_blob(code, refs)
    case.fitted = bound_blob(padded, bindings)
    assert case.fitted == case.retail
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = oracle.match.elf_slot_offset(elf, oracle.TABLE, 2560)
    case.real_table = elf[offset:offset+2560]
    assert hashlib.sha256(case.real_table).hexdigest() == (
        "45d7975e11bf3080b2a3f0aa67c692a2f97e7a901e28983780c1b1a8a9f0d498"
    )
    case.test_02_all_byte_arguments_thresholds_sentinels_and_real_data()
    case.test_03_table_actor_aliases_and_incoming_home_aliases()
    case.test_05_original_call_windows_gates_homes_and_preserved_outputs()
    source = (GAME / "src/game_83300.c").read_text()
    start = source.index("void func_15056A00(void *inputActor")
    body = source[start:source.index("\n}", start)+2]
    native = tmp / "selector.c"
    native.write_text(oracle.native_source(body))
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "selector"
        subprocess.run([*oracle.native_command(opt), "-fno-strict-aliasing", "-mstackrealign",
                        native, "-o", exe], cwd=oracle.ROOT, check=True)
        subprocess.run([exe], check=True)
    for receipt in sorted(tmp.glob("*.json")):
        print(receipt.read_text())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
