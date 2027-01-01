"""Check the cumulative path-length initializer against its linked and retail US slots."""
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
NAME = "func_15020388"
OWNER = "build/src/game/generated_49D30.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "lengths.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    # Pin the compiler output exercised by the path and caller tests in Note 5414.
    assert hashlib.sha256(raw).hexdigest() == "8943fb4223c3fe0659608efea7bdf7d431cf66630f73dadd1f1449a6db10889d"
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdfea0")
    assert refs == {
        280: [("R_MIPS_26", "func_1501FFE8")],
        **{site: [(kind, symbol)]
           for hi, lo, symbol in [(68, 72, "D_800C35C8"), (92, 104, "D_800C3A50"),
                                  (192, 196, "D_800C3868"), (340, 344, ".rodata"),
                                  (708, 712, ".rodata"), (928, 984, ".rodata")]
           for site, kind in [(hi, "R_MIPS_HI16"), (lo, "R_MIPS_LO16")]}
    }
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1264, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 134 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15020388
    at = elf_slot_offset(elf, symbols[NAME], 1264)
    retail = (GAME / "conker.us.bin").read_bytes()[0x4D838:0x4DD28]
    assert struct.pack(">316I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1264] == retail
    caller = elf_slot_offset(elf, 0x1501D9E0, 4)
    jal = 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF)
    assert struct.unpack_from(">I", elf, caller)[0] == jal
    print("316 words verified, 134 guards, 352-byte frame, controller call at 0x1501D9E0")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
