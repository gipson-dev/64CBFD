"""Check the packed scale command directly from IDO through the linked image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


def verify(tmp):
    owner = "build/src/game_A28B0.c.o"
    name = "func_15076D3C"
    plan = subprocess.check_output(["make", "-Bn", owner], cwd=GAME, text=True)
    command, = [line for line in plan.splitlines() if f" -o {owner}.packed_scale.compact " in line]
    args = shlex.split(command.split(" &&")[0])
    raw = tmp / "game_A28B0.c.o.packed_scale.compact"
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    subprocess.run(["python3", "-B", "../scripts/verify-game-math-pools.py",
                    tmp / "game_A28B0.c.o.compact", "--literal-object", f"D_8009A144={raw}"],
                   cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    code, refs = payload(raw, name)
    assert len(code) == 184 and len(refs) == 13
    # The literal has no addend. Only its section name changes at link time.
    bindings = {i: [(kind, "D_8009A144" if n == ".rodata" else n) for kind, n in rows]
                for i, rows in refs.items()}
    assert (code, bindings) == payload(GAME / owner, name)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    linked = struct.pack(">46I", *bound_blob(code, bindings, symbols))
    off = elf_slot_offset(elf, 0x15076D3C, len(code))
    assert linked == elf[off:off+184] == rom[0xA41EC:0xA42A4]
    factor = elf_slot_offset(elf, 0x8009A144, 4)
    assert elf[factor:factor+4] == struct.pack(">f", 0.01)
    slot = elf_slot_offset(elf, 0x80086730 + 86 * 4, 4)
    assert elf[slot:slot+4] == rom[0x22B348:0x22B34C] == struct.pack(">I", 0x15076D3C)
    print("46 direct words, 13 bindings, the percentage literal and opcode 86 verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
