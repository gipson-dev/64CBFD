#!/usr/bin/env python3
"""Check the attached emitter's compiler layout, callback and linked US bytes."""
import csv
import runpy
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_attached_accumulator_150ba55c_recovery as acc

GAME = ROOT / "conker"
SOURCE = "src/game/generated_E7970.c"
DIRECT = (54, 55, 60, 61, 63, 64, 136, 137, 140, 141, 144, 146, 147, 149, 152, 156, 160, 162, 164, 169, 172, 174, 184, 198)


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
        pool["check_pool"](GAME / obj, (0.094000004, 0.051000003), acc.ENTRY, acc.SIZE)
        raw, refs = acc.payload(GAME / obj, acc.NAME)
    fitted, bindings = acc.payload(GAME / "build" / (SOURCE + ".o"), acc.NAME)
    assert len(raw) == len(fitted) == len(slot) == 916
    assert len(refs) == len(bindings) == 39
    # The adjacent literals share a base symbol. The second LO16 carries +4.
    literal = 0x8009FE40
    pos = acc.elf_slot_offset(elf, literal, 8)
    assert elf[pos:pos+8] == rom[0x244900:0x244908] == bytes.fromhex("3dc083133d50e561")
    assert symbols["D_8009FE40"] == literal and symbols["D_8009FE44"] == literal + 4
    refs = {i: [(kind, "D_8009FE40" if name == ".rodata" else name)
                for kind, name in entries] for i, entries in refs.items()}
    assert refs == bindings
    # The local displacements agree even though IDO reserves 16 extra bytes.
    assert raw[:4] == bytes.fromhex("27bdfee8") and fitted[:4] == bytes.fromhex("27bdfef8")
    changes = {i for i in range(0, len(slot), 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert changes.isdisjoint(4 * word for word in DIRECT)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == acc.NAME]
    assert len(rows) == len(changes) == 9
    assert changes == {4 * i for i in (0, 36, 50, 70, 154, 158, 204, 207, 228)}
    assert changes == {int(row["offset"], 0) for row in rows}
    for row in rows:
        i = int(row["offset"], 0)
        for data, relocations, field in ((raw, refs, "expected"), (fitted, bindings, "replacement")):
            assert int.from_bytes(data[i:i+4], "big") == int(row[field], 0)
            relocation = row[field + "_relocations"]
            assert relocations.get(i, []) == ([] if relocation == "-" else [tuple(relocation.split(":"))])
    assert b"".join(w.to_bytes(4, "big") for w in acc.bound_blob(fitted, bindings, symbols)) == slot
    print("Attached emitter passed callback 82, 220 direct words, 9 guards and linked US checks.")


if __name__ == "__main__":
    verify()
