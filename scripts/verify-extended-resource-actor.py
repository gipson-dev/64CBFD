"""Check the extended resource actor constructor against its linked and retail US slots."""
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
NAME = "func_1513264C"
OWNER = "build/src/game/generated_15F680.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def schedule(raw, refs):
    """Check the two independent argument loads and two equality comparisons."""
    words = list(struct.unpack(">256I", raw))
    assert words[54:56] == [0x24070001, 0x24040010]
    words[54], words[55] = words[55], words[54]
    for i, expected in ((137, 0x11640007), (143, 0x5583FFFC)):
        assert words[i] == expected
        diff = ((words[i] >> 21) ^ (words[i] >> 16)) & 31
        words[i] ^= (diff << 21) | (diff << 16)
    return struct.pack(">256I", *words), refs


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "actor.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1024 and len(refs) == len(bindings) == 37
    assert schedule(raw, refs) == (fitted, bindings)
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1024, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 4 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["filename"] == "generated_15F680"
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1513264C
    at = elf_slot_offset(elf, symbols[NAME], 1024)
    image = (GAME / "conker.us.bin").read_bytes()
    retail = image[0x15FAFC:0x15FEFC]
    assert struct.pack(">256I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1024] == retail
    jal = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03ffffff))
    sites = [i for i in range(0x2D4B0, 0x240000, 4) if image[i:i+4] == jal]
    assert len(sites) == 26
    for i in sites:
        caller = elf_slot_offset(elf, 0x15000000 + i - 0x2D4B0, 8)
        assert elf[caller:caller+8] == image[i:i+8]
    print("256 words verified, 4 guards, 26 calls and delay slots")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
