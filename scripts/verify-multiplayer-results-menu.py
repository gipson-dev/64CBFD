"""Check the multiplayer results menu against its linked and retail US slot."""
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
NAME = "func_151E43DC"
OWNER = "build/src/game/generated_20AE20.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def check_guards(obj, name, size, sites, count):
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / OWNER, name)
    assert len(raw) == len(fitted) == size and len(refs) == len(bindings) == sites
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    offsets = [i for i in range(0, size, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == count and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    return raw, refs, fitted, bindings, offsets


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "results.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs, fitted, bindings, offsets = check_guards(obj, NAME, 2044, 184, 75)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151E43DC
    at = elf_slot_offset(elf, symbols[NAME], 2044)
    rom = (GAME / "conker.us.bin").read_bytes()

    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+2044]
    assert elf[at:at+2044] == retail
    truth = struct.unpack(">511I", retail)
    assert tuple(bound_blob(fitted, bindings, symbols)) == truth

    # IDO hoists the replay address setup and shifts the copy loop by two
    # words. Check all three branch targets and the team-store delay slot.
    words = tuple(bound_blob(raw, refs, symbols))
    assert words[0] == truth[0] == 0x27BDFFA0
    for code, branches in ((words, ((429, 455), (432, 454), (452, 443))),
                           (truth, ((430, 457), (434, 456), (454, 445)))):
        for branch, target in branches:
            word = code[branch]
            assert word >> 26 == (5 if target < branch else 4)
            assert branch + 1 + struct.unpack(">h", struct.pack(">H", word & 0xffff))[0] == target
        assert code[branches[-1][0] + 1] & 0xFFE0FFFF == 0xA040FFFF
    assert words[457:] == truth[457:]
    assert all(words[i] == truth[i] for i in (26, 28, 55, 57, 60, 61, 62))
    caller = elf_slot_offset(elf, 0x151E229C, 4)
    assert elf[caller:caller+4] == rom[0x20F74C:0x20F750] == struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF))
    print("511 results words verified, 75 guards, 184 relocation sites and replay branches checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
