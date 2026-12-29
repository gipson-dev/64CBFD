"""Verify the US cached quad callback from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests.test_game_record_constructor_match import elf_slot_offset

GAME = ROOT / "conker"
SOURCE = "src/game_169510.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_15140190"
ENTRY = 0x15140190
SIZE = 134 * 4


def replay(words):
    """Use the original behavioral models with the current owner and raw words."""
    import unittest
    from tools.tests import test_game_cached_quad_builder_match as suite

    owner = (GAME / SOURCE).read_text()
    start = owner.index("Vtx *func_15140190(u8 *actor, s16 view) {")
    body = owner[start:owner.index("\n}", start) + 2]

    class CurrentQuad(suite.GameCachedQuadBuilderMatchTests):
        @classmethod
        def setUpClass(cls):
            cls.root = ROOT
            cls.path = Path(cls.enterClassContext(tempfile.TemporaryDirectory(dir="/tmp")))
            cls.output = Path(cls.enterClassContext(tempfile.TemporaryDirectory(dir=GAME / "build")))
            cls.words = list(words)
            rom = (GAME / "conker.us.bin").read_bytes()
            cls.retail = list(struct.unpack_from(">134I", rom, suite.screen.ROM))
            cls.matrix = list(struct.unpack_from(">40I", rom, 0xD4E10))
            cls.connected = {suite.MATRIX + i*4: w for i, w in enumerate(cls.matrix)}
            original = suite.screen.SELECTED
            cls.addClassCleanup(setattr, suite.screen, "SELECTED", original)
            suite.screen.SELECTED = body + "\n"

    tests = unittest.TestSuite(CurrentQuad(name) for name in (
        "test_guest_actual_matrix_live_slot_copy_mutations_and_full_footprints",
        "test_native_caller_full_storage_and_all_signed_view_failures",
        "test_six_compiled_negative_controls_change_real_output",
    ))
    if not unittest.TextTestRunner(verbosity=2).run(tests).wasSuccessful():
        raise SystemExit(1)


def main():
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--replay", action="store_true", help="Run guest, native and negative controls")
    args = parser.parse_args()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "quad.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(fitted) != SIZE or len(refs) != 5 or refs != bindings:
        raise ValueError("Unexpected compiler extent or relocation count")
    if raw[:4] != bytes.fromhex("27bdff30"):
        raise ValueError("Expected a 208-byte frame")
    # The address setup and the first corner must remain a permutation.
    before = struct.unpack_from(">6I", raw, 44 * 4)
    after = struct.unpack_from(">6I", fitted, 44 * 4)
    if sorted(before) != sorted(after):
        raise ValueError("First corner changed instructions")
    delta = {i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]}
    if (not delta <= {44*4, 45*4, 46*4, 49*4} or len(delta) != len(rows)
            or delta != {int(row["offset"], 0) for row in rows}):
        raise ValueError("Unexpected quad guard coverage")
    for row in rows:
        offset = int(row["offset"], 0)
        if (row["filename"] != "game_169510"
                or struct.unpack_from(">I", raw, offset)[0] != int(row["expected"], 0)
                or struct.unpack_from(">I", fitted, offset)[0] != int(row["replacement"], 0)):
            raise ValueError(f"Unexpected schedule guard at {offset:#x}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    image = sections(elf)
    base, game = image[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">134I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2275E0 + (0x80089E94 - 0x80082B20))
        data = elf.read_bytes()
        slot = elf_slot_offset(data, 0x80089E94, 4)
        if stream.read(4) != data[slot:slot+4] or data[slot:slot+4] != struct.pack(">I", ENTRY):
            raise ValueError("Unexpected callback table entry at 0x80089E94")
        address = 0x150A7960
        stream.seek(0x2D4B0 + address - 0x15000000)
        if game[address-base:address-base+160] != stream.read(160):
            raise ValueError("Point transform changed")
    if args.replay:
        replay(bound_blob(raw, refs, symbols))
    print(f"{NAME} matches 134 words with {len(rows)} guards, callback and transform verified")


if __name__ == "__main__":
    main()
