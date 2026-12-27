"""Check Game literal loads directly from IDO through the linked image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


def verify(tmp, unit, entry, words, count, symbol, factor, suffix=""):
    owner = f"build/src/game/generated_{unit}.c.o"
    name = f"func_{entry:08X}"
    obj = owner + suffix + ".compact"
    plan = subprocess.check_output(["make", "-Bn", owner], cwd=GAME, text=True)
    command, = [line for row in plan.splitlines() for line in row.split(" && ")
                if f" -o {obj} " in line]
    args = shlex.split(command)
    raw = tmp / Path(obj).name
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    pool = ["--literal-object", f"{symbol}={raw}"] if suffix else []
    subprocess.run(["python3", "-B", "../scripts/verify-game-math-pools.py",
                    tmp / (Path(owner).name + ".compact"), *pool], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    code, refs = payload(raw, name)
    assert len(code) == 4 * words and len(refs) == count
    bindings = {i: [(kind, symbol if n == ".rodata" else n) for kind, n in rows]
                for i, rows in refs.items()}
    assert (code, bindings) == payload(GAME / owner, name)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    linked = struct.pack(f">{words}I", *bound_blob(code, bindings, symbols))
    off = elf_slot_offset(elf, entry, len(code))
    pos = entry - 0x15000000 + 0x2D4B0
    assert linked == elf[off:off+len(code)] == rom[pos:pos+len(code)]
    addr = int(symbol[2:], 16)
    assert symbols[symbol] == addr
    off = elf_slot_offset(elf, addr, 4)
    assert elf[off:off+4] == struct.pack(">f", factor)
    print(f"{name} verified {words} direct words and {count} bindings")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch), "F21D0", 0x150C4D20, 95, 10, "D_800A03F4", 0.1)
        verify(Path(scratch), "49D30", 0x1501D044, 100, 75, "D_800969C0", 999., ".sequence_reset")
        verify(Path(scratch), "64120", 0x15038468, 110, 10, "D_80098648", 57.295776, ".mode_angle_pair")
        verify(Path(scratch), "DC6B0", 0x150B0094, 139, 9, "D_8009F7D8", 0.7, ".directed_model")
