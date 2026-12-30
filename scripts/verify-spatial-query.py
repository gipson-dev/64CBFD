"""Compile the spatial query without guards and replay guest and native cases."""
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
from tools.tests import test_game_spatial_membership_query_match as tests

GAME = ROOT / "conker"
NAME = "func_1503F800"
OWNER = "build/src/game/generated_6CCB0.c.o"


def verify(tmp, source, caller, ledger):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "query.o"
    subprocess.run([*cmd[:-2], obj, source.relative_to(GAME)], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 260 and raw[:4].hex() == "27bdffe8"
    assert refs == tests.match.RETAIL_BINDINGS
    assert (raw, refs) == payload(GAME / OWNER, NAME)
    with ledger.open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    image = (GAME / "conker.us.bin").read_bytes()
    assert symbols[NAME] == tests.match.ENTRY
    at = elf_slot_offset(elf, symbols[NAME], 260)
    words = bound_blob(raw, refs, symbols)
    assert struct.pack(">65I", *words) == elf[at:at+260] == image[0x6CCB0:0x6CDB4]
    assert "s32 func_1503F800(void *, s16, s16, s32, s32);" in caller.read_text()
    tests.match.registry_evidence(ROOT)
    for site in (0x6CDFC, 0x1400E8):
        offset = elf_slot_offset(elf, 0x15000000 + site - 0x2D4B0, 8)
        assert elf[offset:offset+8] == image[site:site+8]

    case = tests.SpatialMembershipQueryMatchTests()
    case.output, case.receipt, case.words = tmp, {}, words
    case.test_02_guest_tree_paths_initializer_clobbering_and_all_words()
    text = source.read_text()
    start = text.index("s32 func_1503F800(")
    body = text[start:text.index("\n}", start)+2]
    for opt in ("-O0", "-O2", "-O3"):
        assert case.compile_native(body, "query", opt) == 0
    mutations = [
        ("s16 z,", "u16 z,"),
        ("s32 radius;", "s16 radius;"),
        ("centerX + radius) >=", "centerX + radius) >"),
        ("x >= (centerX", "x > (centerX"),
        ("centerZ = node->centerZ;", "centerZ = node->centerX;"),
        ("if (!(node->categoryMask", "if ((node->categoryMask"),
        ("offset = childOffset;", "offset = node->siblingOffset;"),
        ("(u8 *)node + offset", "(u8 *)node + (u16)offset"),
        ("return 0;", "return 1;"),
        ("func_1510F800(0);", ""),
        ("offset = node->siblingOffset;", "offset = 0;"),
    ]
    for i, (old, new) in enumerate(mutations):
        assert body.count(old) == 1, old
        assert case.compile_native(body.replace(old, new), f"negative-{i}", "-O2") != 0, old
    print("65 direct words, 3 bindings, 2 callers,", case.receipt["guest"]["cases"],
          "guest cases, 3 native profiles,", len(mutations), "negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder), GAME / "src/game/generated_6CCB0.c",
               GAME / "src/game/generated_13D350.c", GAME / "retail_word_patches.us.csv")
