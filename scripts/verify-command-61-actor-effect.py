"""Check the command 61 actor effect against its linked and retail US slots."""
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
NAME = "func_15070300"
OWNER = "build/src/game_981E0.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "command61.o"
    subprocess.run([*cmd[:-2], obj, "src/game_981E0.c"], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 912
    assert len(refs) == len(bindings) == 45
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff50")
    # Mode zero is set before the linked actor state load.
    assert struct.unpack_from(">II", raw, 0xD0) == (0x00004025, 0x8C4B031C)
    assert raw[0xD4:0xD8] == fitted[0xD4:0xD8]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 912, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 131 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15070300
    at = elf_slot_offset(elf, symbols[NAME], 912)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x9D7B0:0x9DB40]
    assert elf[at:at+912] == retail
    assert list(bound_blob(fitted, bindings, symbols, elf_order=True)) == list(struct.unpack(">228I", retail))
    callback = elf_slot_offset(elf, 0x80086150 + 61 * 4, 4)
    assert elf[callback:callback+4] == rom[0x22AD04:0x22AD08] == struct.pack(">I", symbols[NAME])
    dispatch = elf_slot_offset(elf, 0x15071D38, 48)
    assert elf[dispatch:dispatch+48] == rom[0x9F1E8:0x9F218]
    print("228 words, 131 guards, 45 relocations and command 61 dispatch verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
