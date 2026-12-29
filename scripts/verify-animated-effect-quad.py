#!/usr/bin/env python3
"""Verify animated quad scheduling, inherited stack slots and dispatch tables."""
import csv
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_19F150.c"
NAME = "func_151720C4"
ENTRY = 0x151720C4
DIRECT = (36, 37, 55, 58, 78, 79, 96, 97, 100, 115, 116, 117, 121, 122, 123)


def verify():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    def data(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        start = addr - 0x80082B20 + 0x2275E0
        chunk = rom[start:start+size]
        assert len(chunk) == size and elf[pos:pos+size] == chunk
        return chunk

    for addr in (0x8008B7BC, 0x8008C24C):
        assert data(addr, 4) == ENTRY.to_bytes(4, "big")
    assert symbols["jtbl_800A7000_game"] == 0x800A7000
    data(0x800A7000, 81 * 4)
    offset = elf_slot_offset(elf, ENTRY, 1336)
    start = ENTRY - 0x15000000 + 0x2D4B0
    slot = rom[start:start+1336]
    assert elf[offset:offset+1336] == slot

    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "quad.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE],
                       cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)
    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == len(slot) == 1336
    assert len(refs) == len(bindings) == 34
    normalized = {i: [(typ, ".rodata" if name == "jtbl_800A7000_game" else name)
                      for typ, name in entries] for i, entries in bindings.items()}
    assert refs == normalized
    # Cache hits inherit cycle and render from incoming SP minus 76 and 80.
    for stream, index in ((raw, 133), (fitted, 134)):
        assert stream[:4] == bytes.fromhex("27bdff30")
        assert stream[126*4:127*4] == bytes.fromhex("8fad0084")
        assert stream[index*4:index*4+4] == bytes.fromhex("8fa60080")
    changes = {i for i in range(0, len(slot), 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != normalized.get(i)}
    assert changes.isdisjoint(4 * word for word in DIRECT)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert len(rows) == len(changes) == 112
    assert changes == {int(row["offset"], 0) for row in rows}
    for row in rows:
        i = int(row["offset"], 0)
        for data, relocations, field in ((raw, refs, "expected"), (fitted, normalized, "replacement")):
            assert int.from_bytes(data[i:i+4], "big") == int(row[field], 0)
            relocation = row[field + "_relocations"]
            assert relocations.get(i, []) == ([] if relocation == "-" else [tuple(relocation.split(":"))])
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    print("Animated quad passed both callbacks, 81 table entries, 15 direct words and 112 guards.")


if __name__ == "__main__":
    verify()
