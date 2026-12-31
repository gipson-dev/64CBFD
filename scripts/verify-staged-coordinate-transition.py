"""Check the staged coordinate callback against its linked and retail US slots."""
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
from tools.tests import game_staged_coordinate_transition_1511f4d0_proof as proof

GAME = ROOT / "conker"
NAME = "func_1511F4D0"
OWNER = "build/src/game/generated_142560.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "transition.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert refs == bindings == {
        offset: [(kind, "D_800BE9E4")]
        for offset, kind in ((200, "R_MIPS_HI16"), (228, "R_MIPS_LO16"),
                             (308, "R_MIPS_HI16"), (312, "R_MIPS_LO16"))
    }
    # Supply the fitted object to the original proof in a disposable directory.
    # Its bound bytes are checked independently against the retail slot below.
    proof.O = tmp
    (tmp / "original-qualified-v12.o").write_bytes((GAME / OWNER).read_bytes())
    result = proof.certify(raw, refs)
    assert result["terminal_symbolic_paths"] == 32
    assert result["raw_frame"] == result["retail_frame"] == 40
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 664, 4) if raw[i:i+4] != fitted[i:i+4]]
    # IDO now places the multiply gap and quotient read at the retail offsets.
    assert all(i * 4 not in offsets for i in (116, 119))
    assert len(offsets) == 75 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert i not in refs and row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1511F4D0
    at = elf_slot_offset(elf, symbols[NAME], 664)
    retail = (GAME / "conker.us.bin").read_bytes()[0x14C980:0x14CC18]
    assert struct.pack(">166I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+664] == retail
    for path in ("conker.us.bin", "build/conker.us.bin"):
        image = (GAME / path).read_bytes()
        assert image[0x22DA50:0x22DA54] == struct.pack(">I", symbols[NAME])
    print("166 words verified, 75 guards, 32 symbolic paths, callback slot 64")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
