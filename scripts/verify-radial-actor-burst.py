#!/usr/bin/env python3
"""Verify the actor burst against both US calls, compiler output and fitted code."""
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
NAME = "func_150AEEB0"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    assert linked(0x1506F190, 8) == bytes.fromhex("0d42bbac240500ff")
    assert linked(0x15171C44, 8) == bytes.fromhex("0d42bbac02002025")
    slot = linked(0x150AEEB0, 784)
    source = "src/game/generated_DC360.c"
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        base = Path(temp).relative_to(GAME)
        obj = base / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source],
                       cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)
    fitted, bindings = payload(GAME / "build" / (source + ".o"), NAME)
    assert len(raw) == len(fitted) == 784
    assert len(refs) == len(bindings) == 13 and sorted(refs.values()) == sorted(bindings.values())
    # The compiler now emits the entire 288-byte frame and packet setup.
    assert raw[:46*4] == fitted[:46*4]
    assert raw[172*4:] == fitted[172*4:]
    assert fitted[:4] == bytes.fromhex("27bdFEE0")
    assert raw[-4:] == bytes.fromhex("27BD0120")
    # Both calls pass sp + 0xBC in the twelfth argument slot at sp + 0x2C.
    assert raw[148*4:150*4] == bytes.fromhex("27AD00BC AFAD002C")
    assert fitted[148*4:150*4] == bytes.fromhex("27AC00BC AFAC002C")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {i for i in range(0, 784, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert len(changes) == len(rows) == 50
    assert changes == {int(row["offset"], 0) for row in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert raw[i:i+4] == int(row["expected"], 0).to_bytes(4, "big")
        assert fitted[i:i+4] == int(row["replacement"], 0).to_bytes(4, "big")
        for mapping, field in ((refs, "expected_relocations"), (bindings, "replacement_relocations")):
            assert mapping.get(i, []) == ([] if row[field] == "-" else [tuple(row[field].split(":"))])
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    print("Actor burst passed both caller checks, 50 guards, relocations and linked US bytes.")


if __name__ == "__main__":
    verify()
