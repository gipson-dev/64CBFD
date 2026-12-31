#!/usr/bin/env python3
"""Verify the actor axis clamp against the US caller, retail body and native traces."""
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
from tools.tests.test_game_actor_axis_response import ActorAxisResponse

GAME = ROOT / "conker"
NAME = "func_150511E8"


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

    assert linked(0x150592A8, 8) == bytes.fromhex("0d41447a02002025")
    slot = linked(0x150511E8, 880)
    source = "src/game_77AD0.c"
    processor = [sys.executable, "../tools/asm-processor/asm_processor.py", "-O2", "-g3", source]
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
        with (GAME / base / "scan.c").open("wb") as stream:
            subprocess.run(processor, cwd=GAME, stdout=stream, check=True)
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, base / "scan.c"],
                       cwd=GAME, check=True)
        subprocess.run(processor + ["--post-process", obj, "--assembler",
                                     "mips-linux-gnu-as -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include",
                                     "--asm-prelude", "include/asm_processor_prelude.inc"],
                       cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)
    fitted, bindings = payload(GAME / "build/src/game_77AD0.c.o", NAME)
    assert len(raw) == len(fitted) == 880
    assert all(raw[i*4:i*4+4] == bytes.fromhex("44818000") for i in (114, 119, 125))
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = {i for i in range(0, 880, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    assert len(changes) == len(rows) == 77
    # Both blend stores and the step flag reload must come directly from IDO.
    assert raw[81*4:92*4] == slot[81*4:92*4]
    assert changes.isdisjoint(range(81*4, 92*4, 4))
    assert changes == {int(row["offset"], 0) for row in rows}
    for row in rows:
        i = int(row["offset"], 0)
        assert raw[i:i+4] == bytes.fromhex(row["expected"][2:])
        assert fitted[i:i+4] == bytes.fromhex(row["replacement"][2:])
    assert b"".join(w.to_bytes(4, "big") for w in bound_blob(fitted, bindings, symbols)) == slot
    ActorAxisResponse("test_actor_axis_response").test_actor_axis_response()
    print("Actor axis caller, 77 guards, linked body and native traces passed.")


if __name__ == "__main__":
    verify()
