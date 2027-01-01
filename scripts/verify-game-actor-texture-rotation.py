"""Check the actor texture rotation frame, registers, relocations and schedule."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from tools.experiments.game_packed_coordinate_roles import prove
from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify_coordinates(raw, owner):
    """Check the packed command updater without rescheduling raw instructions."""
    name = "func_15062D10"
    code, refs = payload(raw, name)
    padded, bindings = payload(owner, name)
    assert len(code) == len(padded) == 276 and refs == bindings and len(refs) == 4
    proof = prove(code, padded, refs)
    assert proof["states"] == 265 and proof["paths"] == 17
    assert proof["register_fields_only"] and proof["ordered_memory_and_conditions"]

    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    changed = [i for i in range(0, 276, 4) if code[i:i+4] != padded[i:i+4]]
    assert len(changed) == 29 and changed == [int(r["offset"], 0) for r in rows]
    for pos, row in zip(changed, rows):
        assert pos not in refs
        assert struct.unpack_from(">I", code, pos)[0] == int(row["expected"], 0)
        assert struct.unpack_from(">I", padded, pos)[0] == int(row["replacement"], 0)
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"

    linked = struct.pack(">69I", *bound_blob(padded, bindings))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x15062D10, len(code))
    assert linked == rom[0x901C0:0x902D4] == elf[pos:pos+len(code)]
    print("Packed coordinates verified across 69 words, 17 paths and 29 register guards.")


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15062E24"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    verify_coordinates(raw, GAME / obj)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)

    assert len(code) == len(padded) == 412 and len(refs) == len(bindings) == 11
    assert code[:4] == bytes.fromhex("27bdffa0")  # 96-byte frame
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    # Both table address lows are now in retail order.
    source = {29: 30, 30: 29, 81: 83, 82: 81, 83: 82}
    fields = {26: (16,), 27: (21, 16), 29: (16,), 30: (16,), 43: (21,), 46: (16,),
              66: (11,), 71: (21, 16), 74: (21,), 81: (21,), 89: (16,)}
    registers = {21: 22, 22: 23, 23: 21, 4: 5, 2: 4}
    assert [int(r["offset"], 0)//4 for r in rows] == sorted(source.keys() | fields.keys())
    before = struct.unpack(">103I", code)
    after = struct.unpack(">103I", padded)
    # IDO now copies the category offset before clearing the actor index.
    assert before[22:24] == (0x01C0F025, 0x00008825)
    assert before[28] == after[28] == 0x26100000
    for i in range(103):
        j = source.get(i, i)
        word = before[j]
        for shift in fields.get(i, ()):
            reg = (before[j] >> shift) & 31
            word ^= (reg ^ registers[reg]) << shift
        assert word == after[i] and refs.get(4*j) == bindings.get(4*i)
    for row in rows:
        pos = int(row["offset"], 0)
        for field, words, table in [("expected", before, refs), ("replacement", after, bindings)]:
            assert int(row[field], 0) == words[pos//4]
            reloc = ",".join(kind + ":" + sym for kind, sym in table.get(pos, [])) or "-"
            assert row[field + "_relocations"] == reloc
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x15062E24, len(code))
    linked = struct.pack(">103I", *bound_blob(padded, bindings))
    assert linked == rom[0x902D4:0x90470] == elf[pos:pos+len(code)]
    print("103 words, 11 relocations, 96-byte frame and 13 guards verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
