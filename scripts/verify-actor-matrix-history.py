"""Check the actor matrix history callback against its linked and retail US slots."""
import csv
import hashlib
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
NAME = "func_151895F4"
OWNER = "build/src/game/generated_1B5CC0.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "history.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    # Reverse only the two independent swaps to check the Note 4948 stream.
    # The cursor move now executes in the ordinary bne delay slot on both paths.
    words = list(struct.unpack(">108I", raw))
    assert words[85:92] == [
        0x8FA80070, 0x8FA30084, 0x26520001, 0x02338821,
        0x02088021, 0x1643FFEB, 0x0040B825,
    ]
    assert raw[0x158:0x15C] == fitted[0x158:0x15C]
    words[85], words[86] = words[86], words[85]
    words[89], words[91] = words[91], words[89]
    assert hashlib.sha256(struct.pack(">108I", *words)).hexdigest() == "c0ddf369019d307c155cd323f0d0405529e024e4c549c8af2d54f4d5be210b7b"
    assert refs == {
        80: [("R_MIPS_26", "func_150849CC")], 100: [("R_MIPS_26", "func_1503DA9C")],
        120: [("R_MIPS_26", "func_1502DB20")], 332: [("R_MIPS_26", "func_1502C974")],
        **{site: [(kind, symbol)]
           for hi, lo, symbol in [(128, 132, "D_800BE9C0"), (140, 148, "D_800CC2D0"),
                                  (256, 272, "D_800DF7C4"), (260, 268, "D_800DF7C0")]
           for site, kind in [(hi, "R_MIPS_HI16"), (lo, "R_MIPS_LO16")]}
    }
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 432, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 55 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151895F4
    at = elf_slot_offset(elf, symbols[NAME], 432)
    retail = (GAME / "conker.us.bin").read_bytes()[0x1B6AA4:0x1B6C54]
    assert struct.pack(">108I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+432] == retail
    for path in ("conker.us.bin", "build/conker.us.bin"):
        image = (GAME / path).read_bytes()
        assert image[0x232050:0x232054] == struct.pack(">I", symbols[NAME])
    print("108 words verified, 55 guards, 144-byte frame, callback slot 0")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
