#!/usr/bin/env python3
"""Check the team spawn scan, remaining scheduling guards and linked US slot."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob


def schedule(obj, name, words, relocations):
    code, refs = payload(obj, name)
    assert len(code) == words * 4 and len(refs) == relocations
    return [(code[i:i+4], tuple(refs.get(i, ()))) for i in range(0, len(code), 4)]


def verify_guard(pair, row, field):
    word, refs = pair
    assert int.from_bytes(word, "big") == int(row[field], 16)
    assert ("+".join(f"{kind}:{symbol}" for kind, symbol in refs) or "-") == row[field + "_relocations"]


def verify():
    entry = 0x15084D70
    name = "func_15084D70"
    source = "src/game/generated_B21B0.c"
    words, relocations = 424, 54
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "spawn.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj,
                        source], cwd=GAME, check=True)
        raw = schedule(GAME / obj, name, words, relocations)

    obj = GAME / "build" / (source + ".o")
    fitted = schedule(obj, name, words, relocations)
    # The linked-state load precedes the branch. Its delay slot clears best.
    assert b"".join(word for word, _ in raw[101:105]) == bytes.fromhex(
        "8D46031C 00005825 14E00004 00006825")
    order = list(range(words))
    order[13:15] = [14, 13]
    # Keep both likely branches paired with their original delay instructions.
    order[221:236] = [224, 221, 223, 222, 234, 225, 226, 227, 228, 229,
                      230, 231, 232, 235, 233]
    assert [raw[i] for i in order] == fitted
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == name]
    changed = {i for i in range(words) if raw[i] != fitted[i]}
    assert len(guards) == len(changed) == 16
    for row in guards:
        offset = int(row["offset"], 16)
        assert offset % 4 == 0
        i = offset // 4
        changed.remove(i)
        verify_guard(raw[i], row, "expected")
        verify_guard(fitted[i], row, "replacement")

    code, refs = payload(obj, name)
    symbols = {"sinf": 0x15047D60, "cosf": 0x15047C00}
    for bindings in refs.values():
        for _, symbol in bindings:
            if symbol not in symbols:
                symbols[symbol] = int(symbol.split("_")[1], 16)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    start = elf_slot_offset(elf, entry, len(code))
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0xB2220)
        retail = image.read(len(code))
    assert struct.pack(">424I", *bound_blob(code, refs, symbols)) == retail
    assert elf[start:start + len(code)] == retail
    print(f"{name} matched 408 direct words, 16 guarded words and 54 relocations")


if __name__ == "__main__":
    verify()
