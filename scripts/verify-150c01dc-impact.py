#!/usr/bin/env python3
"""Compare the impact callback's raw and padded schedules against US Game text."""
from collections import Counter
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_150C01DC"
SOURCE = "src/game/generated_EC420.c"


def schedule(obj):
    code, refs = payload(obj, NAME)
    assert len(code) == 740 and len(refs) == 24
    return [(code[i:i+4], tuple(refs.get(i, ()))) for i in range(0, len(code), 4)]


def verify_guard(pair, row, field):
    word, refs = pair
    assert int.from_bytes(word, "big") == int(row[field], 16)
    assert ("+".join(f"{kind}:{symbol}" for kind, symbol in refs) or "-") == row[field + "_relocations"]


def main():
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "impact.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj,
                        SOURCE], cwd=GAME, check=True)
        raw = schedule(GAME / obj)
    padded = GAME / "build" / (SOURCE + ".o")
    linked = schedule(padded)
    assert Counter(raw) == Counter(linked)
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0x2D4B0 + 0xC01DC)
        assert list(bound_blob(*payload(padded, NAME), None)) == list(struct.unpack(">185I", image.read(740)))

    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = {int(row["offset"], 16) for row in guards}
    assert len(offsets) == len(guards) <= 60
    assert offsets.isdisjoint({0x15C, 0x160, 0x164})
    assert offsets == {4*i for i in range(185) if raw[i] != linked[i]}
    for row in guards:
        i = int(row["offset"], 16) // 4
        verify_guard(raw[i], row, "expected")
        verify_guard(linked[i], row, "replacement")
    print(f"{NAME}: {185-len(guards)} direct words, {len(guards)} guarded, 24 relocations")


if __name__ == "__main__":
    main()
