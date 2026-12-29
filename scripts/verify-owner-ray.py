#!/usr/bin/env python3
"""Verify the owner ray constructor and its two stack offset adjustments."""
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
NAME = "func_150EFEC8"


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

    assert linked(0x150EF330, 8) == bytes.fromhex("0d43bfb2afb4001c")
    slot = linked(0x150EFEC8, 548)
    source = "src/game/generated_11C2B0.c"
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
    assert len(raw) == len(fitted) == 548
    assert len(refs) == len(bindings) == 8 and refs == bindings
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff08")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {i for i in range(0, 548, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert len(changes) == len(rows) == 63
    assert changes == {int(row["offset"], 0) for row in rows}
    # IDO places the result at sp+0xF4 across memcpy, as does retail.
    assert raw[520:528] == fitted[520:528] == bytes.fromhex("afa200f4 8fa300f4")
    link = {9, 12, 13, 15, 127}
    assert {i // 4 for i in changes if int.from_bytes(raw[i+2:i+4], "big") >= 0xE8} == link
    for row in rows:
        i = int(row["offset"], 0)
        assert raw[i:i+4] == bytes.fromhex(row["expected"][2:])
        assert fitted[i:i+4] == bytes.fromhex(row["replacement"][2:])
        # Only stack-relative address formation and stores may move. Both C
        # copy sources remain complete even though retail uses incoming slots.
        op = int.from_bytes(raw[i:i+4], "big")
        offset = op & 0xFFFF
        assert op >> 26 in (9, 0x28, 0x29, 0x2B, 0x39) and (op >> 21) & 31 == 29
        if i // 4 in link:
            assert 0xE8 <= offset < 0xF4
            shift = 0x34 - 0xE8
        else:
            assert 0x30 <= offset < 0xE8
            shift = 0x10
        assert op + shift == int.from_bytes(fitted[i:i+4], "big")
        for mapping, field in ((refs, "expected_relocations"), (bindings, "replacement_relocations")):
            assert mapping.get(i, []) == ([] if row[field] == "-" else [tuple(row[field].split(":"))])
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    print("Owner ray passed caller, result spill, 63 stack offsets and linked US bytes.")


if __name__ == "__main__":
    verify()
