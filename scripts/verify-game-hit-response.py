"""Verify the hit response stack offsets, call scheduling and exact linked slot."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify_rules(raw, obj):
    name = "func_1505C1E4"
    code, refs = payload(raw, name)
    padded, bindings = payload(obj, name)
    assert len(code) == len(padded) == 381 * 4 and len(refs) == len(bindings) == 27
    assert code[:4] == padded[:4] == bytes.fromhex("27bdff90")
    # The action byte lives at sp+0x5B. Action 13 passes the sound at sp+0x4C.
    direct = {
        54: 0xA3AB005B, 60: 0x93A6005B, 71: 0xA3A6005B, 77: 0x93A6005B,
        328: 0x27A5004C, 332: 0xAFA2004C, 334: 0x8FA4004C,
    }
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    guards = {int(row["offset"], 0): row for row in rows}
    assert len(guards) == len(rows) == 104
    for i, word in direct.items():
        assert i * 4 not in guards and struct.unpack_from(">I", code, i * 4)[0] == word
    for pos in range(0, len(code), 4):
        before, after = code[pos:pos+4], padded[pos:pos+4]
        if pos not in guards:
            assert before == after and refs.get(pos) == bindings.get(pos)
            continue
        row = guards.pop(pos)
        assert before == struct.pack(">I", int(row["expected"], 0))
        assert after == struct.pack(">I", int(row["replacement"], 0))
        for table, field in ((refs, "expected_relocations"), (bindings, "replacement_relocations")):
            actual = [kind + ":" + symbol for kind, symbol in table.get(pos, [])]
            assert (actual or ["-"]) == [row[field]]
    assert not guards
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x1505C1E4, len(code))
    data = struct.pack(">381I", *bound_blob(padded, bindings))
    assert data == rom[0x89694:0x89694+len(data)] == elf[pos:pos+len(data)]
    print("All 381 words, 27 relocation sites and 104 hit rule guards verified.")


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_1505B9C4"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    verify_rules(raw, GAME / obj)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)
    assert len(code) == len(padded) == 1916 and len(refs) == len(bindings) == 54
    assert code[:4] == padded[:4] == bytes.fromhex("27bdff98")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert [int(r["offset"], 0)//4 for r in rows] == [
        254, 256, 275, 277, 284, 285, 292, 323, 325, 390, 392, 405, 408,
    ]
    before = struct.unpack(">479I", code)
    after = struct.unpack(">479I", padded)
    # IDO now emits the base sound arguments and delay-slot spill directly.
    assert before[300:302] == (0x02002025, 0x00003025)
    assert before[303] == 0xAFA90030
    assert refs[302 * 4] == [("R_MIPS_26", "func_1506E46C")]
    schedule = {254: 256, 256: 254, 323: 325, 325: 323}
    patched = bytearray(code)
    for row in rows:
        pos = int(row["offset"], 0)
        i = pos // 4
        old, new = before[i], after[i]
        assert old == int(row["expected"], 0) and new == int(row["replacement"], 0)
        if i in (390, 392):
            kind = "R_MIPS_HI16" if i == 390 else "R_MIPS_LO16"
            assert refs[pos] == [(kind, "D_800CC2D0")]
            assert bindings[pos] == [(kind, "D_800CC5EC")]
            assert row["expected_relocations"] == kind + ":D_800CC2D0"
            assert row["replacement_relocations"] == kind + ":D_800CC5EC"
            assert old - new == (0 if i == 390 else 0x31C)
        elif i in schedule:
            assert new == before[schedule[i]]
        else:
            assert old >> 16 == new >> 16 and (old >> 21) & 31 == 29
            # Both calls receive the same participant record (pointer and byte ID).
            stack = {
                275: (9, 68, 64), 277: (43, 68, 64), 284: (40, 72, 68),
                285: (43, 68, 64), 292: (40, 72, 68),
                405: (43, 124, 96), 408: (35, 124, 96),
            }
            assert (old >> 26, old & 65535, new & 65535) == stack[i]
        struct.pack_into(">I", patched, pos, new)
    assert patched == padded
    assert all(refs.get(p) == b for p, b in bindings.items() if p not in (1560, 1568))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, 0x1505B9C4, len(code))
    data = struct.pack(">479I", *bound_blob(padded, bindings))
    assert data == rom[0x88E74:0x895F0] == elf[pos:pos+len(data)]
    print("All 479 words, 54 relocation sites and 13 hit response guards verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
