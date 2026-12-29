#!/usr/bin/env python3
"""Check the attached emitter's compiler layout, callback and linked US bytes."""
import csv
import runpy
import struct
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_attached_accumulator_150ba55c_recovery as acc

GAME = ROOT / "conker"
SOURCE = "src/game/generated_E7970.c"


def verify():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in acc.symbol_rows(elf) if n}
    table = acc.elf_slot_offset(elf, 0x8008A4E8, 332)
    assert elf[table:table+332] == rom[0x22EFA8:0x22EFA8+332]
    assert int.from_bytes(elf[table+328:table+332], "big") == acc.ENTRY
    offset = acc.elf_slot_offset(elf, acc.ENTRY, acc.SIZE)
    slot = rom[acc.ROM:acc.ROM+acc.SIZE]
    assert elf[offset:offset+acc.SIZE] == slot

    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "emitter.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE],
                       cwd=GAME, check=True)
        pool = runpy.run_path(str(ROOT / "scripts/verify-game-math-pools.py"))
        factors = pool["EMITTER_FACTORS"]
        pool["check_pool"](GAME / obj, factors, acc.ENTRY, acc.SIZE)
        raw, refs = acc.payload(GAME / obj, acc.NAME)
    fitted, bindings = acc.payload(GAME / "build" / (SOURCE + ".o"), acc.NAME)
    assert len(raw) == len(fitted) == len(slot) == 916
    assert len(refs) == len(bindings) == 39
    literal = 0x8009FE30
    pos = acc.elf_slot_offset(elf, literal, 44)
    assert elf[pos:pos+44] == rom[0x2448F0:0x24491C] == struct.pack(">11f", *factors)
    assert symbols["D_8009FE30"] == literal
    assert raw == fitted and raw[:4] == bytes.fromhex("27bdfef8")
    assert {i: [(kind, "D_8009FE30" if name == ".rodata" else name)
                for kind, name in entries] for i, entries in refs.items()} == bindings
    symbols[".rodata"] = literal
    assert b"".join(w.to_bytes(4, "big") for w in acc.bound_blob(raw, refs, symbols)) == slot
    with (GAME / "retail_word_patches.us.csv").open(newline="") as ledger:
        assert not any(row["function"] == acc.NAME for row in csv.DictReader(ledger))
    assert b"".join(w.to_bytes(4, "big") for w in acc.bound_blob(fitted, bindings, symbols)) == slot
    print("Attached emitter passed callback 82, 229 direct words, zero guards and linked US checks.")


if __name__ == "__main__":
    verify()
