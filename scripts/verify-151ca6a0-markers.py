#!/usr/bin/env python3
"""Check two unpadded sprite builders against US Game text."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object

BUILDERS = {
    0x151CA6A0: (267, 22),  # Four corners and twelve ring markers
    0x151CCF08: (199, 10),  # Two rows of four sprites
}


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guarded = {row["function"] for row in csv.DictReader(stream)}
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "markers.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj,
                        "src/game/generated_1F4650.c"], cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)

    for entry, (words, relocations) in BUILDERS.items():
        name = f"func_{entry:08X}"
        assert name not in guarded, name
        check_builder(text, functions, refs, name, entry, words, relocations)


def check_builder(text, functions, refs, name, entry, words, relocations):
    start = functions[name]["value"]
    size = functions[name]["size"]
    assert size == words * 4
    code = bytearray(text[start:start + size])
    sites = 0
    for offset in range(0, size, 4):
        for kind, symbol in refs.get(start + offset, []):
            addr = 0x10022EC0 if symbol == "memcpy" else int(symbol.split("_")[1], 16)
            mask, bits = {
                "R_MIPS_26": (0x3FFFFFF, (addr >> 2) & 0x3FFFFFF),
                "R_MIPS_HI16": (0xFFFF, (addr + 0x8000) >> 16),
                "R_MIPS_LO16": (0xFFFF, addr & 0xFFFF),
            }[kind]
            word, = struct.unpack_from(">I", code, offset)
            assert word & mask == 0, (symbol, offset)
            struct.pack_into(">I", code, offset, word | bits)
            sites += 1
    assert sites == relocations
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0x2D4B0 + entry - 0x15000000)
        assert image.read(size) == code, name
    print(f"{name}: {words} raw words, {sites} relocations, zero guards")


if __name__ == "__main__":
    main()
