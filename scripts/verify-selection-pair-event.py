#!/usr/bin/env python3
"""Check the selection pair event against the retail slot, guest model and native harness."""
import csv
from unittest.mock import patch
import shutil
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_selection_pair_event_oracle as oracle

GAME = ROOT / "conker"
ENTRY = 0x15158FA4
NAME = "func_15158FA4"
SOURCE = "src/game/generated_185560.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    assert Path.cwd() == ROOT, "Run from the decomp root"
    slot = linked(ENTRY, 224)
    for address, words in ((0x15169160, 5), (0x15169340, 10), (0x15169514, 5)):
        linked(address, words * 4)
    assert rom[0x2308DC-16:0x2308DC+20] in elf
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        work = Path(temp)
        oracle.o = work
        shutil.copyfile(GAME / obj, work / "selected-final.o")
        shutil.copyfile(GAME / "build" / (SOURCE + ".o"), work / "qualified-padded.o")
        asm = (GAME / "asm/185560.s").read_text()
        start = asm.index("glabel " + NAME)
        end = asm.index("endlabel " + NAME, start) + len("endlabel " + NAME)
        unit = work / "retail.s"
        unit.write_text(asm[:asm.index("glabel ")] + asm[start:end] +
                        f"\n.type {NAME}, @function\n.size {NAME}, .-{NAME}\n")
        original = work / ("original-" + NAME + ".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-I", GAME / "include",
                        "-o", original, unit], check=True)
        raw, refs = payload(GAME / obj, NAME)
        fitted, bindings = payload(work / "qualified-padded.o", NAME)
        assert payload(original, NAME) == (fitted, bindings)
        assert len(raw) == len(fitted) == 224 and refs == bindings == {
            60: [("R_MIPS_26", "func_1516972C")], 200: [("R_MIPS_26", "func_1519F400")]}
        assert list(bound_blob(fitted, bindings)) == list(struct.unpack(">56I", slot))
        assert not guards and raw == fitted
        assert raw[128:132] == bytes.fromhex("55630014")

        source = (GAME / SOURCE).read_text()
        start = source.index("/* Apply a matching selection event")
        body = source[start:source.index("\n}", start) + 2]
        headers = "#include <ultra64.h>\nvoid func_1516972C(u8 *);\nvoid func_1519F400(u8 *);\n"
        # The old wrong-swap control relied on a removed local identity.
        variants = oracle.controls(body)
        variants["wrong_swap"] = body.replace("= first;", "= *(u32 *)(selection + 0x18);")
        assert len(set(variants.values())) == 9 and body not in variants.values()
        with patch.object(oracle, "controls", lambda selected: variants):
            native = oracle.run_native(headers + body)
        assert native["cases"] == 2064 and native["negative_controls"] == 9
        print("native", native, flush=True)
        guest = oracle.run_suite()
        # Only report execution counts. The old fixture embeds historical guard totals.
        print({key: guest[key] for key in ("cases", "covered_words", "access_prefix_pairs",
                                          "rebase_cases", "guest_alias_cases", "caller_window_cases")})


if __name__ == "__main__":
    verify()
