"""Verify joint-sphere contact scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_joint_sphere_query as model

NAME = "func_15080D20"
SOURCE = "src/game/generated_AE1D0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 876 and len(refs) == len(bindings) == 18
    assert hashlib.sha256(code).hexdigest() == "77d3916d49664d5b1b7a1680fb77c06cc91c274c0cc8bddfbbdbd7ed9e74f4bf"
    assert code[:4] == output[:4] == bytes.fromhex("27bdff30")
    moved = dict(refs)
    moved[92*4] = moved.pop(96*4)
    assert moved == bindings
    assert moved[92*4] == [("R_MIPS_HI16", "D_80086C60")]

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 79 and [int(r["offset"], 0) for r in rows] == changed
    assert set(changed).isdisjoint(4 * i for i in (56, 108, 172, 174))
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    pc = model.ENTRY
    assert symbols[NAME] == pc
    pos = elf_slot_offset(elf, pc, len(code))
    linked = struct.pack(">219I", *bound_blob(output, bindings, symbols))
    assert linked == elf[pos:pos+876] == rom[0xAE1D0:0xAE53C]
    caller = 0xAEAD8 + 0x15000000 - 0x2D4B0
    pos = elf_slot_offset(elf, caller, 8)
    assert elf[pos:pos+8] == rom[0xAEAD8:0xAEAE0]

    model.ContactTests.setUpClass()
    test = model.ContactTests()
    test.test_guest()
    seen, records = model.replay(bound_blob(code, refs, symbols), rom)
    assert len(records) == 128 and len(seen) == 212 and records == test.records
    test.test_native()
    print("219 words, 18 bindings, 79 guards, 128 paired guest cases and three native profiles")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "contact.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
