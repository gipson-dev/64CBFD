#!/usr/bin/env python3
"""Verify the transition effects against the US caller, compiler output and fitted code."""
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
NAME = "func_150B2740"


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

    assert linked(0x1511CA70, 8) == bytes.fromhex("0d42c9d0240500ff")
    slot = linked(0x150B2740, 1908)
    source = "src/game/generated_DFBF0.c"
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
        pool = base / "literal.bin"
        subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, pool],
                       cwd=GAME, check=True)
        assert (GAME / pool).read_bytes()[:4] == rom[0x24461C:0x244620]
        assert [i for i in sorted(refs) if refs[i][0][1] == ".rodata"] == [460, 464]
        for i in (460, 464):
            refs[i] = [(refs[i][0][0], "D_8009FB5C")]
    fitted, bindings = payload(GAME / "build" / (source + ".o"), NAME)
    assert len(raw) == len(fitted) == 1908
    assert len(refs) == len(bindings) == 65 and sorted(refs.values()) == sorted(bindings.values())
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdfe08")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {i for i in range(0, 1908, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert len(changes) == len(rows) == 55
    assert raw[1480:1492] == fitted[1480:1492] == bytes.fromhex('A3AE00D0 A3AD00D1 A3AF00B0')
    # Paired particle fields keep these three instructions direct under IDO.
    for index, expected in ((366, "240A0055"), (374, "A7AC00D6"), (376, "A3B900D2")):
        offset = 4 * index
        assert offset not in changes and raw[offset:offset+4] == bytes.fromhex(expected)
    assert changes == {int(row["offset"], 0) for row in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert raw[i:i+4] == bytes.fromhex(row["expected"][2:])
        assert fitted[i:i+4] == bytes.fromhex(row["replacement"][2:])
        for mapping, field in ((refs, "expected_relocations"), (bindings, "replacement_relocations")):
            assert mapping.get(i, []) == ([] if row[field] == "-" else [tuple(row[field].split(":"))])
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    print("Transition effects passed caller check, 55 guards, relocations and linked US bytes.")


if __name__ == "__main__":
    verify()
