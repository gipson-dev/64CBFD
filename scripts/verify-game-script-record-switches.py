"""Verify both script-record switches against fresh IDO output and the US image."""
import csv
import os
import shlex
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import test_game_script_record_query as query
from tools.tests import test_game_script_record_update as update

OBJ = "build/src/game/generated_CBDB0.c.o"


def check_unit(tmp, plan, kind, model, table, offsets):
    unit = "script_record_" + kind
    name = f"func_{model.ENTRY:08X}"
    cmd, = [shlex.split(part) for line in plan.splitlines() for part in line.split(" && ")
            if part.endswith(f" src/game/{unit}.c") and "/cc -c " in part]
    assert f"--literal-object {table}={OBJ}.{unit}.compact" in plan
    raw = tmp / (unit + ".o")
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    fitted, bindings = payload(GAME / OBJ, name)
    # Only the local jump table section gets a retail symbol at link time.
    assert sum(symbol == ".rodata" for pairs in refs.values() for _, symbol in pairs) == 2
    assert {pc: [(rel, table if symbol == ".rodata" else symbol) for rel, symbol in pairs]
            for pc, pairs in refs.items()} == bindings
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == name]
    assert tuple(int(r["offset"], 0) for r in rows) == offsets
    actual = bytearray(code)
    for at, row in zip(offsets, rows):
        assert at not in refs and not row["insert_after"] and row["omit"] == "false"
        assert struct.unpack_from(">I", code, at)[0] == int(row["expected"], 0)
        struct.pack_into(">I", actual, at, int(row["replacement"], 0))
    assert actual == fitted

    # Check the compiler's table itself, including its section-relative relocations.
    section = tmp / (unit + ".bin")
    subprocess.run(["mips-linux-gnu-objcopy", "-j", ".rodata", "-O", "binary", raw, section],
                   check=True)
    rels = subprocess.check_output(["mips-linux-gnu-readelf", "-rW", raw],
                                   env={**os.environ, "LC_ALL": "C"}, text=True)
    block = rels.split("'.rel.rodata'", 1)[1].split("\n\n", 1)[0]
    entries = [line.split() for line in block.splitlines()[2:] if line.strip()]
    size = len(model.OFFSETS)
    assert len(entries) == size
    for index, fields in enumerate(entries):
        assert int(fields[0], 16) == index*4 and fields[2:] == ["R_MIPS_32", "00000000", ".text"]
    targets = struct.unpack_from(f">{size}I", section.read_bytes())
    assert targets == tuple(i*4 for i in model.OFFSETS)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, model.SWITCH, size*4)
    assert struct.unpack_from(f">{size}I", elf, pos) == tuple(model.ENTRY+i for i in targets)
    print(name, len(code)//4, "words,", size, "destinations,", len(rows), "guards")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        check_unit(Path(folder), plan, "query", query, "jtbl_8009F43C_game", ())
        check_unit(Path(folder), plan, "update", update, "jtbl_8009F3F0_game", (0x150, 0x160, 0x164))
    suite = unittest.TestSuite(unittest.defaultTestLoader.loadTestsFromModule(m) for m in (query, update))
    assert suite.countTestCases() == 6
    if not unittest.TextTestRunner().run(suite).wasSuccessful():
        raise SystemExit(1)
