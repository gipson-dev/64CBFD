"""Rebuild the triangle height queries and check every US instruction and binding."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_context2_height_pair_oracle as context2
from tools.tests import game_entity_height_pair_oracle as entity
from tools.tests import game_highest_height_150450cc_oracle as guest

SOURCE = "src/game/generated_71820.c"
OBJ = "build/" + SOURCE + ".o"
FUNCTION = "func_150450CC"


def compile_owner(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    lines = plan.replace("\\\n", " ").splitlines()
    pre, = [x for x in lines if x.endswith(" > build/" + SOURCE)]
    cc, = [x for x in lines if x.endswith(" -o " + OBJ + ".compact build/" + SOURCE)]
    post, = [x for x in lines if " --post-process " + OBJ + ".compact " in x]
    source, raw = tmp / "query.c", tmp / "query.o"
    with source.open("wb") as out:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
    subprocess.run(shlex.split(cc)[:-2] + [raw, source], cwd=GAME, check=True)
    subprocess.run(shlex.split(post.replace(OBJ + ".compact", str(raw))), cwd=GAME, check=True)
    return raw


def verify(raw):
    code, refs = payload(raw, FUNCTION)
    fitted, bindings = payload(GAME / OBJ, FUNCTION)
    assert len(code) == len(fitted) == 576 and refs == bindings
    assert code == fitted
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == FUNCTION for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[FUNCTION] == guest.ENTRY
    start = elf_slot_offset(elf, guest.ENTRY, 576)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0x7257C)
        assert rom.read(576) == elf[start:start+576] == struct.pack(
            ">144I", *bound_blob(fitted, bindings, symbols))

    words = guest.words(raw)
    cases = guest.cases()
    for case in cases:
        context = guest.original_context() if case.real_context else None
        machine = guest.Oracle(words, guest.fixture(case), case, connected=context)
        machine.run()
        guest.check(machine, case)
    print(len(cases), "guest cases, 144 direct words and no guards")



def verify_entity_pair(raw, oracle, size):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    for kind, function in enumerate(oracle.FUNCTIONS):
        code, refs = payload(raw, function)
        fitted, bindings = payload(GAME / OBJ, function)
        assert len(code) == len(fitted) == size
        # The helper can change the saved selection at sp+0x20.
        assert struct.unpack_from(">I", code, 0)[0] == 0x27BDFFD8
        for index, op in ((18, 0xAFA00020), (31, 0x8FA00020)):
            assert struct.unpack_from(">I", code, 4 * index)[0] & 0xFFE0FFFF == op
        assert (code, refs) == (fitted, bindings)
        with (GAME / "retail_word_patches.us.csv").open() as stream:
            assert not any(row["function"] == function for row in csv.DictReader(stream))

        entry = oracle.ENTRIES[kind]
        assert symbols[function] == entry
        start = elf_slot_offset(elf, entry, size)
        with (GAME / "conker.us.bin").open("rb") as rom:
            rom.seek(0x7257C + entry - 0x150450CC)
            linked = struct.pack(f">{size // 4}I", *bound_blob(fitted, bindings, symbols))
            assert rom.read(size) == elf[start:start+size] == linked
        cases = oracle.cases(kind)
        words = oracle.words(raw, kind)
        for case in cases:
            machine = oracle.Oracle(words, oracle.fixture(case), case)
            machine.run()
            oracle.check(machine, case)
        print(function, len(cases), "guest cases,", size // 4, "direct words and no guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        raw = compile_owner(Path(directory))
        verify(raw)
        verify_entity_pair(raw, context2, 612)
        verify_entity_pair(raw, entity, 580)

        # Exercise both context-2 queries with the live declarations and bodies.
        from tools.tests import game_context2_height_pair_native as native
        (Path(directory) / "final-owner.c").write_bytes((GAME / SOURCE).read_bytes())
        native.main(Path(directory))
