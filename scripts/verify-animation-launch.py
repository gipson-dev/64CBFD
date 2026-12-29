"""Check the animation launch routine against its linked and retail US slots."""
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
from tools.experiments.game_remaining_donor_candidates import sections
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_1506CE6C"
OWNER = "build/src/game_981E0.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "launch.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    # Only the independent opening stores and these stack homes changed
    # relative to the previously tested IDO output.
    words = list(struct.unpack(">287I", raw))
    assert words[11:13] == [0xAFA00054, 0xE7A00088]
    words[11], words[12] = words[12], words[11]
    for sites, current, previous in (
        ((12, 224, 268), 0x54, 0x58),    # variant
        ((27, 211, 267), 0x50, 0x54),    # origin pointer
        ((53, 57), 0x58, 0x44),          # joint matrix
        ((201, 205), 0x44, 0x48),        # position address and X
        ((209,), 0x48, 0x4C),            # Y
        ((214,), 0x4C, 0x50),            # Z
    ):
        for i in sites:
            assert words[i] & 0xFFFF == current
            words[i] += previous - current
    digest = hashlib.sha256(struct.pack(">287I", *words)).hexdigest()
    assert digest == "3bd1f9cc4d0a06e7bbb240ac75a7df04492cd71444051eb519c47f7b8fbc44b4"
    assert len(refs) == len(bindings) == 34
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1148, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 116 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1506CE6C
    at = elf_slot_offset(elf, symbols[NAME], 1148)
    retail = (GAME / "conker.us.bin").read_bytes()[0x9A31C:0x9A798]
    assert struct.pack(">287I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1148] == retail
    caller = elf_slot_offset(elf, 0x150704DC, 4)
    jal = 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF)
    assert struct.unpack_from(">I", elf, caller)[0] == jal
    # The raw object addresses its own switch via .rodata + 0xBC.
    pool = sections(obj)[".rodata"][1]
    start = parse_object(obj)[1][NAME]["value"]
    targets = struct.unpack_from(">18I", pool, 0xBC)
    table = symbols["jtbl_80099CE8_game"]
    assert refs[0x298] == [("R_MIPS_LO16", ".rodata")]
    assert struct.unpack_from(">H", raw, 0x29A)[0] == 0xBC
    image = (GAME / "conker.us.bin").read_bytes()
    base = 0x2275E0 - 0x80082B20
    assert tuple(x - start + symbols[NAME] for x in targets) == struct.unpack_from(">18I", image, base + table)
    assert struct.unpack_from(">I", image, base + 0x800863FC + 11 * 4)[0] == symbols[NAME]
    print("287 words, 116 guards, 18 switch targets and both launch entries verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
