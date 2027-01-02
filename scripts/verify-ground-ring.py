"""Check the ground ring and tile emitter against the US image."""
import csv
import unittest
from tools.tests.test_game_ground_tiles import GroundTilesTest
from tools.tests.test_game_projected_packet_draw import native_command
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_F5800.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_150CA150"


def verify(objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 2016 and raw == fitted
    assert len(refs) == 35 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150CA150
    pos = elf_slot_offset(elf, symbols[NAME], 2016)
    words = bound_blob(raw, refs, symbols)
    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    assert struct.pack(">504I", *words) == elf[pos:pos+2016] == rom[offset:offset+2016]

    result = unittest.TextTestRunner().run(unittest.defaultTestLoader.loadTestsFromTestCase(GroundTilesTest))
    assert result.testsRun == 1 and result.wasSuccessful() and not result.skipped
    native(objects, (GAME / UNIT).read_text())


def definition(source, name):
    end = source.index("} " + name + ";") + len(name) + 3
    return source[source.rindex("typedef struct", 0, end):end]


def native(tmp, source):
    start = source.index("void " + NAME + "(struct127 *actor) {")
    body = source[start:source.index("\n}", start) + 2]
    types = [definition(source, name) for name in
             ("RingDescriptor150C88D0", "GroundTile", "GroundColor", "RingPlayer150C8A68")]
    fixture = Path(__file__).with_suffix(".c").read_text().replace("/* TYPES */", "\n".join(types))
    for opt in ("-O0", "-O2", "-O3"):
        cases = [(body, 0)]
        if opt == "-O2":
            for old, new in (("desc->count = 13", "desc->count = 12"),
                             ("tile.id = 84", "tile.id = 83"),
                             ("desc->fadeEnd = 19", "desc->fadeEnd = 18")):
                assert body.count(old) == 1
                cases.append((body.replace(old, new), 42))
        for code, expected in cases:
            path = tmp / "ground.c"
            exe = tmp / "ground"
            path.write_text(fixture.replace("/* BODY */", code))
            subprocess.run([*native_command(opt), path, "-o", exe], cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=5).returncode == expected
    print("504 direct words, 35 bindings, 3 guest paths, 3 native profiles and 3 negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
