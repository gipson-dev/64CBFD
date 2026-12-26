"""Verify direct IDO output and the slot-9 rebound dispatch in the linked image."""

import runpy
import struct
from pathlib import Path

from verify_ido_slots import GAME, check_compiler

ENTRY = 0x15139578


def main():
    check_compiler({"build/src/game_161520.c.o": [("func_15139578", 496, 8)]})
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code = sections[".game"][1]
    assert code == rom[0x2D4B0:0x2275E0]
    image = (GAME / "build/conker.us.bin").read_bytes()
    assert image == rom
    target = struct.pack(">I", ENTRY)
    assert [i for i in range(0, len(image), 4) if image[i : i + 4] == target] == [
        0x22E3F4 + 9 * 4
    ]
    assert not any(
        w >> 26 in (2, 3) and ((w & 0x3FFFFFF) << 2) == (ENTRY & 0xFFFFFFF)
        for (w,) in struct.iter_unpack(">I", code)
    )
    print("124 raw words, eight relocations, unique slot 9 and linked image verified")


if __name__ == "__main__":
    main()
