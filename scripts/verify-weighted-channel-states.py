"""Check the weighted channel callbacks against its linked and retail US slots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAMES = ("func_1500B8F4", "func_1500BAB8", "func_1500BC7C")
OWNER = "build/src/game_36680.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "weighted.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    image = (GAME / "conker.us.bin").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] in NAMES]

    for name in NAMES:
        raw, refs = payload(obj, name)
        fitted, bindings = payload(GAME / OWNER, name)
        assert len(raw) == 456 and len(fitted) == 452
        assert len(refs) == 5 and 404 not in refs
        assert {(i - 4 if i > 404 else i): v for i, v in refs.items()} == bindings
        words = list(struct.unpack(">114I", raw))
        # Exchange the vertex cursor copy and weight increment around the branch.
        assert (words[94], words[96], words[101]) == (0x00409825, 0x26100008, 0x8FA20060)
        rows = [row for row in guards if row["function"] == name]
        assert [int(row["offset"], 0) for row in rows] == [376, 384, 404]
        for row, index, replacement in zip(rows, (94, 96, 101), (96, 94, 101)):
            assert int(row["expected"], 0) == words[index]
            assert int(row["replacement"], 0) == words[replacement]
            assert row["omit"] == ("true" if index == 101 else "false")
            assert row["expected_relocations"] == row["replacement_relocations"] == "-"
            assert not row["insert_after"] and not row["insert_after_relocations"]
        words[94], words[96] = words[96], words[94]
        del words[101]  # C defines the unused zero-count return.
        assert struct.pack(">113I", *words) == fitted
        address = int(name[5:], 16)
        assert symbols[name] == address
        slot = elf_slot_offset(elf, address, 452)
        offset = 0x2D4B0 + address - 0x15000000
        linked = struct.pack(">113I", *bound_blob(fitted, bindings, symbols))
        assert linked == elf[slot:slot+452] == image[offset:offset+452]
        print(name, "113 retail words, 2 replacements, 1 omission")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
