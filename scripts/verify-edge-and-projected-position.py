#!/usr/bin/env python3
"""Check the edge sampler and projected position against their guest models."""
from pathlib import Path
import runpy
import tempfile
from unittest.mock import patch
import struct
import sys


HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_DDB60.c.o": [("func_150B0A60", 468, 4)],
    "build/src/game/generated_135D00.c.o": [("func_15108E10", 492, 5)],
}


def exercise(text, data, init):
    from tools.tests import game_randomized_owner_edge_sampler_150b0a60_guest as edge
    from tools.tests import game_projected_position_15108e10_models as project

    with tempfile.TemporaryDirectory() as tmp, patch.object(edge.r, 'O', Path(tmp)):
        offset = edge.RNG - 0x15000000
        (Path(tmp) / 'original-func_150ADA68.bin').write_bytes(text[offset:offset+100])
        words = struct.unpack_from('>117I', text, 0xB0A60)
        for samples, case in enumerate(edge.corpus(), 1):
            edge.compare(case, [('image', words)])

    with tempfile.TemporaryDirectory() as tmp, patch.object(project.p, 'O', Path(tmp)):
        words = struct.unpack_from('>123I', text, 0x108E10)
        covered = set()
        for projections, case in enumerate(project.corpus(), 1):
            result = project.Machine(words, case).run()
            result.verify()
            covered.update(result.visits)
        assert covered == set(range(project.ENTRY, project.ENTRY+492, 4)) - {project.ENTRY+115*4}
    print(samples, "edge cases and", projections, "projection cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("240 words, 9 relocations")
