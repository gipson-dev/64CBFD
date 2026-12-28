"""Check the alternate Euler matrix against fresh IDO output and the US image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments import game_rotation_matrix_15187d6c_match as match
from tools.tests import game_rotation_matrix_15187d6c_caller as caller
from tools.tests import game_rotation_matrix_15187d6c_native as native
from tools.tests import game_rotation_matrix_15187d6c_oracle as guest
from tools.tests.game_owner_pool import normalized_pools

NAME = "func_15187D6C"
OWNER = "build/src/game/generated_1B1600.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    unit = OWNER + ".alternate_rotation.compact"
    assert "--literal-object D_8008D578=" + unit in plan
    line, = [line for line in plan.splitlines() if " -o " + unit + " " in line]
    args, = [shlex.split(part) for part in line.split("&&") if unit in part]
    assert args[-3:] == ["-o", unit, "src/game/alternate_rotation.c"]
    obj = tmp / "rotation.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert code == fitted and len(code) == 332 and len(refs) == 9
    assert {i: items for i, items in refs.items() if any(n == ".rodata" for _, n in items)} == {
        12: [("R_MIPS_HI16", ".rodata")], 28: [("R_MIPS_LO16", ".rodata")]}
    assert {i: [(ty, "D_8008D578" if n == ".rodata" else n) for ty, n in items]
            for i, items in refs.items()} == bindings
    pool, entries = normalized_pools(obj)[".rodata"]
    assert not entries and pool == bytes.fromhex("3C8EFA35") + bytes(12)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    assert pool[:4] == rom[0x232038:0x23203c]
    for entry, offset, size in [(guest.ENTRY, 0x1b521c, 340), (guest.FACTOR, 0x232038, 4),
                                (0x15187bd8, 0x1b5088, 48)]:
        slot = elf_slot_offset(elf, entry, size)
        assert elf[slot:slot+size] == rom[offset:offset+size]
    raw = tuple(guest.bound_blob(code, refs, {**guest.syms, ".rodata": guest.FACTOR}))
    retail = struct.unpack_from(">83I", rom, 0x1b521c)
    assert raw == guest.words(GAME / OWNER) == retail

    # The historical runner builds the old guarded proposal. Supply the current
    # production object to both execution harnesses after checking it above.
    state = dict(raw_words=raw, retail_words=retail, rom=rom)
    with patch.object(match, "pad_both", return_value=(GAME / OWNER, None)):
        report = guest.run(state)
        assert report["cases"] == 686 and report["visited_words"] == 83
        assert caller.run(state)["cases"] == 250
    print("83 direct words, 686 matrix cases, 250 connected caller cases")

    source = (GAME / args[-1]).read_text()
    body = source[source.index("void " + NAME):].strip()
    with patch.object(match, "OUT", tmp), patch.dict(match.MANIFEST, body=body):
        results = native.run(state)
        assert set(results) == {"-O0", "-O2", "-O3"}
        assert all(r["cases"] == 343 and r["negatives"] == 5 for r in results.values())
    print(results)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
