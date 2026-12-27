"""Check the viewport field-of-view transfer directly from IDO through the linked image."""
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
    owner = "build/src/game_476D0.c.o"
    name = "func_1501B0A0"
    plan = subprocess.check_output(["make", "-Bn", owner], cwd=GAME, text=True)
    command, = [line for line in plan.splitlines() if f" -o {owner}.compact " in line]
    args = shlex.split(command.split(" &&")[0])
    raw = tmp / "game_476D0.c.o.compact"
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    subprocess.run(["python3", "-B", "../scripts/verify-game-math-pools.py",
                    raw],
                   cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    code, refs = payload(raw, name)
    assert len(code) == 396 and len(refs) == 25
    # The literal has no addend. Only its section name changes at link time.
    bindings = {i: [(kind, "D_800968F4" if n == ".rodata" else n) for kind, n in rows]
                for i, rows in refs.items()}
    assert (code, bindings) == payload(GAME / owner, name)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    linked = struct.pack(">99I", *bound_blob(code, bindings, symbols))
    off = elf_slot_offset(elf, 0x1501B0A0, len(code))
    assert linked == elf[off:off+396] == rom[0x48550:0x486DC]
    factor = elf_slot_offset(elf, 0x800968F4, 4)
    assert elf[factor:factor+4] == struct.pack(">f", 0.008726646)
    caller = elf_slot_offset(elf, 0x1501AB4C, 8)
    assert elf[caller:caller+8] == rom[0x47FFC:0x48004]
    assert struct.unpack_from(">I", elf, caller)[0] == 0x0C000000 | ((0x1501B0A0 >> 2) & 0x03FFFFFF)
    print("99 direct words, 25 bindings, half-angle literal and viewport call verified.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
