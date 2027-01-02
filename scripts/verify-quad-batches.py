"""Verify the quad batch loop and its two final display-list commands."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


OWNER = "build/src/game/generated_1A89B0.c.o"
NAME = "func_1517D7B0"


def verify(folder):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = folder / "batch.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert refs == bindings and len(refs) == 18
    before = struct.unpack(">427I", raw)
    after = struct.unpack(">427I", fitted)
    # Restore the pass before the branch. Store the advanced base in its delay slot.
    assert before[397:401] == (0x8FB10054, 0x01E4082B, 0x1420FEAA, 0xAFAF0048)
    assert before[406:408] == (0x3C0E0020, 0xAC4E0004)
    fields = {i: (16,) for i in (402, 403, 404, 405, 408, 410, 411, 412, 414)}
    fields[403] = (21, 16)
    registers = {15: 25, 25: 24, 24: 15}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [4*i for i in fields]
    for row, i in zip(rows, fields):
        assert int(row["expected"], 0) == before[i]
        assert int(row["replacement"], 0) == after[i]
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert not row["insert_after"] and row["omit"] == "false"
    for i, word in enumerate(before):
        if i in fields:
            for shift in fields[i]:
                reg = (word >> shift) & 31
                word ^= (reg ^ registers[reg]) << shift
        assert word == after[i], i
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    entry = symbols[NAME]
    assert entry == 0x1517D7B0
    start = elf_slot_offset(elf, entry, len(raw))
    offset = entry - 0x15000000 + 0x2D4B0
    rom = (GAME / "conker.us.bin").read_bytes()
    linked = struct.pack(">427I", *bound_blob(fitted, bindings, symbols))
    assert linked == elf[start:start+len(raw)] == rom[offset:offset+len(raw)]
    print("Verified 427 words, 18 relocations and 9 register guards.")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
